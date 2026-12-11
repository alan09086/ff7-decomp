//! PSYQ=3.3
#include <game.h>
#include <libcd.h>
#include <libetc.h>

void func_80034F3C(void) { DecDCTReset(0); }

// One entry of MOVIE_ID.BIN per movie.
typedef struct {
    /* 0x00 */ s32 sector;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 x;
    /* 0x0A */ u16 y;
    /* 0x0C */ union {
        struct {
            u16 left;
            u16 right;
        } volume;
        struct {
            u16 width;
            u16 height;
        } size;
    } params;
    /* 0x10 */ u16 frames;
    /* 0x12 */ u16 mode;
} MovieSettings; // size:0x14

extern MovieSettings D_8009A1F4[];

void SysMovieLoadMovieSettings(void) {
    CdlFILE file;
    s32 ret;

    do {
        while (CdSearchFile(&file, "\\MINT\\MOVIE_ID.BIN;1") == NULL) {
        }
        CdControlB(CdlSetloc, (u_char*)&file.pos, NULL);
        CdRead(1, (u_long*)D_8009A1F4, CdlModeSpeed);
        while ((ret = CdReadSync(1, NULL)) > 0) {
        }
    } while (ret != 0);
}

// Movie decoder state. func_80036100 reaches every field it uses from one
// base register, so they are fields of one object.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 width; // of a frame, from the sector header
    /* 0x0C */ s32 height;
    /* 0x10 */ u32 unk10;        // a frame number at or past it sets unk24
    /* 0x14 */ u_long* unk14[2]; // output of DecDCTvlc, one buffer per frame in turn
    /* 0x1C */ u_long* unk1C;    // pixels of one strip: DecDCTout fills it, LoadImage reads it
    /* 0x20 */ s32 unk20;        // index of the unk14 buffer in use
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ RECT slice; // strip of the frame that is decoded next
    /* 0x34 */ s16 x;
    /* 0x36 */ s16 y;
    /* 0x38 */ s16 unk38; // the strips stop when slice.x reaches it
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ u16 unk3C; // func_800354CC reaches unk14 from the address of this field
} MovieDecEnv;

// The first 0x28 bytes of a frame; func_80035F14 keeps a copy.
typedef struct {
    /* 0x00 */ u8 unk0[0x26];
    /* 0x26 */ u16 unk26;
} MovieFrameHead; // size:0x28

extern void* D_8006E0FC;
extern s32 D_8006E100;
extern s32 D_8006E104;
extern s32 D_8006E108;
extern s32 D_8006E10C;
extern u32 D_8006E110;
extern u32 D_8006E114;    // frame number of the last sector read
extern s32 D_8006E118;    // set when a frame is fully decoded
extern u32 D_80071A60;    // CdOp in cd.c: current state of the read chain; an enum, so compares are unsigned
extern CdlLOC D_80071A68; // cd sector
extern MovieFrameHead D_80077F3C;
extern MovieDecEnv D_80095D88;
extern s32 D_800965E4;
extern s32 D_8009A060;
extern s32 StCdIntrFlag;

void DecDCTin(u_long* runlevel, int mode);
void DecDCTout(u_long* buf, int size);
void DecDCToutCallback(void (*func)());
void DecDCTvlc(u_long* bs, u_long* buf);
void StCdInterrupt(void);
void StRingStatus(short* freeSectors, short* overSectors);
s32 func_80035F14(void);
void func_80035CF0(CdlLOC* loc);
void func_80036100(void);
extern StHEADER D_80075DF0; // the header of a movie that SysMoviePlay sets up
extern s32 D_80071A64;      // disc number, from cd.c
extern void* g_MovieCamera; // a FieldCamera* (field_private.h): the field reads the camera from the frame head
void func_80033C20(s32 left, s32 leftToRight, s32 right, s32 rightToLeft);
void func_80035D64(void);
void func_80036038(void);
void func_80036190(void);

