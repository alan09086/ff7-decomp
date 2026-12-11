#include "battle_private.h"

// One function in its own object. Its jump table is at 0x800A0154, 4 bytes
// past a multiple of 8, and the compiler puts a table on 8 bytes from the
// start of its file: this file starts there. The next table (0x800A01B0) is
// on 8 bytes from 0x800A01A8, where battle.c starts.

// Finds the current action in the actor's magic list and stores its row in
// unk14. Commands 2 and 21 search the 56 spells, 3 and 22 the 16 summons, and
// 13 the 24 enemy skills.
void func_800A2BF4(s32 actor) {
    MagicRecord* magic;
    s32 start;
    s32 count;
    s32 i;

    start = 0;
    magic = g_ActiveCharacters[actor].enabledMagic;
    count = 0;
    switch (g_CurrentAction->unkC) {
    case 2:
    case 21:
        count = 0x38;
        break;
    case 3:
    case 22:
        start = 0x38;
        count = 0x10;
        break;
    case 13:
        start = 0x48;
        count = 0x18;
        break;
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            if (magic[i + start].id == g_CurrentAction->relativeActionIndex) {
                g_CurrentAction->unk14 = i + start;
                break;
            }
        }
    }
}
