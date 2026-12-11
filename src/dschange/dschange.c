//! PSYQ=3.3 CC1=2.6.3
#include "common.h"
#include <game.h>
#include <libcd.h>
#include <akao.h>

enum { LBA_MOVIE_OVER = 128000, LBA_MOVIE_OVER2 = 128128 };

#define PAD_SOFT_RESET (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_SELECT | PAD_START)
#define PAD_ANY_BUTTON (PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)

extern Yamada D_800A1580[];
extern s32 D_800A15E0;
extern DRAWENV D_800A15E4[2];
extern DISPENV D_800A169C[2];
extern DISPENV* D_800A16C4;
extern DRAWENV* D_800A16C8;
extern u32 D_800A16CC;
extern u32 D_800A16D0;
extern u32 D_800A16D4;
extern u32 D_800A16D8;
extern u32 D_800A16DC;
extern u32 D_800A16E0;
extern OT_TYPE D_800A16E4[2];
extern TILE D_800A16EC[2];
extern DR_MODE D_800A170C[2];

void func_80034104(void);
s32 func_80034150(void);

static inline s32 DsChangeStartFrame(void) {
    u32 pad0;
    u32 pad1;
    u32 old0;
    u32 old1;

    DrawSync(0);
    VSync(0);
    D_800A15E0 = D_800A15E0 == 0;
    PutDispEnv(&D_800A169C[D_800A15E0]);
    PutDrawEnv(&D_800A15E4[D_800A15E0]);
    D_800A16C4 = &D_800A169C[D_800A15E0];
    D_800A16C8 = &D_800A15E4[D_800A15E0];

    pad0 = InputReadPadsRaw();
    old0 = D_800A16CC;
    old1 = D_800A16D0;
    pad1 = pad0 >> 16;

    D_800A16D4 = pad0;
    D_800A16D8 = pad1;
    D_800A16CC = ~pad0;
    D_800A16D0 = ~pad1;
    D_800A16DC = old0 & pad0;
    D_800A16E0 = old1 & pad1;

    return D_800A15E0;
}

static inline void DsChangeInitGraph(s32 h) {
    RECT rect; // never used, but it is still part of the stack frame
    s32 y;
    s32 res;

    y = (h != 480) ? 240 : 0;
#ifndef PLATFORM_PSYZ
    while ((res = BreakDraw()) == -1) {
        VSync(0);
    }
    if (res != 0) {
        do {
        } while (IsIdleGPU(1) != 0);
    }
#endif
    ResetGraph(1);
    SetDefDrawEnv(&D_800A15E4[0], 0, 0, 640, h);
    SetDefDispEnv(&D_800A169C[0], 0, y, 640, h);
    SetDefDrawEnv(&D_800A15E4[1], 0, y, 640, h);
    SetDefDispEnv(&D_800A169C[1], 0, 0, 640, h);
    D_800A169C[1].isrgb24 = 0;
    D_800A169C[0].isrgb24 = 0;
    D_800A169C[0].isinter = D_800A169C[1].isinter = 1;
    D_800A15E4[1].isbg = 0;
    D_800A15E4[0].isbg = 0;
    D_800A15E4[1].dfe = 0;
    D_800A15E4[0].dfe = 0;
    D_800A15E4[1].dtd = 0;
    D_800A15E4[0].dtd = 0;
    D_800A15E4[1].tpage = 0;
    D_800A15E4[0].tpage = 0;
    D_800A15E4[0].r0 = 0;
    D_800A15E4[0].g0 = 0;
    D_800A15E4[0].b0 = 0;
    D_800A15E4[1].r0 = 0;
    D_800A15E4[1].g0 = 0;
    D_800A15E4[1].b0 = 0;
    D_800A15E0 = 0;
}