void* SysMoviePlay(void* buffer, s32 movie) {
    u16 frames;

    if (D_80071A60) {
        return NULL;
    }
    g_AkaoCmd.params[0] = 30;
    g_AkaoCmd.params[1] = 0x7FFF;
    if (D_80071A64 == 1) {
        if (movie == 0x26) {
            g_AkaoCmd.params[1] = 0;
        } else if (movie == 0x31) {
            g_AkaoCmd.params[1] = 0x1800;
        }
    }
    g_AkaoCmd.opcode = AKAO_CD_VOL_SLIDE_FROM_CURR;
    AkaoExec();
    DecDCTReset(1);
    D_80095D88.unk20 = 0;
    D_80095D88.unk28 = 0;
    D_80095D88.unk24 = 0;
    D_80095D88.unk3C = D_8009A1F4[movie].mode;
    D_80075DF0.id = 0;
    D_80075DF0.width = 320;
    D_80075DF0.height = 224;
    D_80075D00 = (Unk80075D00*)&D_80075DF0;
    D_8006E118 = 0;
    D_80075DF0.type = 0;
    D_80075DF0.secCount = 0;
    D_80075DF0.nSectors = 0;
    D_80075DF0.frameSize = 0;
    D_80075DF0.dummy1 = 0;
    D_80075DF0.dummy2 = 0;
    D_80075DF0.frameCount = 0;
    D_8006E110 = 1;
    D_8006E114 = 0;
    switch (D_80095D88.unk3C) {
    case 1:
        return NULL;
    case 0:
        D_80095D88.unk0 = D_8009A1F4[movie].x;
        D_80095D88.unk4 = D_8009A1F4[movie].y;
        frames = D_8009A1F4[movie].frames;
        D_80095D88.unk14[0] = (u_long*)buffer;
        buffer += 0x19B00;
        D_80095D88.unk14[1] = (u_long*)buffer;
        buffer += 0x19B00;
        D_80095D88.unk1C = (u_long*)buffer;
        buffer += 0x2D00;
        D_80095D88.width = 320;
        D_80095D88.height = 224;
        D_80095D88.unk10 = frames;
        StSetRing((u_long*)buffer, 36);
        buffer += 0x12000;
        g_MovieCamera = &D_80077F3C;
        DecDCToutCallback(func_80036038);
        StSetStream(1, 0, -1, NULL, NULL);
        func_80033DAC(D_8009A1F4[movie].sector, func_80035D64);
        func_80033C20(D_8009A1F4[movie].params.volume.left, 0, D_8009A1F4[movie].params.volume.right, 0);
        D_800965E4 = 0;
        D_8009A060 = 0;
        break;
    case 2:
    case 3:
        D_80095D88.unk0 = D_8009A1F4[movie].x;
        D_80095D88.unk4 = D_8009A1F4[movie].y;
        D_80095D88.unk10 = D_8009A1F4[movie].frames;
        D_80095D88.width = D_8009A1F4[movie].params.size.width;
        D_80095D88.height = D_8009A1F4[movie].params.size.height;
        D_8006E0FC = (u_long*)buffer;
        buffer += ((D_8009A1F4[movie].size + 3) >> 2) * 4;
        D_80095D88.unk14[0] = (u_long*)buffer;
        buffer += 0xC800;
        D_80095D88.unk14[1] = (u_long*)buffer;
        buffer += 0xC800;
        D_80095D88.unk1C = (u_long*)buffer;
        buffer += 0x1C00;
        DecDCToutCallback(func_80036190);
        func_80033C20(255, 0, 255, 0);
        StSetStream(0, 0, -1, NULL, NULL);
        SystemLoadFileBySector(D_8009A1F4[movie].sector, D_8009A1F4[movie].size, D_8006E0FC, func_80035D64);
        D_800965E4 = 1;
        D_8009A060 = 1;
        break;
    }
    return buffer;
}

