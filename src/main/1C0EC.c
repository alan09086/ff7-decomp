//! PSYQ=3.5 CC1=2.7.2 G=8
#include "main_private.h"

const u8 D_8001029C[6][4] = {
    {0, 1, 2, 3}, {0, 2, 1, 3}, {2, 0, 1, 3}, {1, 0, 2, 3}, {1, 2, 0, 3}, {2, 1, 0, 3},
};

void SysSortMagicInUnitStructure(s32 partyId) {
    u8 grid[4][24];
    u8 remap[NUM_MAGICS];
    u8 slot[NUM_MAGICS];
    MagicRecord copy[NUM_MAGICS];
    MagicRecord* magic;
    s32 sortType;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 id;
    u8 magicId;
    u8 (*row)[3];

    magic = g_ActiveCharacters[partyId].enabledMagic;
    sortType = (Savemap.config >> 10) & 7;
    for (i = 0; i < NUM_MAGICS; i++) {
        copy[i] = magic[i];
        if (magic[i].id != 0xFF) {
            slot[magic[i].id] = i;
        }
        magic[i].id = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 24; j++) {
            grid[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 54; i++) {
        grid[D_8001029C[sortType][D_800831C4[i] >> 5]][D_800831C4[i] & 0x1F] = i;
    }
    for (i = 0; i < NUM_MAGICS; i++) {
        remap[i] = 0xFF;
    }
    for (i = 0; i < NUM_MAGICS; i++) {
        magicId = copy[i].id;
        if (magicId != 0xFF) {
            remap[magicId] = magicId;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 24; j++) {
            if (grid[i][j] != 0xFF) {
                grid[i][j] = remap[grid[i][j]];
            }
        }
    }
    k = 0;
    for (i = 0; i < 4; i++) {
        row = (u8 (*)[3])grid[i];
        for (j = 0; j < 8; j++) {
            if ((row[j][0] & row[j][1] & row[j][2]) != 0xFF) {
                for (l = 0; l < 3; l++) {
                    if (row[j][l] != 0xFF) {
                        magic[k] = copy[slot[row[j][l]]];
                    }
                    k++;
                }
            }
        }
    }
    for (i = 0; i < NUM_MAGICS + NUM_SUMMONS; i++) {
        id = magic[i].id;
        if (id != 0xFF) {
            if (i >= NUM_MAGICS) {
                id += NUM_MAGICS;
            }
            if (id == 0x19 || id == 0x47) {
                magic[i].allAttacksLeft = 0;
            }
        }
    }
}

// called from the FIRE overlay, so it cannot be static
void func_8001C3C4(void) {}

// Hand-written assembly, not compiler output: a copy loop in $t0-$t3, and the
// byte loop's entry `beqz` has the loop head `lb` in its delay slot. The loop-back
// branch targets that delay-slot `lb`; no other function in the game has a label on
// a delay slot. Best C: 27 instructions against 26. The C body
// is the same copy, read from the assembly: 16 bytes at a time as four words
// while 16 or more remain, then one byte at a time.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/main/nonmatchings/1C0EC", func_8001C3CC);
#else
void func_8001C3CC(void* dst, const void* src, u32 size) {
    u32* dstWord = dst;
    const u32* srcWord = src;
    u8* dstByte;
    const u8* srcByte;

    while (size >= 16) {
        dstWord[0] = srcWord[0];
        dstWord[1] = srcWord[1];
        dstWord[2] = srcWord[2];
        dstWord[3] = srcWord[3];
        srcWord += 4;
        dstWord += 4;
        size -= 16;
    }
    dstByte = (u8*)dstWord;
    srcByte = (const u8*)srcWord;
    while (size != 0) {
        *dstByte++ = *srcByte++;
        size--;
    }
}
#endif
