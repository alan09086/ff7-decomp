// Native build only: g_CharIdToEntity with the room the PS1 gives it.
//
// game.h declares it as u8[9], one byte per character. On the PS1 it sits at
// 0x8009AD30 and the next object (_que) at 0x8009AD40, so its slot is 16
// bytes. The PC opcode writes character ids 9 and 10 (the flashback party
// members) at bytes 9 and 10, FieldEventInit clears only bytes 0 to 8, and
// the SPLIT and JOIN opcodes read the bytes back on a later map. With nine
// bytes those reads and writes left the array. This file does not include
// game.h, so the definition can take the PS1's size; every other file still
// sees the 9-element extern.
unsigned char g_CharIdToEntity[16];