// The original keeps the address of the state in a register across the call.
// This compiler does that for an access through a pointer or a field, not for
// a plain global, so the state is read and written through a pointer here.
void CdOpMovieBuffer(void) {
    u32* op = &D_80071A60;
    s16 free;
    s16 over;

    if (*op == 9) { // CDOP_MOVIE_BUFFER
        if (D_80095D88.unk3C == 0) {
            StRingStatus(&free, &over);
            if (over < 8) {
                return;
            }
        }
        *op = 10; // CDOP_MOVIE_READY
        D_8007EBD8->isrgb24 = 0;
        D_8006E108 = 0;
        D_8006E104 = 0;
        D_8006E100 = 0;
        D_80095D88.unk28 = 0;
    }
}

u_long* func_80035DC8(void);

s32 func_800354CC(void) {
    u_long* frame;
    u32 i;
    s32 id;

    if (D_80071A60 == 10) { // CDOP_MOVIE_READY
        if (D_80095D88.unk3C == 0) {
            i = 0x800000;
            while ((frame = func_80035DC8()) == NULL) {
                if (--i == 0) {
                    return 0;
                }
            }
            for (i = 0; i < sizeof(D_80077F3C) / sizeof(u_long); i++) {
                ((u_long*)&D_80077F3C)[i] = *frame++;
            }
            if (D_8006E108 != 0) {
                D_8006E108 = 0;
                D_80095D88.unk28 = D_8006E104;
            } else {
                id = D_80077F3C.unk26;
                if (D_8006E100 != id) {
                    D_8006E100 = id;
                    D_8006E104 = id;
                    D_8006E108 = 1;
                }
            }
            DecDCTvlc(frame, D_80095D88.unk14[D_80095D88.unk20]);
            StFreeRing(frame);
        } else {
            DecDCTvlc(SysCdromGetPackPointer(D_8006E0FC, 0), D_80095D88.unk14[D_80095D88.unk20]);
        }
        D_80071A60 = 8;
        D_8006E10C = 0;
    }
    return D_80071A60;
}

void SysMovieAbortPlay(void) {
    u32* op = &D_80071A60;
    RECT rect;

    switch (*op) {
    case 8:  // CDOP_MOVIE_PLAY
    case 9:  // CDOP_MOVIE_BUFFER
    case 10: // CDOP_MOVIE_READY
        CdControl(CdlPause, NULL, NULL);
        if (D_80095D88.unk3C == 0) {
            StUnSetRing();
        }
        DecDCToutCallback(NULL);
        *op = 0;
        D_800965E4 = 0;
        D_8009A060 = 0;
        if (D_8007EBD8->isrgb24) {
            rect.x = 0;
            rect.y = 0;
            rect.w = D_8007EBD0->clip.w * 3 / 2;
            rect.h = 480;
            ClearImage(&rect, 0, 0, 0);
            DrawSync(0);
        }
        break;
    }
}

// The movie loop inlines the abort checks separately from SysMovieAbortPlay.
static inline void MovieAbortPlay(void) {
    RECT rect;

    if ((u32)D_80071A60 > 10) {
        return;
    }
    if ((u32)D_80071A60 < 8) {
        return;
    }
    CdControl(CdlPause, NULL, NULL);
    if (!D_80095D88.unk3C) {
        StUnSetRing();
    }
    DecDCToutCallback(NULL);
    D_80071A60 = 0;
    D_800965E4 = 0;
    D_8009A060 = 0;
    if (D_8007EBD8->isrgb24) {
        rect.x = 0;
        rect.y = 0;
        rect.w = D_8007EBD0->clip.w * 3 / 2;
        rect.h = 480;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
    }
}

