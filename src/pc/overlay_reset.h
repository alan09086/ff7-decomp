#ifndef OVERLAY_RESET_H
#define OVERLAY_RESET_H
#include "common.h"

// The native objects of one module that main loads with SysGzipBinDecompress
// (tools/native/native-overlay-reset.py writes the table): the PS1 range the
// decompression sets to zero after the file, and the names of the module's
// data and bss objects that the native build defines itself.
typedef struct {
    const char* file;
    u32 bssStart;
    u32 bssEnd;
    const char* const* data;
    s32 dataCount;
    const char* const* bss;
    s32 bssCount;
} NativeOverlayNames;

extern const NativeOverlayNames g_NativeOverlayNames[];
extern const s32 g_NativeOverlayNamesCount;

// Called by SysGzipBinDecompress natively with the range it set to zero.
void NativeOverlayReset(u32 bssStart, u32 bssEnd);

// For logs: the name of the executable's writable data object that holds
// addr, and the offset into it; NULL when no such object holds it.
const char* NativeObjectAt(const void* addr, u32* offset);

#endif
