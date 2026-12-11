#ifndef MAGIC_NATIVE_H
#define MAGIC_NATIVE_H
#include "common.h"

// The native MAGIC effect overlays (tools/native/native-magic.py).

// One function of an overlay: its PS1 address and the native function.
typedef struct {
    u32 addr;
    void* fn;
} NativeMagicFn;

// One overlay: its disc sector and size, its file name, its functions, and
// the copy of the primitives its bytes build in PS1 layout (or NULL).
typedef struct {
    s32 sector;
    s32 size;
    const char* name;
    const NativeMagicFn* fns;
    const s32* count;
    void (*init)(void);
} NativeMagicFile;

extern const NativeMagicFile g_NativeMagicFiles[];
extern const s32 g_NativeMagicFileCount;

// BattleLoadOverlaySector (battle2.c) calls this with the sector it loads.
void NativeMagicLoaded(s32 sector);
// The native function at a PS1 address of the loaded overlay, or NULL.
void* NativeMagicFind(u32 addr);
// The name of the loaded overlay's file, or NULL when it is not native.
const char* NativeMagicLoadedName(void);
// Copies the primitives at a PS1 address of a loaded file (one PS1 tag and
// the words after it per element) into their native definition.
void NativePs1PrimCopy(void* dst, u32 size, u32 elem, u32 ps1);

#endif
