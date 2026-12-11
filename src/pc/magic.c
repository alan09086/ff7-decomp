#include "magic_native.h"

// The MAGIC overlay that BattleLoadOverlaySector loaded last, by disc sector:
// effect code takes a PS1 address in it, and the native build runs the C
// function that the overlay's wrapper (src/pc/magic/) lists at that address.

static const NativeMagicFile* s_Loaded;
static s32 s_LoadedSector = -1;
static s32 s_Copied;

void NativeMagicLoaded(s32 sector) {
    s32 i;

    s_LoadedSector = sector;
    s_Loaded = NULL;
    s_Copied = 0;
    for (i = 0; i < g_NativeMagicFileCount; i++) {
        if (g_NativeMagicFiles[i].sector == sector) {
            s_Loaded = &g_NativeMagicFiles[i];
            return;
        }
    }
}

void* NativeMagicFind(u32 addr) {
    s32 i;

    if (!s_Loaded) {
        return NULL;
    }
    // the load has finished by the first call into the file
    if (!s_Copied) {
        s_Copied = 1;
        if (s_Loaded->init) {
            s_Loaded->init();
        }
    }
    for (i = 0; i < *s_Loaded->count; i++) {
        if (s_Loaded->fns[i].addr == addr) {
            return s_Loaded->fns[i].fn;
        }
    }
    return NULL;
}

const char* NativeMagicLoadedName(void) { return s_Loaded ? s_Loaded->name : NULL; }
