// The PS1 address ranges of the objects that a native minigame defines
// itself because they are larger natively (tools/native/native-mini.py). A
// table in the file's bytes that points at one of them holds its PS1
// address; the entry points it at the native object.
#include <game.h>
#include <stddef.h>
#include <string.h>
#include "mini_native.h"

typedef struct {
    u32 ps1;     // first PS1 address
    u32 end;     // after the last
    u8* native;  // the native object
    u32 ps1Elem; // one primitive on the PS1
    u32 elem;    // one primitive natively
} MiniPs1Range;

static MiniPs1Range s_MiniRanges[1024];
static s32 s_MiniRangeCount;

void MiniPs1MapReset(void) { s_MiniRangeCount = 0; }

u32 MiniPs1Map(void* dst, u32 size, u32 elem, u32 ps1, s32 copy) {
    u32 ps1Elem = elem - offsetof(P_TAG, r0) + 4;
    u32 end = ps1 + size / elem * ps1Elem;
    MiniPs1Range* range;

    if (copy) {
        NativePs1PrimCopy(dst, size, elem, ps1);
    }
    if (s_MiniRangeCount < LEN(s_MiniRanges)) {
        range = &s_MiniRanges[s_MiniRangeCount++];
        range->ps1 = ps1;
        range->end = end;
        range->native = dst;
        range->ps1Elem = ps1Elem;
        range->elem = elem;
    } else {
        WARNF("too many minigame objects");
    }
    return end;
}

// A DRAWENV keeps its PS1 fields before dr_env; dr_env holds a primitive
// that PutDrawEnv writes, so its native copy starts empty.
u32 MiniPs1MapDrawEnv(DRAWENV* dst, u32 size, u32 ps1, s32 copy) {
    const u8* src = (const u8*)(uintptr_t)ps1;
    u32 ps1Elem = sizeof(DRAWENV) - offsetof(P_TAG, r0) + 4;
    u32 n;

    if (copy) {
        for (n = 0; n < size / sizeof(DRAWENV); n++) {
            memset(&dst[n], 0, sizeof(DRAWENV));
            memcpy(&dst[n], src + n * ps1Elem, offsetof(DRAWENV, dr_env));
        }
    }
    return MiniPs1Map(dst, size, sizeof(DRAWENV), ps1, 0);
}

#if __SIZEOF_POINTER__ == 4
void MiniPs1Fix(u32 word) {
    u32* p = (u32*)word;
    MiniPs1Range* range;
    u32 offset;
    u32 within;
    s32 i;

    for (i = 0; i < s_MiniRangeCount; i++) {
        range = &s_MiniRanges[i];
        if (*p >= range->ps1 && *p < range->end) {
            offset = *p - range->ps1;
            // the words after a PS1 tag sit 4 bytes further in natively
            within = offset % range->ps1Elem;
            if (within != 0) {
                within += offsetof(P_TAG, r0) - 4;
            }
            *p = (u32)(range->native + offset / range->ps1Elem * range->elem + within);
            return;
        }
    }
    WARNF("0x%08X: 0x%08X is in no native object", word, *p);
}
#endif

// Psy-Q's SetSp, which the snowboard games call to move the stack to the
// scratchpad and back: natively the stack stays where it is, and the old
// value they get back is only passed to SetSp again.
s32 SetSp(s32 sp) { return sp; }
