#include <game.h>
#include "magic_native.h"
#include <stddef.h>
#include <string.h>

// A primitive that the C keeps in PS1 layout: bytes an overlay file loads, or
// split symbols that name its fields (the summon frame code in alex, knights,
// sting, tupon and vahamut2). A PSY-Z primitive has the same words after its
// tag, which is 8 bytes instead of 4: the copy takes the PS1 length from the
// top byte of the PS1 tag. The copies sit in a ring that the frame's
// DrawOTag has drawn long before it comes round again.
#define PS1_PRIM_RING 64
#define PS1_PRIM_WORDS 16

void* PsyzPs1Prim(const void* ps1) {
    static u_long ring[PS1_PRIM_RING][2 + PS1_PRIM_WORDS];
    static s32 next;
    const u32* src = ps1;
    u_long* dst = ring[next];
    u32 len = src[0] >> 24;
    u32 i;

    next = (next + 1) % PS1_PRIM_RING;
    if (len > PS1_PRIM_WORDS) {
        WARNF("PS1 primitive at %p: length %u", ps1, len);
        len = 0;
    }
    setaddr(dst, 0);
    setlen(dst, len);
    for (i = 0; i < len; i++) {
        dst[2 + i] = src[1 + i];
    }
    return dst;
}

void NativePs1PrimCopy(void* dst, u32 size, u32 elem, u32 ps1) {
    const u32 tag = offsetof(P_TAG, r0);
    const u8* src = (const u8*)(uintptr_t)ps1;
    u8* out = dst;
    u32 n;

    for (n = size / elem; n; n--) {
        setaddr(out, 0);
        setlen(out, *(const u32*)src >> 24);
        memcpy(out + tag, src + 4, elem - tag);
        out += elem;
        src += elem - tag + 4;
    }
}

void Ps1SetDrawMove(DR_MOVE* p) {
    setlen(p, 5);
    ((u8*)&p->code[0])[3] = 1;
    p->code[1] = 0x80000000;
}

void Ps1SetDrawMoveBytes(void* p) {
    u8* ps1 = p;

    ps1[3] = 5;
    ps1[7] = 1;
    *(u32*)(ps1 + 8) = 0x80000000;
}

// PS1_NULL_SLOT (include/game.h): a particle pool was full, and the PS1 would
// write the new particle at address 0. The block stands in for that kernel
// RAM; nothing reads it back but the caller.
void* PsyzNullSlot(void* slot) {
    static u32 lowRam[64];
    static s32 logged;

    if (slot != NULL) {
        return slot;
    }
    if (logged < 4) {
        logged++;
        INFOF("full particle pool in %s: the slot goes where the PS1 writes it, address 0",
              NativeMagicLoadedName() ? NativeMagicLoadedName() : "no native file");
    }
    return lowRam;
}
