// A module load resets the module's native objects, as it resets its memory
// on the PS1 (tools/native/native-overlay-reset.py has the why).
//
// SysGzipBinDecompress (src/main/15B44.c) calls NativeOverlayReset with the
// range it set to zero. At the first load of a module the names in its table
// are looked up in the executable's own symbol table, which gives each
// object's native address and size whatever its type. The data objects are
// saved then; each later load copies them back and sets the bss objects to
// zero. A name the executable does not define as a writable object, or
// defines more than once (two static objects of one name), is skipped. So is
// an object in the RELRO segment (.data.rel.ro: a const table of pointers,
// such as a battle jump table): its section is writable in the file, but the
// loader makes it read-only after relocation, and a write there faults.
#define _GNU_SOURCE // dl_iterate_phdr
#include <game.h>
#include "overlay_reset.h"
#include <elf.h>
#include <link.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char* name;
    void* addr;
    size_t size;
    s32 count; // definitions of the name: more than one is ambiguous
} NativeSym;

typedef struct {
    void* addr;
    size_t size;
    void* saved;
} NativeObj;

typedef struct {
    s32 ready;
    NativeObj* data;
    s32 dataCount;
    NativeObj* bss;
    s32 bssCount;
} NativeOverlayState;

static NativeSym* s_Syms;
static size_t s_SymCount;
static s32 s_SymsRead;
static NativeOverlayState s_States[8];

static int CompareSym(const void* a, const void* b) {
    return strcmp(((const NativeSym*)a)->name, ((const NativeSym*)b)->name);
}

typedef struct {
    uintptr_t base;
    uintptr_t relroStart; // file addresses of the RELRO segment
    uintptr_t relroEnd;
} MainProgram;

static int MainProgramInfo(struct dl_phdr_info* info, size_t size, void* data) {
    MainProgram* prog = data;
    size_t i;

    prog->base = info->dlpi_addr; // the first entry is the executable
    for (i = 0; i < info->dlpi_phnum; i++) {
        if (info->dlpi_phdr[i].p_type == PT_GNU_RELRO) {
            prog->relroStart = info->dlpi_phdr[i].p_vaddr;
            prog->relroEnd = info->dlpi_phdr[i].p_vaddr + info->dlpi_phdr[i].p_memsz;
        }
    }
    return 1;
}