void CdOpMoviePlay(void) {
    CdlLOC loc;
    u16 x;
    u16 y;
    s16 right;

    D_8007EBD8->isrgb24 = D_8006E104;
    x = D_8007EBD0->clip.x;
    D_80095D88.x = x;
    y = D_8007EBD0->clip.y;
    D_80095D88.y = y;
    right = (u16)D_8007EBD0->clip.x + D_80095D88.width;
    D_80095D88.unk38 = right;
    D_80095D88.unk3A = (u16)D_8007EBD0->clip.y + D_80095D88.height;
    D_80095D88.slice.x = x + D_80095D88.unk0;
    D_80095D88.slice.y = y + D_80095D88.unk4;
    D_80095D88.slice.h = D_80095D88.height;
    if (!D_80095D88.unk28) {
        D_80095D88.slice.w = 16;
    } else {
        D_80095D88.slice.w = 24;
        D_80095D88.unk38 = right * 3 / 2;
    }
    switch (D_80095D88.unk3C) {
    case 0:
        DecDCTin(D_80095D88.unk14[D_80095D88.unk20], D_80095D88.unk28);
        DecDCTout(D_80095D88.unk1C, D_80095D88.slice.w * D_80095D88.slice.h / 2);
        while (!func_80035F14()) {
            StSetMask(1, StGetBackloc(&loc), -1);
            func_80035CF0(&loc);
        }
        func_80036100();
        if (D_80095D88.unk24 == 1) {
            MovieAbortPlay();
        }
        if (!D_8006E10C && ((StHEADER*)D_80075D00)->frameCount >= D_80095D88.unk10 - 15) {
            g_AkaoCmd.opcode = AKAO_CD_VOL_SLIDE_FROM_CURR;
            g_AkaoCmd.params[0] = 30;
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
            D_8006E10C = 1;
        }
        break;
    case 2:
        DecDCTin(D_80095D88.unk14[D_80095D88.unk20], 2);
        DecDCTout(D_80095D88.unk1C, D_80095D88.slice.w * D_80095D88.slice.h / 2);
        D_80095D88.unk20 = !D_80095D88.unk20;
        DecDCTvlc(SysCdromGetPackPointer(D_8006E0FC, D_8006E110), D_80095D88.unk14[D_80095D88.unk20]);
        if (D_8006E110++ >= D_80095D88.unk10) {
            D_8006E110 = 0;
        }
        func_80036100();
        break;
    case 3:
        DecDCTin(D_80095D88.unk14[D_80095D88.unk20], 2);
        DecDCTout(D_80095D88.unk1C, D_80095D88.slice.w * D_80095D88.slice.h / 2);
        D_80095D88.unk20 = !D_80095D88.unk20;
        DecDCTvlc(SysCdromGetPackPointer(D_8006E0FC, D_8006E110), D_80095D88.unk14[D_80095D88.unk20]);
        if (D_8006E110++ >= D_80095D88.unk10) {
            MovieAbortPlay();
        }
        func_80036100();
        break;
    }
}

void func_80035CF0(CdlLOC* loc) {
    u_char mode[4];

    mode[0] = CdlModeSpeed;
    do {
        while (CdControl(CdlSetloc, (u_char*)loc, NULL) == 0) {
        }
        while (CdControl(CdlSetmode, mode, NULL) == 0) {
        }
        VSync(3);
    } while (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT | CdlModeSize1) == 0);
}

void func_80035D64(void) {
    D_80071A60 = 9; // CDOP_MOVIE_BUFFER
    if (D_80095D88.unk3C == 0) {
        while (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT | CdlModeSize1) == 0) {
            while (CdControl(CdlSetloc, (u_char*)&D_80071A68, NULL) == 0) {
            }
        }
    }
}

