#ifndef MINI_NATIVE_H
#define MINI_NATIVE_H
#include "magic_native.h"

// The native minigame overlays (tools/native/native-mini.py, src/pc/mini_native.c).

// Forget the objects of the minigame that ran before.
void MiniPs1MapReset(void);
// One primitive leaf of a natively larger object at PS1 address ps1: record
// its PS1 range and, when the file's bytes build it (copy), copy them into
// the native object. It returns the PS1 address after the leaf.
u32 MiniPs1Map(void* dst, u32 size, u32 elem, u32 ps1, s32 copy);
// The same for a DRAWENV leaf: the copy takes the fields before dr_env.
u32 MiniPs1MapDrawEnv(DRAWENV* dst, u32 size, u32 ps1, s32 copy);
// The word at PS1 address word holds a PS1 address in a recorded object:
// point it at the native object.
void MiniPs1Fix(u32 word);

#endif