// Every writable data object of the executable, sorted by name.
static void ReadSymbols(void) {
    FILE* f;
    long n;
    u8* image;
    ElfW(Ehdr) * eh;
    ElfW(Shdr) * sh;
    MainProgram prog = {0};
    size_t i, j, k;

    s_SymsRead = 1;
    f = fopen("/proc/self/exe", "rb");
    if (f == NULL) {
        WARNF("overlay reset: cannot read /proc/self/exe; module objects keep their values");
        return;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    image = malloc(n); // kept: the names point into it
    if (image == NULL || fread(image, 1, n, f) != (size_t)n) {
        fclose(f);
        WARNF("overlay reset: cannot read /proc/self/exe; module objects keep their values");
        return;
    }
    fclose(f);
    dl_iterate_phdr(MainProgramInfo, &prog);
    eh = (ElfW(Ehdr)*)image;
    sh = (ElfW(Shdr)*)(image + eh->e_shoff);
    for (i = 0; i < eh->e_shnum; i++) {
        ElfW(Sym) * syms;
        const char* names;
        size_t count;

        if (sh[i].sh_type != SHT_SYMTAB) {
            continue;
        }
        syms = (ElfW(Sym)*)(image + sh[i].sh_offset);
        names = (const char*)(image + sh[sh[i].sh_link].sh_offset);
        count = sh[i].sh_size / sizeof(ElfW(Sym));
        s_Syms = realloc(s_Syms, (s_SymCount + count) * sizeof(NativeSym));
        for (j = 0; j < count; j++) {
            ElfW(Sym)* s = &syms[j];
            if (ELF32_ST_TYPE(s->st_info) != STT_OBJECT || s->st_shndx == SHN_UNDEF || s->st_shndx >= SHN_LORESERVE ||
                !(sh[s->st_shndx].sh_flags & SHF_WRITE) || s->st_size == 0 ||
                (s->st_value >= prog.relroStart && s->st_value < prog.relroEnd)) {
                continue;
            }
            s_Syms[s_SymCount].name = names + s->st_name;
            s_Syms[s_SymCount].addr = (void*)(prog.base + s->st_value);
            s_Syms[s_SymCount].size = s->st_size;
            s_Syms[s_SymCount].count = 1;
            s_SymCount++;
        }
    }
    qsort(s_Syms, s_SymCount, sizeof(NativeSym), CompareSym);
    // fold the definitions of one name into its first row
    for (i = 0, k = 0; i < s_SymCount; i++) {
        if (k > 0 && strcmp(s_Syms[k - 1].name, s_Syms[i].name) == 0) {
            s_Syms[k - 1].count++;
            continue;
        }
        s_Syms[k++] = s_Syms[i];
    }
    s_SymCount = k;
}

const char* NativeObjectAt(const void* addr, u32* offset) {
    size_t i;

    if (!s_SymsRead) {
        ReadSymbols();
    }
    for (i = 0; i < s_SymCount; i++) {
        const u8* start = s_Syms[i].addr;
        if ((const u8*)addr >= start && (const u8*)addr < start + s_Syms[i].size) {
            *offset = (u32)((const u8*)addr - start);
            return s_Syms[i].name;
        }
    }
    return NULL;
}

static NativeSym* FindSymbol(const char* name) {
    NativeSym key;

    key.name = name;
    return bsearch(&key, s_Syms, s_SymCount, sizeof(NativeSym), CompareSym);
}

static NativeObj* Resolve(const char* file, const char* const* names, s32 count, s32* found, size_t* bytes) {
    NativeObj* objs = calloc(count > 0 ? count : 1, sizeof(NativeObj));
    s32 i;

    *found = 0;
    *bytes = 0;
    for (i = 0; i < count; i++) {
        NativeSym* s = FindSymbol(names[i]);
        if (s == NULL) {
            continue;
        }
        if (s->count > 1) {
            WARNF("overlay reset: %s: %s is defined %d times natively; skipped", file, names[i], s->count);
            continue;
        }
        objs[*found].addr = s->addr;
        objs[*found].size = s->size;
        *bytes += s->size;
        (*found)++;
    }
    return objs;
}

void NativeOverlayReset(u32 bssStart, u32 bssEnd) {
    const NativeOverlayNames* o = NULL;
    NativeOverlayState* st;
    size_t dataBytes, bssBytes;
    s32 i;

    for (i = 0; i < g_NativeOverlayNamesCount && i < LEN(s_States); i++) {
        if (g_NativeOverlayNames[i].bssStart == bssStart && g_NativeOverlayNames[i].bssEnd == bssEnd) {
            o = &g_NativeOverlayNames[i];
            break;
        }
    }
    if (o == NULL) {
        return;
    }
    st = &s_States[i];
    if (!st->ready) {
        if (!s_SymsRead) {
            ReadSymbols();
        }
        st->data = Resolve(o->file, o->data, o->dataCount, &st->dataCount, &dataBytes);
        st->bss = Resolve(o->file, o->bss, o->bssCount, &st->bssCount, &bssBytes);
        // the first load: the data objects hold their initial values
        for (i = 0; i < st->dataCount; i++) {
            st->data[i].saved = malloc(st->data[i].size);
            memcpy(st->data[i].saved, st->data[i].addr, st->data[i].size);
        }
        st->ready = 1;
        INFOF("overlay reset: %s: %d data objects (%d bytes) and %d bss objects (%d bytes)", o->file, st->dataCount,
              (s32)dataBytes, st->bssCount, (s32)bssBytes);
    } else {
        for (i = 0; i < st->dataCount; i++) {
            memcpy(st->data[i].addr, st->data[i].saved, st->data[i].size);
        }
    }
    for (i = 0; i < st->bssCount; i++) {
        memset(st->bss[i].addr, 0, st->bss[i].size);
    }
}