// Waits for the next frame of the stream. D_80075D00 receives its sector header, an StHEADER.
u_long* func_80035DC8(void) {
    u_long* addr;
    s32 timeout;

    timeout = 0x800000;
    while (StGetNext(&addr, (u_long**)&D_80075D00) != 0) {
        if (--timeout == 0) {
            return NULL;
        }
    }
    if (((StHEADER*)D_80075D00)->frameCount >= D_80095D88.unk10) {
        D_80095D88.unk24 = 1;
    }
    if (D_8006E114 >= ((StHEADER*)D_80075D00)->frameCount) {
        D_80095D88.unk24 = 1;
    }
    if (D_80095D88.width != ((StHEADER*)D_80075D00)->width || D_80095D88.height != ((StHEADER*)D_80075D00)->height) {
        D_80095D88.width = ((StHEADER*)D_80075D00)->width;
        D_80095D88.height = ((StHEADER*)D_80075D00)->height;
        if (D_80095D88.unk28 == 0) {
            D_80095D88.unk38 = D_80095D88.width;
            D_80095D88.unk3A = D_80095D88.height;
            D_80095D88.slice.h = D_80095D88.height;
        } else {
            D_80095D88.unk38 = D_80095D88.width * 3 >> 1;
            D_80095D88.unk3A = D_80095D88.height;
            D_80095D88.slice.h = D_80095D88.height;
        }
    }
    D_8006E114 = ((StHEADER*)D_80075D00)->frameCount;
    return addr;
}

s32 func_80035F14(void) {
    u_long* frame;
    u32 i;
    s32 id;

    i = 0x800000;
    while ((frame = func_80035DC8()) == NULL) {
        if (--i == 0) {
            return 0;
        }
    }
    for (i = 0; i < sizeof(D_80077F3C) / sizeof(u_long); i++) {
        ((u_long*)&D_80077F3C)[i] = *frame++;
    }
    if (D_8006E108 != 0) {
        D_8006E108 = 0;
        D_80095D88.unk28 = D_8006E104;
    } else {
        id = D_80077F3C.unk26;
        if (D_8006E100 != id) {
            D_8006E100 = id;
            D_8006E104 = id;
            D_8006E108 = 1;
        }
    }
    D_80095D88.unk20 = D_80095D88.unk20 ? 0 : 1;
    DecDCTvlc(frame, D_80095D88.unk14[D_80095D88.unk20]);
    StFreeRing(frame);
    return 1;
}

void func_80036038(void) {
    if (StCdIntrFlag != 0) {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }
    LoadImage(&D_80095D88.slice, D_80095D88.unk1C);
    D_80095D88.slice.x += D_80095D88.slice.w;
    if (D_80095D88.slice.x < D_80095D88.unk38) {
        DecDCTout(D_80095D88.unk1C, D_80095D88.slice.w * D_80095D88.slice.h / 2);
    } else {
        D_8006E118 = 1;
    }
}

void func_80036100(void) {
    s32 timeout;

    if (D_80071A60 != 8) { // CDOP_MOVIE_PLAY
        return;
    }
    timeout = 0x800000;
    while (D_8006E118 == 0) {
        if (--timeout == 0) {
            D_8006E118 = 1;
            D_80095D88.slice.x = D_80095D88.x + D_80095D88.unk0;
            D_80095D88.slice.y = D_80095D88.y + D_80095D88.unk4;
        }
    }
    D_8006E118 = 0;
}

void func_80036190(void) {
    LoadImage(&D_80095D88.slice, D_80095D88.unk1C);
    D_80095D88.slice.x += D_80095D88.slice.w;
    if (D_80095D88.slice.x < D_80095D88.unk38) {
        DecDCTout(D_80095D88.unk1C, D_80095D88.slice.w * D_80095D88.slice.h / 2);
    } else {
        D_8006E118 = 1;
    }
}

// func_80036244 follows at 0x80036244, after two data words in .text
// (D_8003623C and D_80036240, which it writes). That piece, 0x8003623C to
// 0x80036298, is hand-written assembly and is its own segment in config/us.yaml
// (asm/us/main/3623C.s). The closest C gives the same 19 instructions with
// three other registers. The native build has a C version in src/pc/main.c.
