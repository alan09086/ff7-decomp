#include <game.h>
#include "magic_native.h"
#include "overlay_reset.h"
#include <stdint.h>
#include <stdlib.h>

// FF7_OT_CHECK=1, off by default. Every DrawOTag call of the game reaches
// __wrap_DrawOTag (the executable links with --wrap=DrawOTag, CMakeLists.txt).
// It walks the ordering table first, as PSY-Z's GPU_Enqueue does, and logs
// each packet whose length is above 16 words or whose link points outside
// PS1 RAM, the scratchpad and the executable's data. Such a packet makes
// DispatchPackets read past it and crash. The wrapper drops the packet from
// the chain (or ends the chain at it when its link is bad), so one run finds
// every bad packet. Resolve the logged addresses with nm on the executable.
// Natively a primitive is 4 bytes larger (docs/native/native-forms.md).
void __real_DrawOTag(OT_TYPE* p);

#define OT_CHECK_MAX_LEN 16
#define OT_CHECK_MAX_PACKETS 200000
#define OT_CHECK_LOG_MAX 200

extern char __data_start[];
extern char _end[];

static s32 OtCheckLink(uintptr_t addr) {
    if (addr == 0xFFFFFF) {
        return 1;
    }
    if (addr >= 0x80000000 && addr < 0x80200000) {
        return 1; // PS1 RAM, mapped at its PS1 addresses in the 32-bit build
    }
    if (addr >= 0x1F800000 && addr < 0x1F800400) {
        return 1; // the scratchpad
    }
    return addr >= (uintptr_t)__data_start && addr < (uintptr_t)_end;
}

// native packet bytes in the MAGIC overlay's area (0x801B0000 up) since the
// battle last started a frame (NativeBattlePacketsEnd)
static u32 s_MagicPacketBytes;

static void OtCheck(OT_TYPE* ot) {
    static s32 logged;
    s32 frameLogged = 0;
    P_TAG* prev = NULL;
    P_TAG* p = (P_TAG*)ot;
    s32 n;

    for (n = 0; n < OT_CHECK_MAX_PACKETS; n++) {
        uintptr_t link = p->addr;
        s32 badLen = p->len > OT_CHECK_MAX_LEN;
        s32 badLink = !OtCheckLink(link);

        if (badLen || badLink) {
            if (logged++ < OT_CHECK_LOG_MAX) {
                u32* words = (u32*)p;
                u32 offset = 0;
                const char* name = NativeObjectAt(prev, &offset);
                WARNF("FF7_OT_CHECK: packet %p len %u link 0x%08X after %p (%s+0x%X): %08X %08X %08X %08X", (void*)p,
                      (u32)p->len, (u32)link, (void*)prev, name ? name : "?", offset, words[2], words[3], words[4],
                      words[5]);
            } else if (!frameLogged++) {
                // past the cap one line a frame, the same text each time (run-native.sh folds
                // repeated lines), so a later fault still shows
                WARNF("FF7_OT_CHECK: bad packets in this frame (the log cap is reached)");
            }
            if (!prev) {
                // the table's own first entry: nothing drawn this frame
                setaddr(p, 0xFFFFFF);
                p->len = 0;
                return;
            }
            if (badLink) {
                setaddr(prev, 0xFFFFFF);
                return;
            }
            setaddr(prev, link);
            p = (P_TAG*)link;
            continue;
        }
        if ((uintptr_t)p >= 0x801B0000 && (uintptr_t)p < 0x80200000) {
            s_MagicPacketBytes += sizeof(P_TAG) + p->len * 4;
        }
        if (link == 0xFFFFFF) {
            return;
        }
        prev = p;
        p = (P_TAG*)link;
    }
    WARNF("FF7_OT_CHECK: no end after %d packets from %p", OT_CHECK_MAX_PACKETS, (void*)ot);
    if (prev) {
        setaddr(prev, 0xFFFFFF);
    }
}

void __wrap_DrawOTag(OT_TYPE* p) {
    static s32 check = -1;

    if (check < 0) {
        check = getenv("FF7_OT_CHECK") && atoi(getenv("FF7_OT_CHECK")) > 0;
    }
    if (check && sizeof(void*) == 4) {
        OtCheck(p);
    }
    __real_DrawOTag(p);
}

// The battle builds a frame's packets at 0x80168000 or 0x80184000, 0x1C000
// bytes each, sized for PS1 primitives; native ones are larger (an 8-byte
// tag). BattleUpdateRender passes the cursor (D_80163C74) before it resets it
// for the next frame. With FF7_OT_CHECK the log names each new maximum in
// steps of 8 KB, and every frame whose packets pass the end of the buffer.
// The same for the packets in the MAGIC file's area: most files build them in
// two buffers of their own, 0x4000 to 0x10000 bytes each on the PS1.
#define BATTLE_PACKETS_SIZE 0x1C000
void NativeBattlePacketsEnd(void* end) {
    static s32 check = -1;
    static u32 most;
    static u32 mostMagic;
    static const char* lastFile;
    uintptr_t at = (uintptr_t)end;
    uintptr_t base;
    u32 used;

    if (check < 0) {
        check = getenv("FF7_OT_CHECK") && atoi(getenv("FF7_OT_CHECK")) > 0 && sizeof(void*) == 4;
    }
    if (!check) {
        return;
    }
    // a cursor outside both buffers was moved by an effect; the frame is not
    // measured, but the MAGIC count still starts again
    if (at >= 0x80168000 && at < 0x801B0000) {
        base = at >= 0x80184000 ? 0x80184000 : 0x80168000;
        used = at - base;
        if (used > BATTLE_PACKETS_SIZE) {
            WARNF("FF7_OT_CHECK: battle packets end at 0x%08X, %u bytes past the PS1 buffer", (u32)at,
                  used - BATTLE_PACKETS_SIZE);
        }
        if (used >= most + 0x2000) {
            most = used & ~0x1FFF;
            INFOF("battle packets: 0x%X of the 0x%X bytes of the PS1 buffer", used, BATTLE_PACKETS_SIZE);
        }
    }
    if (NativeMagicLoadedName() != lastFile) {
        lastFile = NativeMagicLoadedName(); // a maximum per file
        mostMagic = 0;
    }
    if (s_MagicPacketBytes >= mostMagic + 0x1000) {
        mostMagic = s_MagicPacketBytes & ~0xFFF;
        INFOF("magic packets: 0x%X bytes in one frame (%s)", s_MagicPacketBytes,
              NativeMagicLoadedName() ? NativeMagicLoadedName() : "no native file");
    }
    s_MagicPacketBytes = 0;
}