s32 DSCHANGE_WaitDiskLoop(s32 diskNo) {
    RECT rect;
    u8 cdResult[8];
    s32 ode;
    s32 buf;
    s32 skip;
    s16 fade;
    s32 i;
    s16 n;
    u8* src;

    i = (diskNo - 1) * 2;
    SysCdromLoadLzs(((s32*)D_800A1580)[i], ((s32*)D_800A1580)[i + 1], (u_long*)0x800B0000, NULL);
    i = VSync(-1) % 9 * 2 + 6; // skip the 3 disk images
    SysCdromStartLoadLzs(((s32*)D_800A1580)[i], ((s32*)D_800A1580)[i + 1], (u_long*)0x800C8000, NULL);

    SetDispMask(0);
    DsChangeInitGraph(480);
    rect.x = 0;
    rect.y = 0;
    rect.w = 640;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    DsChangeStartFrame();
    while (SystemCdromReadChain() != 0) {
    }
    DsChangeStartFrame();
    SetDispMask(1);

    while (1) {
        for (fade = 0xFF; fade >= 0; fade -= 4) {
            buf = DsChangeStartFrame();
            ode = GetODE() ^ 1;
            src = (u8*)((ode * 0x320) + 0x800B0000);
            setRECT(&rect, 0x78, 0x154, 0x190, 1);
            rect.y = ode + 0x154;
            while (rect.y < 0x1CC) {
                LoadImage(&rect, (u_long*)src);
                rect.y += 2;
                src += 0x640;
            }
            src = (u8*)((ode * 0x320) + 0x800C8000);
            setRECT(&rect, 0x78, 0x20, 0x190, 1);
            rect.y = ode + 0x20;
            while (rect.y < 0x14C) {
                LoadImage(&rect, (u_long*)src);
                rect.y += 2;
                src += 0x640;
            }
            ClearOTagR(&D_800A16E4[buf], 1);
            SetTile(&D_800A16EC[buf]);
            SetSemiTrans(&D_800A16EC[buf], 1);
            (&D_800A16EC[buf])->r0 = fade;
            (&D_800A16EC[buf])->g0 = fade;
            (&D_800A16EC[buf])->b0 = fade;
            (&D_800A16EC[buf])->x0 = 0x78;
            (&D_800A16EC[buf])->y0 = 0x20;
            (&D_800A16EC[buf])->w = 0x190;
            (&D_800A16EC[buf])->h = 0x1C0;
            AddPrim(&D_800A16E4[buf], &D_800A16EC[buf]);
            SetDrawMode(&D_800A170C[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
            AddPrim(&D_800A16E4[buf], &D_800A170C[buf]);
            DrawOTag(&D_800A16E4[buf]);
        }

        skip = 0;
        func_80034104();
        do {
            DsChangeStartFrame();
            if (D_800A16D4 == PAD_SOFT_RESET) {
                skip = 1;
                goto fade_out;
            }
            if (D_800A16DC & PAD_ANY_BUTTON) {
                goto fade_out;
            }
            CdControlB(CdlNop, NULL, cdResult);
        } while (!(cdResult[0] & CdlStatShellOpen));
        do {
            DsChangeStartFrame();
            if (D_800A16D4 == PAD_SOFT_RESET) {
                skip = 1;
                break;
            }
            if (D_800A16DC & PAD_ANY_BUTTON) {
                break;
            }
            CdControlB(CdlNop, NULL, cdResult);
        } while (cdResult[0] & CdlStatShellOpen);

    fade_out:
        for (n = 0x40; n != 0; n--) {
            buf = DsChangeStartFrame();
            ClearOTagR(&D_800A16E4[buf], 1);
            SetTile(&D_800A16EC[buf]);
            SetSemiTrans(&D_800A16EC[buf], 1);
            (&D_800A16EC[buf])->r0 = 8;
            (&D_800A16EC[buf])->g0 = 8;
            (&D_800A16EC[buf])->b0 = 8;
            (&D_800A16EC[buf])->x0 = 0;
            (&D_800A16EC[buf])->y0 = 0;
            (&D_800A16EC[buf])->w = 640;
            (&D_800A16EC[buf])->h = 480;
            AddPrim(&D_800A16E4[buf], &D_800A16EC[buf]);
            SetDrawMode(&D_800A170C[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
            AddPrim(&D_800A16E4[buf], &D_800A170C[buf]);
            DrawOTag(&D_800A16E4[buf]);
        }

        if (func_80034150() != 0) {
            continue;
        }
        if (skip == 1) {
            return 1;
        }
        if (SYS_GetDiskNo() == diskNo) {
            return 0;
        }
    }
}

void DSCHANGE_GameOver(void) {
    RECT rect;
    s32 ode;
    s32 buf;
    s16 fade;
    u8* src;

    SetDispMask(0);
    DsChangeInitGraph(480);
    SysCdromLoadFile(LBA_MOVIE_OVER2, 0x800, (u_long*)0x800B0000, NULL);
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = 0x800B0000;
    AkaoExec();
    SysCdromLoadLzs(LBA_MOVIE_OVER, 0x40000, (u_long*)0x800B0000, NULL);
    rect.w = 640;
    rect.x = 0;
    rect.y = 0;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    DsChangeStartFrame();
    while (SystemCdromReadChain() != 0) {
    }
    SetDispMask(1);

    for (fade = 0xFF; fade >= 0; fade -= 4) {
        buf = DsChangeStartFrame();
        ode = GetODE() ^ 1;
        src = (u8*)((ode * 0x480) + 0x800B0000);
        setRECT(&rect, 0x20, 0x20, 0x240, 1);
        rect.y = ode + 0x20;
        while (rect.y < 0x1C0) {
            LoadImage(&rect, (u_long*)src);
            rect.y += 2;
            src += 0x900;
        }
        ClearOTagR(&D_800A16E4[buf], 1);
        SetTile(&D_800A16EC[buf]);
        SetSemiTrans(&D_800A16EC[buf], 1);
        (&D_800A16EC[buf])->r0 = fade;
        (&D_800A16EC[buf])->g0 = fade;
        (&D_800A16EC[buf])->b0 = fade;
        (&D_800A16EC[buf])->x0 = 0x20;
        (&D_800A16EC[buf])->y0 = 0x20;
        (&D_800A16EC[buf])->w = 0x240;
        (&D_800A16EC[buf])->h = 0x1A0;
        AddPrim(&D_800A16E4[buf], &D_800A16EC[buf]);
        SetDrawMode(&D_800A170C[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
        AddPrim(&D_800A16E4[buf], &D_800A170C[buf]);
        DrawOTag(&D_800A16E4[buf]);
        if (D_800A16DC & (PAD_ANY_BUTTON | PAD_SELECT | PAD_START)) {
            break;
        }
    }
    while (!(D_800A16DC & (PAD_ANY_BUTTON | PAD_SELECT | PAD_START))) {
        DsChangeStartFrame();
    }

    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 0x3C;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    for (fade = 0x40; fade != 0; fade--) {
        buf = DsChangeStartFrame();
        ClearOTagR(&D_800A16E4[buf], 1);
        SetTile(&D_800A16EC[buf]);
        SetSemiTrans(&D_800A16EC[buf], 1);
        (&D_800A16EC[buf])->r0 = 8;
        (&D_800A16EC[buf])->g0 = 8;
        (&D_800A16EC[buf])->b0 = 8;
        (&D_800A16EC[buf])->x0 = 0;
        (&D_800A16EC[buf])->y0 = 0;
        (&D_800A16EC[buf])->w = 640;
        (&D_800A16EC[buf])->h = 480;
        AddPrim(&D_800A16E4[buf], &D_800A16EC[buf]);
        SetDrawMode(&D_800A170C[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
        AddPrim(&D_800A16E4[buf], &D_800A170C[buf]);
        DrawOTag(&D_800A16E4[buf]);
    }
}

#ifdef PLATFORM_PSYZ
// The PS1 build obtains these objects from the overlay data segments.
Yamada D_800A1580[] = {
    {128129, 28051},  {128143, 28391},  {128157, 28477},  {128171, 145964}, {128243, 160255}, {128322, 112987},
    {128378, 134482}, {128444, 141402}, {128514, 192713}, {128609, 154508}, {128685, 133281}, {128751, 150725},
};
s32 D_800A15E0;
DRAWENV D_800A15E4[2];
DISPENV D_800A169C[2];
DISPENV* D_800A16C4;
DRAWENV* D_800A16C8;
u32 D_800A16CC;
u32 D_800A16D0;
u32 D_800A16D4;
u32 D_800A16D8;
u32 D_800A16DC;
u32 D_800A16E0;
OT_TYPE D_800A16E4[2];
TILE D_800A16EC[2];
DR_MODE D_800A170C[2];
#endif
