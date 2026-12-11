//! PSYQ=3.3 CC1=2.7.2
#include "battle_private.h"
#include "game.h"
#include <libetc.h>

static void BattleMenuUpdateHpMpBars(void);
void BattleMenuUpdateSelectorIcons(void);
void BattleMenuResetSelectorState(void);
s32 BattleMenuGetSelectorStatus(void);
void BattleMenuSetTargetMask(void);
s32 BattleMenuGetSelectorStatusAlt(void);
void func_800E58CC(void);
void func_800D9BF4(s16 id);
void BattleMenuDrawFrameWindows(OT_TYPE* ot, s16 id);
void BattleMenuDrawSlotNameList(void);
void BattleDrawPauseOverlay(OT_TYPE* ot);
void func_800E2098(void);
void func_800E2C6C(BattleMenuSlot* slot);
void func_800E3088(void);
void func_800E33A0(void);
void func_800E368C(s32 x, s32 y, s32 type);
void func_800E3B64(void);
void func_800E3E10(void);
void func_800E3FB4(void);
void func_800E4180(void);
void func_800E4394(void);
void func_800E5530(void);
void BattleMenuResetSelectorCursor(void);
// func_800E05E4 does not match if this is declared for the PS1 build: the u8
// return type makes the caller mask the result
#ifdef PLATFORM_PSYZ
u8 BattleMenuGetActivePartyByte(void);
#endif
void SysMenuDrawHpMpBar(MenuHpMpBar* bar);
void SysMenuDrawScrollbar(MenuScrollbar* bar);
void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, s32 value, s32 digits, s32 color);
void SysMenuSetWindowRect(MenuRect* rect, s32 x, s32 y, s32 w, s32 h);
void SysMenuDrawWindow(MenuRect* window);

extern u32 D_800F5778[];
extern u8 D_800F3168[];
extern u8 D_800F38A8;
extern u8 D_80158CFC;
extern s32 D_800F1994;
extern volatile s32 D_800F1998;
extern u8 D_800F3148[];
extern u8 D_800F32F8[];
extern u8 D_800F3314[];
extern u8 D_800F3318[];
extern u8 D_800F3320[];
extern DRAWENV D_800F57D8;
extern s16 D_8016208C;
extern s16 D_80162970;
extern MenuTable D_800F92E2; // D_800F90B4[0].table22E

static void BattleUnusedHook0(void) {}

static s32 BattleAbs32(s32 arg0) { return arg0 < 0 ? -arg0 : arg0; }

static void BattleUnusedHook1(void) {}

static void BattleEventLogClear(void) { D_800F199C = 0; }

static void BattleEventLogPush(s32 arg0) { D_800F9780[D_800F199C++] = arg0; }

static void BattleUnusedHook2(void) {}

void BattleSetVsyncMode(s8 arg0) { D_800F19A4 = arg0; }

int BattleFlipDoubleBuffer(void) {
    int ret;

    DrawSync(0);
    ret = VSync(D_800F19A4);
    // flip to the other of the two DB buffers
    g_cDb = (g_cDb == g_db) ? &g_db[1] : g_db;
    g_dbIndex ^= 1;
    return ret;
}

static void BattleTriggerSoundCommand(u16 arg0) {
    g_AkaoCmd.opcode = arg0;
    g_AkaoCmd.params[0] = arg0;
    g_AkaoCmd.params[1] = arg0;
    AkaoExec();
}

void BattlePlaySavemapDoneSound(void) {
    if (g_SavemapBusy) {
        BattleTriggerSoundCommand(AKAO_FLUSH_ALL_PENDING_UPDATES);
    }
    g_SavemapBusy = 0;
}

// Chains the ordering table segments of the draw buffer that is not on screen:
// each segment's link word takes the 24-bit address of the next segment. A
// native tag holds a whole pointer, so the native build links with setaddr.
#define DB_BACK g_db[g_dbIndex == 0]
#define DB_BACK_PTR ((g_dbIndex == 0) ? &g_db[1] : &g_db[0])
#ifdef PLATFORM_PSYZ
#define OT_LINK(ot, next) setaddr(&(ot), &(next))
#else
#define OT_LINK(ot, next) ((ot) = (u_long) & (next) & 0xFFFFFF)
#endif
void func_800D8B60(void) {
    OT_LINK(DB_BACK.unk40A4[0], DB_BACK_PTR->unk4070[0]);
    OT_LINK(DB_BACK.unk4070[1], DB_BACK_PTR->unk4078[0]);
    OT_LINK(DB_BACK.unk4078[1], DB_BACK_PTR->unk70[0xFFF]);
    OT_LINK(DB_BACK.unk70[0], DB_BACK_PTR->unk4080[8]);
    OT_LINK(DB_BACK.unk4080[0], DB_BACK_PTR->unk40E4[0]);
    OT_LINK(DB_BACK.unk40E4[1], DB_BACK_PTR->unk40EC[0]);
}

// The battle's VSync handler. After a buffer flip it shows the new buffer and
// sends its ordering table to the GPU. Every vblank it breaks into that
// drawing to draw the cursor list and the menu list, then reads the pad.
extern s32 D_80062FDC;
extern s32 D_800F1990;
extern OT_TYPE D_800F4E8C[2][0x40];
extern OT_TYPE D_800F508C[2][4];
extern DR_ENV D_800F50AC;
extern TILE D_800F512C[2];
static void BattleResetOtClipRegion(void);
static void BattleAddOtPrimClipped(OT_TYPE* ot);
static void BattleSetMenuPolyTable(void);
void BattleMenuDrawActiveWidgets(OT_TYPE* ot);
static void BattleMenuUpdate(void);
void func_800A38FC(void);

void func_800D8D78(void) {
    s32 rest;

    D_80062FDC = 0;
    if (D_800F1990 != g_dbIndex) {
        D_80062FDC = 1;
        PutDispEnv(&g_cDb->disp);
        PutDrawEnv(&g_cDb->draw);
        if (D_801620A0 == 0) {
            ClearImage(&g_cDb->draw.clip, g_cDb->draw.r0, g_cDb->draw.g0, g_cDb->draw.b0);
        }
        func_800D8B60();
        DrawOTag(&DB_BACK.unk40A4[15]);
        D_800F198C = g_BattleData.limitReadyMask;
        BattleResetOtClipRegion();
        D_800F199C = 0;
    }
    D_800F1994 ^= 1;
    BattleSetMenuPolyTable();
    ClearOTag(D_800F508C[D_800F1994], 2);
    ClearOTag(D_800F4E8C[D_800F1994], 0x40);
    rest = BreakDraw();
    if (rest != -1) {
        BattleAddOtPrimClipped(D_800F508C[D_800F1994]);
        while (IsIdleGPU(1)) {
        }
        ContinueDraw(D_800F508C[D_800F1994], rest);
    }
    setTile(&D_800F512C[D_800F1994]);
    setXY0(&D_800F512C[D_800F1994], 0, 0);
    setWH(&D_800F512C[D_800F1994], 0x140, 0x4A);
    setRGB0(&D_800F512C[D_800F1994], 0, 0, 0);
    AddPrim(D_800F4E8C[D_800F1994], &D_800F512C[D_800F1994]);
    SetDefDrawEnv(&D_800F57D8, 0, ((g_dbIndex == 0) ? 0xF0 : 0) + 0xA6, 0x140, 0x4A);
    D_800F57D8.isbg = 0;
    D_800F57D8.dfe = 1;
    SetDrawEnv(&D_800F50AC, &D_800F57D8);
    AddPrim(D_800F4E8C[D_800F1994], &D_800F50AC);
    BattleMenuDrawActiveWidgets(&D_800F4E8C[D_800F1994][1]);
    rest = BreakDraw();
    if (rest != -1) {
        while (IsIdleGPU(1)) {
        }
        ContinueDraw(D_800F4E8C[D_800F1994], rest);
    }
    InputUpdateKeyStates();
    if (D_800F1990 != g_dbIndex) {
        D_800F1990 = g_dbIndex;
        InputUpdateBattleKeyStates();
        D_80062D98 = g_SavemapBusy;
    }
    if (!g_SavemapBusy) {
        BattleMenuUpdate();
    }
    if ((g_Pad0KeysPressed & 0x800) && D_80163C7C == 4) {
        g_SavemapBusy ^= 1;
        BattleTriggerSoundCommand(g_SavemapBusy ? 0x99 : 0x98);
    }
    if (!g_SavemapBusy) {
        func_800A38FC();
    }
    D_800F1998++;
}

void func_800D91DC(s32 w, s32 h, s32 z, u8 r, u8 g, u8 b) {
    DB* db = g_db;

    InputUpdateKeyStates();
    InputUpdateBattleKeyStates();
    InitGeom();
    SetGeomOffset(w / 2, h / 2);
    SetGeomScreen(z);
    SetDefDrawEnv(&db[0].draw, 0, 0, 0x140, 0x1D8);
    db[0].draw.isbg = 1;
    db[0].draw.dfe = 1;
    PutDrawEnv(&db[0].draw);
    VSync(0);
    SetDefDrawEnv(&db[0].draw, 0, 0, w, h - 0x4A);
    SetDefDrawEnv(&db[1].draw, 0, 0xF0, w, h - 0x4A);
    SetDefDispEnv(&db[0].disp, 0, 0xF0, w, h);
    SetDefDispEnv(&db[1].disp, 0, 0, w, h);
    db[0].draw.clip.y += 8;
    db[0].draw.clip.h -= 8;
    db[1].draw.clip.y += 8;
    db[1].draw.clip.h -= 8;
    db[0].draw.isbg = db[1].draw.isbg = 0;
    db[0].draw.dfe = db[1].draw.dfe = 0;
    db[0].draw.dtd = db[1].draw.dtd = 1;
    db[1].draw.r0 = db[0].draw.r0 = r;
    db[0].draw.g0 = g;
    db[0].draw.b0 = b;
    db[1].draw.g0 = g;
    db[1].draw.b0 = b;
}

static void BattleUnusedHook3(void) {}

extern s16 D_800F3898[2];
extern s16 D_801518E0;
s32 BattleMenuGetStringWidth(void);

void func_800D93E4(OT_TYPE* ot) {
    s16 x;
    s16 y;

    if (D_80162974) {
        setTile(g_PolyPtr.tile);
        SetSemiTrans(g_PolyPtr.tile, 1);
        g_PolyPtr.tile->x0 = 0;
        g_PolyPtr.tile->y0 = 0;
        g_PolyPtr.tile->w = 0x140;
        g_PolyPtr.tile->h = 0x4A;
        g_PolyPtr.tile->r0 = g_BattleScreenFadeR;
        g_PolyPtr.tile->g0 = g_BattleScreenFadeG;
        g_PolyPtr.tile->b0 = g_BattleScreenFadeB;
        AddPrim(&ot[0x23], g_PolyPtr.tile++);
        SetDefDrawEnv(&D_800F57D8, 0, ((g_dbIndex == 0) ? 0xF0 : 0) + 0xA6, 0x140, 0x4A);
        D_800F57D8.dfe = 1;
        D_800F57D8.isbg = 0;
        D_800F57D8.tpage = 0x5F;
        SetDrawEnv(g_PolyPtr.dr_env, &D_800F57D8);
        AddPrim(&ot[0x23], g_PolyPtr.dr_env);
        g_PolyPtr.dr_env++;
    }
    switch (D_800F3896) {
    case 1:
        if (D_800F514C[1] != 2) {
            return;
        }
        D_800F3898[0] = D_800F1E54[1].x + D_800F90B4[D_800F38A0].table00.column * 44 - 18 +
                        (D_800F90B4[D_800F38A0].table00.column ? 8 : 0);
        D_800F3898[1] = D_800F1E54[1].y + D_800F90B4[D_800F38A0].table00.row * 12 + 7;
        break;
    case 0x18:
        if (D_800F514C[0x18] != 2) {
            return;
        }
        if (D_801518E0 != 0) {
            return;
        }
        D_800F3898[0] = D_800F1E54[0x18].x - 0x12;
        D_800F3898[1] = D_800F1E54[0x18].y + D_800F90B4[D_800F38A1].table5A.row * 15 + 11;
        break;
    case 2:
    case 3:
        x = D_800F1E54[D_800F3896].x;
        y = D_800F1E54[D_800F3896].y;
        D_800F3898[0] = x - 0x12;
        D_800F3898[1] = y + 8;
        break;
    case 5:
        if (D_800F514C[5] != 2) {
            return;
        }
        D_800F3898[0] = 0x14;
        D_800F3898[1] = D_800F90B4[D_800F38A0].widget.cursorRow * 16 + 0x10;
        break;
    case 6:
        if (D_800F514C[6] != 2) {
            return;
        }
        D_800F3898[0] = D_800F90B4[D_800F38A0].table24.column * 78 - 3;
        D_800F3898[1] = D_800F90B4[D_800F38A0].table24.row * 16 + 0x10;
        break;
    case 7:
        if (D_800F514C[7] != 2) {
            return;
        }
        D_800F3898[0] = 0x1E;
        D_800F3898[1] = D_800F90B4[D_800F38A0].table36.row * 16 + 0x10;
        break;
    case 4:
        if (D_800F514C[4] != 2) {
            return;
        }
        D_800F3898[0] = D_800F90B4[D_800F38A0].table48.column ? 0x78 : 0;
        D_800F3898[1] = D_800F90B4[D_800F38A0].table48.row * 16 + 0x10;
        break;
    case 0x14:
        if (D_800F514C[0x14] != 2) {
            return;
        }
        D_800F3898[0] = D_800F1E54[0x14].x - 0x12;
        D_800F3898[1] = D_800F1E54[0x14].y + 7 + D_800F90B4[D_800F38A0].table6C.row * 12;
        break;
    case 0x13:
        if (D_800F514C[0x13] != 2) {
            return;
        }
        D_800F3898[0] = D_800F1E54[0x13].x - 0x12;
        D_800F3898[1] = D_800F1E54[0x13].y + 8 + D_800F92E2.row * 16;
        break;
    case 0x1C:
        if (D_800F514C[0x1C] != 2) {
            return;
        }
        if (D_800F57D4 != 0) {
            return;
        }
        D_800F3898[0] = D_800F1E54[0x1C].x + 20 + D_800F90B4[0].table7E.column * 72;
        D_800F3898[1] = D_800F1E54[0x1C].y + 0x1F;
        break;
    case 9:
        if (D_800F514C[9] != 2) {
            return;
        }
        D_800F3898[0] = D_800F1E54[9].x + 10 + D_800F90B4[0].table90.column * (BattleMenuGetStringWidth() + 0x20);
        D_800F3898[1] = D_800F1E54[9].y + 0x1F;
        break;
    case 0:
    default:
        return;
    }
    if (g_Pad0Keys & 0x80) {
        return;
    }
    setSprt(g_PolyPtr.sprt);
    SetSemiTrans(g_PolyPtr.sprt, 1);
    SetShadeTex(g_PolyPtr.sprt, 1);
    g_PolyPtr.sprt->x0 = D_800F3898[0];
    g_PolyPtr.sprt->y0 = D_800F3898[1];
    g_PolyPtr.sprt->u0 = 0xE0;
    g_PolyPtr.sprt->v0 = 8;
    g_PolyPtr.sprt->clut = GetClut(0x100, 0x1E1);
    g_PolyPtr.sprt->w = 0x18;
    g_PolyPtr.sprt->h = 0x10;
    AddPrim(&ot[0x23], g_PolyPtr.sprt);
    g_PolyPtr.sprt++;
    SetDefDrawEnv(&D_800F57D8, 0, ((g_dbIndex == 0) ? 0xF0 : 0) + 0xA6, 0x140, 0x4A);
    D_800F57D8.dfe = 1;
    D_800F57D8.isbg = 0;
    D_800F57D8.tpage = 0x5F;
    SetDrawEnv(g_PolyPtr.dr_env, &D_800F57D8);
    AddPrim(&ot[0x23], g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}

void func_800D9BF4(s16 id) {
    SetDefDrawEnv(&D_800F57D8, D_800F1E54[id].x, D_800F1E54[id].y + ((g_dbIndex == 0) ? 0xF0 : 0) + 0xA6,
                  D_800F1E54[id].w, D_800F1E54[id].h);
    D_800F57D8.isbg = 0;
    D_800F57D8.dfe = 1;
    D_800F57D8.clip.x = D_800F1E54[id].halfW + D_800F1E54[id].x;
    D_800F57D8.clip.y = D_800F1E54[id].halfH + ((g_dbIndex == 0) ? 0xF0 : 0) + D_800F1E54[id].y + 0xA9;
    D_800F57D8.clip.w = D_800F1E54[id].unkC;
    D_800F57D8.clip.h = D_800F1E54[id].unkE - 6;
    D_800F57D8.tpage = 0x5F;
    SetDrawEnv(g_PolyPtr.dr_env, &D_800F57D8);
    AddPrim(g_CurrentOT, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}

s16 BattleGetStatusFlashState(s16 arg0) { return D_800F514C[arg0]; }

void BattleMenuWidgetOpen(s16 x, s16 y, s16 id) {
    D_800F514C[id] = 1;
    if (x != -1 && y != -1) {
        D_800F1E54[id].x = x;
        D_800F1E54[id].y = y;
    }
    D_800F1E54[id].unkE = D_800F1E54[id].unkC = 1;
    D_800F1E54[id].halfW = D_800F1E54[id].w / 2;
    D_800F1E54[id].halfH = D_800F1E54[id].h / 2;
    D_800F2F8C[id]();
}

static void BattleSetStatusFlashState(s16 arg0) { D_800F514C[arg0] = 3; }

static void BattleResetOtClipRegion(void) {
    D_800F311C = 0;
    D_800FAFEC = -0x100;
    D_800FAFF0 = -0x100;
}

extern s16 D_800FAFE4;
extern SPRT D_800F516C[2];
extern DR_ENV D_800F531C[2];
extern DRAWENV D_800F551C[2];

void func_800D9FA4(OT_TYPE* ot, s16 x, s16 y) {
    setSprt(&D_800F516C[D_800F1994]);
    setSemiTrans(&D_800F516C[D_800F1994], 1);
    setShadeTex(&D_800F516C[D_800F1994], 1);
    D_800F516C[D_800F1994].x0 = x;
    D_800F516C[D_800F1994].y0 = y;
    if (D_800FAFE4 != 0) {
        if (D_800FAFE4 == 2) {
            D_800F516C[D_800F1994].u0 = 0x28;
            D_800F516C[D_800F1994].v0 = 0x10;
            D_800F516C[D_800F1994].clut = GetClut(0x100, 0x1E7);
        } else {
            D_800F516C[D_800F1994].u0 = 0xE0;
            D_800F516C[D_800F1994].v0 = 8;
            D_800F516C[D_800F1994].clut = GetClut(0x100, 0x1E1);
        }
    } else {
        D_800F516C[D_800F1994].u0 = 0xC8;
        D_800F516C[D_800F1994].v0 = 8;
        D_800F516C[D_800F1994].clut = GetClut(0x100, 0x1E1);
    }
    D_800F516C[D_800F1994].w = 0x18;
    D_800F516C[D_800F1994].h = 0x10;
    addPrim(ot, &D_800F516C[D_800F1994]);
    SetDefDrawEnv(&D_800F551C[D_800F1994], 0, (g_dbIndex == 0) ? 0xF0 : 0, 0x140, 0xA6);
    D_800F551C[D_800F1994].clip.y += 8;
    D_800F551C[D_800F1994].clip.h -= 8;
    D_800F551C[D_800F1994].isbg = 0;
    D_800F551C[D_800F1994].dfe = 1;
    D_800F551C[D_800F1994].tpage = 0x5F;
    SetDrawEnv(&D_800F531C[D_800F1994], &D_800F551C[D_800F1994]);
    addPrim(ot, &D_800F531C[D_800F1994]);
}

extern SPRT D_800F5194[2][4];
extern SPRT D_800F5234[2];
extern TILE D_800F525C[2][6];
extern DR_ENV D_800F539C[2];
extern DR_ENV D_800F541C[2];
extern DR_ENV D_800F549C[2];

// Draws the cursor's backing: the sprite of the cursor area (two sprites when
// it straddles x = 0x100), a black tile, and the draw environment.
void func_800DA380(OT_TYPE* ot, s16 x, s16 y) {
    s16 tpx;
    s16 tpy;

    if (g_dbIndex) {
        if (x > 0xE8 && x < 0x100) {
            setSprt(&D_800F5194[D_800F1994][0]);
            SetShadeTex(&D_800F5194[D_800F1994][0], 1);
            D_800F5194[D_800F1994][0].x0 = 0x100 - x;
            D_800F5194[D_800F1994][0].y0 = 0;
            D_800F5194[D_800F1994][0].u0 = 0;
            D_800F5194[D_800F1994][0].v0 = y;
            D_800F5194[D_800F1994][0].w = x - 0xE8;
            D_800F5194[D_800F1994][0].h = 0x10;
            addPrim(ot, &D_800F5194[D_800F1994][0]);
            SetDefDrawEnv(&D_800F551C[D_800F1994], 2, 0x196, 0x18, 0x10);
            D_800F551C[D_800F1994].isbg = 0;
            D_800F551C[D_800F1994].dfe = 1;
            D_800F551C[D_800F1994].tpage = GetTPage(2, 0, 0x100, 0);
            SetDrawEnv(&D_800F539C[D_800F1994], &D_800F551C[D_800F1994]);
            addPrim(ot, &D_800F539C[D_800F1994]);
            setSprt(&D_800F5194[D_800F1994][1]);
            SetShadeTex(&D_800F5194[D_800F1994][1], 1);
            D_800F5194[D_800F1994][1].x0 = 0;
            D_800F5194[D_800F1994][1].y0 = 0;
            D_800F5194[D_800F1994][1].u0 = x;
            D_800F5194[D_800F1994][1].v0 = y;
            D_800F5194[D_800F1994][1].w = 0x100 - x;
            D_800F5194[D_800F1994][1].h = 0x10;
            addPrim(ot, &D_800F5194[D_800F1994][1]);
            setTile(&D_800F525C[D_800F1994][0]);
            setXY0(&D_800F525C[D_800F1994][0], 0, 0);
            setWH(&D_800F525C[D_800F1994][0], 0x18, 0x10);
            setRGB0(&D_800F525C[D_800F1994][0], 0, 0, 0);
            AddPrim(ot, &D_800F525C[D_800F1994][0]);
            SetDefDrawEnv(&D_800F551C[D_800F1994], 2, 0x196, 0x18, 0x10);
            D_800F551C[D_800F1994].isbg = 0;
            D_800F551C[D_800F1994].dfe = 1;
            D_800F551C[D_800F1994].tpage = GetTPage(2, 0, 0, 0);
            SetDrawEnv(&D_800F541C[D_800F1994], &D_800F551C[D_800F1994]);
            addPrim(ot, &D_800F541C[D_800F1994]);
        } else {
            tpy = (g_dbIndex == 0) ? 0x100 : 0;
            setSprt(&D_800F5194[D_800F1994][0]);
            SetShadeTex(&D_800F5194[D_800F1994][0], 1);
            D_800F5194[D_800F1994][0].x0 = 0;
            D_800F5194[D_800F1994][0].y0 = 0;
            D_800F5194[D_800F1994][0].u0 = x;
            tpx = x & 0x100;
            D_800F5194[D_800F1994][0].v0 = y - (g_dbIndex ? 0 : 0x10);
            D_800F5194[D_800F1994][0].w = 0x18;
            D_800F5194[D_800F1994][0].h = 0x10;
            addPrim(ot, &D_800F5194[D_800F1994][0]);
            setTile(&D_800F525C[D_800F1994][1]);
            setXY0(&D_800F525C[D_800F1994][1], 0, 0);
            setWH(&D_800F525C[D_800F1994][1], 0x18, 0x10);
            setRGB0(&D_800F525C[D_800F1994][1], 0, 0, 0);
            AddPrim(ot, &D_800F525C[D_800F1994][1]);
            SetDefDrawEnv(&D_800F551C[D_800F1994], 2, g_dbIndex ? 0x196 : 0xA6, 0x18, 0x10);
            D_800F551C[D_800F1994].isbg = 0;
            D_800F551C[D_800F1994].dfe = 1;
            D_800F551C[D_800F1994].tpage = GetTPage(2, 0, tpx & 0xFFFF, tpy & 0xFFFF);
            SetDrawEnv(&D_800F539C[D_800F1994], &D_800F551C[D_800F1994]);
            addPrim(ot, &D_800F539C[D_800F1994]);
        }
    } else if (x > 0xE8 && x < 0x100) {
        setSprt(&D_800F5194[D_800F1994][0]);
        SetShadeTex(&D_800F5194[D_800F1994][0], 1);
        D_800F5194[D_800F1994][0].x0 = 0x100 - x;
        D_800F5194[D_800F1994][0].y0 = 0;
        D_800F5194[D_800F1994][0].u0 = 0;
        D_800F5194[D_800F1994][0].v0 = y - 0x10;
        D_800F5194[D_800F1994][0].w = x - 0xE8;
        D_800F5194[D_800F1994][0].h = 0x10;
        addPrim(ot, &D_800F5194[D_800F1994][0]);
        SetDefDrawEnv(&D_800F551C[D_800F1994], 2, 0xA6, 0x18, 0x10);
        D_800F551C[D_800F1994].isbg = 0;
        D_800F551C[D_800F1994].dfe = 1;
        D_800F551C[D_800F1994].tpage = GetTPage(2, 0, 0x100, 0x100);
        SetDrawEnv(&D_800F539C[D_800F1994], &D_800F551C[D_800F1994]);
        addPrim(ot, &D_800F539C[D_800F1994]);
        setSprt(&D_800F5194[D_800F1994][1]);
        SetShadeTex(&D_800F5194[D_800F1994][1], 1);
        D_800F5194[D_800F1994][1].x0 = 0;
        D_800F5194[D_800F1994][1].y0 = 0;
        D_800F5194[D_800F1994][1].u0 = x;
        D_800F5194[D_800F1994][1].v0 = y - 0x10;
        D_800F5194[D_800F1994][1].w = 0x100 - x;
        D_800F5194[D_800F1994][1].h = 0x10;
        addPrim(ot, &D_800F5194[D_800F1994][1]);
        setTile(&D_800F525C[D_800F1994][2]);
        setXY0(&D_800F525C[D_800F1994][2], 0, 0);
        setWH(&D_800F525C[D_800F1994][2], 0x18, 0x10);
        setRGB0(&D_800F525C[D_800F1994][2], 0, 0, 0);
        AddPrim(ot, &D_800F525C[D_800F1994][2]);
        SetDefDrawEnv(&D_800F551C[D_800F1994], 2, 0xA6, 0x18, 0x10);
        D_800F551C[D_800F1994].isbg = 0;
        D_800F551C[D_800F1994].dfe = 1;
        D_800F551C[D_800F1994].tpage = GetTPage(2, 0, 0, 0x100);
        SetDrawEnv(&D_800F541C[D_800F1994], &D_800F551C[D_800F1994]);
        addPrim(ot, &D_800F541C[D_800F1994]);
    } else {
        setSprt(&D_800F5194[D_800F1994][0]);
        SetShadeTex(&D_800F5194[D_800F1994][0], 1);
        D_800F5194[D_800F1994][0].x0 = 0;
        D_800F5194[D_800F1994][0].y0 = 0;
        D_800F5194[D_800F1994][0].u0 = x;
        D_800F5194[D_800F1994][0].v0 = y - 0x10;
        D_800F5194[D_800F1994][0].w = 0x18;
        D_800F5194[D_800F1994][0].h = 0x10;
        addPrim(ot, &D_800F5194[D_800F1994][0]);
        setTile(&D_800F525C[D_800F1994][3]);
        setXY0(&D_800F525C[D_800F1994][3], 0, 0);
        setWH(&D_800F525C[D_800F1994][3], 0x18, 0x10);
        setRGB0(&D_800F525C[D_800F1994][3], 0, 0, 0);
        AddPrim(g_CurrentOT, &D_800F525C[D_800F1994][3]);
        setTile(&D_800F525C[D_800F1994][4]);
        setXY0(&D_800F525C[D_800F1994][4], 0, 0);
        setWH(&D_800F525C[D_800F1994][4], 0x18, 0x10);
        setRGB0(&D_800F525C[D_800F1994][4], 0, 0, 0);
        AddPrim(ot, &D_800F525C[D_800F1994][4]);
        tpx = x & 0x100;
        tpy = 0x100;
        SetDefDrawEnv(&D_800F551C[D_800F1994], 2, 0xA6, 0x18, 0x10);
        D_800F551C[D_800F1994].isbg = 0;
        D_800F551C[D_800F1994].dfe = 1;
        D_800F551C[D_800F1994].tpage = GetTPage(2, 0, tpx & 0xFFFF, tpy & 0xFFFF);
        SetDrawEnv(&D_800F539C[D_800F1994], &D_800F551C[D_800F1994]);
        addPrim(ot, &D_800F539C[D_800F1994]);
    }
}

void func_800DB818(OT_TYPE* ot, u32 x, s32 y) {
    setSprt(&D_800F5234[D_800F1994]);
    SetShadeTex(&D_800F5234[D_800F1994], 1);
    D_800F5234[D_800F1994].x0 = 0;
    D_800F5234[D_800F1994].y0 = 0;
    D_800F5234[D_800F1994].u0 = 2;
    D_800F5234[D_800F1994].v0 = g_dbIndex ? 0x96 : 0xA6;
    D_800F5234[D_800F1994].w = 0x18;
    D_800F5234[D_800F1994].h = 0x10;
    addPrim(ot, &D_800F5234[D_800F1994]);
    setTile(&D_800F525C[D_800F1994][5]);
    setXY0(&D_800F525C[D_800F1994][5], 0, 0);
    setWH(&D_800F525C[D_800F1994][5], 0x18, 0x10);
    setRGB0(&D_800F525C[D_800F1994][5], 0, 0, 0);
    AddPrim(ot, &D_800F525C[D_800F1994][5]);
    SetDefDrawEnv(&D_800F551C[D_800F1994], (s16)x, (s16)y + ((g_dbIndex == 0) ? 0xF0 : 0), 0x18, 0x10);
    D_800F551C[D_800F1994].isbg = 0;
    D_800F551C[D_800F1994].dfe = 1;
    D_800F551C[D_800F1994].tpage = GetTPage(2, 0, 0, g_dbIndex ? 0x100 : 0);
    SetDrawEnv(&D_800F549C[D_800F1994], &D_800F551C[D_800F1994]);
    addPrim(ot, &D_800F549C[D_800F1994]);
}

void func_800D9FA4(OT_TYPE* ot, s16 x, s16 y);
void func_800DA380(OT_TYPE* ot, s16 x, s16 y);

void func_800DBC18(OT_TYPE* ot, s16 id) {
    RECT unused;
    RECT rect = {0, 0, 0, 0};
    s16 x;
    s16 y;

    if (g_BattleModels[id].defaultRotX == 0) {
        x = g_modelScreenPos[id].prevX - 0x18;
        D_800FAFE4 = 1;
    } else {
        x = g_modelScreenPos[id].prevX;
        D_800FAFE4 = 0;
    }
    x &= ~1;
    y = g_modelScreenPos[id].prevY;
    y &= ~1;
    if (D_800FAFDC != 0 || D_800F310E != 0) {
        x = 0x20;
        y = 0x86;
        if (D_800F1998 & 8) {
            D_800FAFE4 = 2;
        } else {
            D_800FAFE4 = 1;
        }
    }
    if (D_800F311C == 0) {
        if ((x >= 0 && x < 0x128) && (y > 0xF && y < 0xA6)) {
            func_800D9FA4(ot, x, y);
        }
        if ((x >= 0 && x < 0x128) && (y > 0xF && y < 0xA6)) {
            func_800DA380(ot, x, y);
        }
        D_800FAFEC = x;
        D_800FAFF0 = y;
        D_800F311C = 1;
    } else {
        if ((x >= 0 && x < 0x128) && (y > 0xF && y < 0xA6)) {
            func_800D9FA4(ot, x, y);
        }
        if ((x >= 0 && x < 0x128) && (y > 0xF && y < 0xA6)) {
            func_800DA380(ot, x, y);
        }
        if ((D_800FAFEC >= 0 && D_800FAFEC < 0x128) && (D_800FAFF0 > 0xF && D_800FAFF0 < 0xA6)) {
            func_800DB818(ot, D_800FAFEC, D_800FAFF0);
        }
        D_800FAFEC = x;
        D_800FAFF0 = y;
    }
}

static void BattleAddOtPrim(OT_TYPE* arg0, s16 arg1) { func_800DBC18(arg0, arg1); }

// ot: this frame's ordering table, selected by func_800D8D78 via the
// D_800F1994 double-buffer index -- forwarded through to BattleAddOtPrim and
// func_800DB818's libgpu OT insert, not otherwise used here
static void BattleAddOtPrimClipped(OT_TYPE* ot) {
    if (D_800F3896 == 0) {
        BattleAddOtPrim(ot, D_800F38A9);
        return;
    }

    if ((D_800F3120 != 0) && (D_800FAFEC >= 0 && D_800FAFEC < 0x128) && (D_800FAFF0 > 0xF && D_800FAFF0 < 0xA6)) {
        func_800DB818(ot, D_800FAFEC, D_800FAFF0);
    }
}

static void BattleSetMenuPolyTable(void) { SysMenuSetPoly(D_80077F64); }

static void BattleClearMenuFlag(void) { D_800F3122 = 0; }

void BattleFormatAmountString(s32 value) {
    s32 i;
    s32 digit;
    u8 pos;
    u8 leading;

    pos = 0;
    leading = 1;
    for (i = 0; i < 5; i++) {
        digit = value / D_800F3124[i];
        if (digit == 0) {
            if (!leading) {
                D_800F55D8[pos++] = 0x10;
            }
        } else {
            leading = 0;
            D_800F55D8[pos++] = digit + 0x10;
        }
        value %= D_800F3124[i];
    }
    D_800F55D8[pos++] = 0x10;
    for (i = 0; i < 5; i++) {
        D_800F55D8[pos++] = g_Labels.labels[15][i];
    }
}

// The read cursor of a window's icon list: a type byte, a CLUT row, u, v,
// then halfwords x and y (and w, h for a free-size sprite).
typedef union {
    u8* b;
    u16* h;
} BattleIconCursor;
extern BattleIconCursor D_80167A80;
extern const char* D_800F55D4;
extern RECT D_800FA674[3];

// Draws a help window: its string centred in window id (the font glyphs one
// by one), its icon list, an optional red box (code 0xF8 in the string), and
// the gradient background.
// Each glyph case adds its own width to textX; the compiler merges the
// copies, and the 0xFF test stays in the first loop because of them.
void func_800DC0CC(u_long* ot, s16 id, u8 kind, u16 index, s32 arg4) {
    u8 unused[0x100];
    s32 x;
    s32 y;
    u8 hasBox;
    u8* str;
    u8* p;
    s16 textX;
    s32 textY;
    s16 i;
    s16 color;
    u8 glyph;
    s16 u;
    s16 v;
    u16 clut;
    s16 adv;
    u16 w;
    s16 count;
    s16* icons;
    s16 boxW;
    s16 boxH;
    void* prim;
    SPRT* sprite;

    hasBox = 0;
    x = D_800F1E54[id].x;
    y = D_800F1E54[id].y;
    color = 7;
    switch (id) {
    case 0x16:
        id = 0x19;
        x = D_800F1E54[id].x;
        y = D_800F1E54[id].y;
        switch (kind) {
        case 0:
        case 2:
            str = (u8*)SysKernGetString(0, index, 8);
            break;
        case 3:
            str = (u8*)SysKernGetString(6, index, 8);
            break;
        case 4:
            str = (u8*)SysKernGetString(4, index, 8);
            break;
        case 0x14:
            str = (u8*)SysKernGetString(3, index, 8);
            break;
        case 0xD:
            str = (u8*)SysKernGetString(2, index, 8);
            break;
        case 0x20:
            str = (u8*)SysKernGetString(9, index, 8);
            break;
        case 7:
            BattleFormatAmountString(index);
            str = D_800F55D8;
            break;
        case 8:
            str = (u8*)SysKernGetString(4, index, 8);
            break;
        default:
            str = (u8*)SysKernGetString(0, 0, 8);
            break;
        }
        break;
    case 0x17:
    case 0x19:
        str = (u8*)D_800F55D4;
        break;
    }
    p = str;
    textX = 0;
    for (i = 0; i < 0x100; i++, str++) {
        if (*str == 0xFF) {
            break;
        }
        if (*str == 0xFA) {
            str++;
            w = D_800707C0[*str + 0xE7];
            textX = textX + (w >> 5) + (w & 0x1F);
        } else if (*str == 0xFB) {
            str++;
            w = D_800707C0[*str + 0x1B9];
            textX = textX + (w >> 5) + (w & 0x1F);
        } else if (*str == 0xFC) {
            str++;
            w = D_800707C0[*str + 0x2A0];
            textX = textX + (w >> 5) + (w & 0x1F);
        } else if (*str == 0xF8) {
            hasBox = 1;
            str++;
            continue;
        } else {
            w = D_800707C0[*str];
            textX = textX + (w >> 5) + (w & 0x1F);
        }
    }
    str = p;
    textX = D_800F1E54[id].w / 2 - textX / 2;
    textY = 6;
    for (i = 0; i < 0x100; i++) {
        if (*str == 0xFF) {
            break;
        }
        switch (*str) {
        case 0xFA:
            str++;
            glyph = *str;
            u = (u8)(glyph % 21) * 12;
            v = (u8)(glyph / 21) * 12 + 0x84;
            clut = GetClut(0x100, color + 0x1F0);
            w = D_800707C0[*str + 0xE7];
            textX += w >> 5;
            w &= 0x1F;
            adv = (u8)w;
            break;
        case 0xFB:
            str++;
            glyph = *str;
            u = (u8)(glyph % 21) * 12;
            v = (u8)(glyph / 21) * 12;
            clut = GetClut(0x110, color + 0x1F0);
            w = D_800707C0[*str + 0x1B9];
            textX += w >> 5;
            w &= 0x1F;
            adv = (u8)w;
            break;
        case 0xFC:
            str++;
            glyph = *str;
            u = (u8)(glyph % 21) * 12;
            v = (u8)(glyph / 21) * 12 + 0x84;
            clut = GetClut(0x110, color + 0x1F0);
            w = D_800707C0[*str + 0x2A0];
            textX += w >> 5;
            w &= 0x1F;
            adv = (u8)w;
            break;
        case 0xF8:
            str += 2;
            continue;
        default:
            glyph = *str;
            u = (u8)(glyph % 21) * 12;
            v = (u8)(glyph / 21) * 12;
            clut = GetClut(0x100, color + 0x1F0);
            w = D_800707C0[*str];
            textX += w >> 5;
            w &= 0x1F;
            adv = (u8)w;
            break;
        }
        str++;
        SetSprt(D_80163C74);
        SetShadeTex(D_80163C74, 1);
        setXY0((SPRT*)D_80163C74, textX + x, textY + y);
        setUV0((SPRT*)D_80163C74, u, v);
        sprite = D_80163C74;
        setWH(sprite, 12, 12);
        sprite->clut = clut;
        D_80163C74 = sprite + 1;
        AddPrim(ot, sprite);
        textX += adv;
    }
    D_800FA674[2].x = 0;
    D_800FA674[2].y = 0;
    D_800FA674[2].w = 0x100;
    D_800FA674[2].h = 0x100;
    SetDrawMode(D_80163C74, 0, 1, 0x3E, &D_800FA674[2]);
    prim = D_80163C74;
    D_80163C74 = (DR_MODE*)prim + 1;
    AddPrim(ot, prim);
    icons = D_800F1E54[id].icons;
    D_80167A80.b = (u8*)(icons + 1);
    count = *icons;
    for (i = 0; i < count; i++) {
        switch (*D_80167A80.b++) {
        case 0:
            SetSprt8(D_80163C74);
            SetShadeTex(D_80163C74, 1);
            ((SPRT_8*)D_80163C74)->clut = GetClut(0x100, *D_80167A80.b++ + 0x1E0);
            ((SPRT_8*)D_80163C74)->u0 = *D_80167A80.b++;
            ((SPRT_8*)D_80163C74)->v0 = *D_80167A80.b++;
            prim = D_80163C74;
            ((SPRT_8*)D_80163C74)->x0 = *D_80167A80.h++ + x;
            ((SPRT_8*)D_80163C74)->y0 = *D_80167A80.h++ + y;
            D_80163C74 = (SPRT_8*)prim + 1;
            AddPrim(ot, prim);
            break;
        case 1:
            SetSprt16(D_80163C74);
            SetShadeTex(D_80163C74, 1);
            ((SPRT_16*)D_80163C74)->clut = GetClut(0x100, *D_80167A80.b++ + 0x1E0);
            ((SPRT_16*)D_80163C74)->u0 = *D_80167A80.b++;
            ((SPRT_16*)D_80163C74)->v0 = *D_80167A80.b++;
            prim = D_80163C74;
            ((SPRT_16*)D_80163C74)->x0 = *D_80167A80.h++ + x;
            ((SPRT_16*)D_80163C74)->y0 = *D_80167A80.h++ + y;
            D_80163C74 = (SPRT_16*)prim + 1;
            AddPrim(ot, prim);
            break;
        case 2:
            SetSprt(D_80163C74);
            SetShadeTex(D_80163C74, 1);
            ((SPRT*)D_80163C74)->clut = GetClut(0x100, *D_80167A80.b++ + 0x1E0);
            ((SPRT*)D_80163C74)->u0 = *D_80167A80.b++;
            ((SPRT*)D_80163C74)->v0 = *D_80167A80.b++;
            ((SPRT*)D_80163C74)->x0 = *D_80167A80.h++ + x;
            ((SPRT*)D_80163C74)->y0 = *D_80167A80.h++ + y;
            ((SPRT*)D_80163C74)->w = *D_80167A80.h++;
            ((SPRT*)D_80163C74)->h = *D_80167A80.h++;
            prim = D_80163C74;
            D_80163C74 = (SPRT*)prim + 1;
            AddPrim(ot, prim);
            break;
        }
        D_800FA674[1].x = 0;
        D_800FA674[1].y = 0;
        D_800FA674[1].w = 0x100;
        D_800FA674[1].h = 0x100;
        SetDrawMode(D_80163C74, 0, 1, 0x3F, &D_800FA674[1]);
        prim = D_80163C74;
        D_80163C74 = (DR_MODE*)prim + 1;
        AddPrim(ot, prim);
    }
    boxW = D_800F1E54[id].w - 5;
    boxH = D_800F1E54[id].h - 6;
    if (hasBox) {
        SetTile(D_80163C74);
        SetSemiTrans(D_80163C74, 1);
        ((TILE*)D_80163C74)->x0 = x + 3;
        ((TILE*)D_80163C74)->y0 = y + 3;
        ((TILE*)D_80163C74)->w = D_800F1E54[id].w - 6;
        ((TILE*)D_80163C74)->h = D_800F1E54[id].h - 6;
        ((TILE*)D_80163C74)->r0 = 0x70;
        ((TILE*)D_80163C74)->g0 = 0;
        ((TILE*)D_80163C74)->b0 = 0;
        prim = D_80163C74;
        D_80163C74 = (TILE*)prim + 1;
        AddPrim(ot, prim);
        D_800FA674[1].x = 0;
        D_800FA674[1].y = 0;
        D_800FA674[1].w = 0x100;
        D_800FA674[1].h = 0x100;
        SetDrawMode(D_80163C74, 0, 1, 0x3F, &D_800FA674[1]);
        prim = D_80163C74;
        D_80163C74 = (DR_MODE*)prim + 1;
        AddPrim(ot, prim);
    }
    D_800FA674[1].x = 0;
    D_800FA674[1].y = 0;
    D_800FA674[1].w = 0x100;
    D_800FA674[1].h = 0x100;
    SetDrawMode(D_80163C74, 0, 1, 0x3F, &D_800FA674[1]);
    prim = D_80163C74;
    D_80163C74 = (DR_MODE*)prim + 1;
    AddPrim(ot, prim);
    SetPolyG4(D_80163C74);
    SetSemiTrans(D_80163C74, 1);
    setXY4((POLY_G4*)D_80163C74, x + 3, y + 3, boxW + x + 3, y + 3, x + 3, boxH + y + 3, boxW + x + 3, boxH + y + 3);
    ((POLY_G4*)D_80163C74)->r0 = g_MenuColors[0];
    ((POLY_G4*)D_80163C74)->g0 = g_MenuColors[1];
    ((POLY_G4*)D_80163C74)->b0 = g_MenuColors[2];
    ((POLY_G4*)D_80163C74)->r1 = g_MenuColors[3];
    ((POLY_G4*)D_80163C74)->g1 = g_MenuColors[4];
    ((POLY_G4*)D_80163C74)->b1 = g_MenuColors[5];
    ((POLY_G4*)D_80163C74)->r2 = g_MenuColors[6];
    ((POLY_G4*)D_80163C74)->g2 = g_MenuColors[7];
    ((POLY_G4*)D_80163C74)->b2 = g_MenuColors[8];
    ((POLY_G4*)D_80163C74)->r3 = g_MenuColors[9];
    ((POLY_G4*)D_80163C74)->g3 = g_MenuColors[10];
    ((POLY_G4*)D_80163C74)->b3 = g_MenuColors[11];
    prim = D_80163C74;
    D_80163C74 = (POLY_G4*)prim + 1;
    AddPrim(ot, prim);
    D_800FA674[0].x = 0x60;
    D_800FA674[0].y = 0xE0;
    D_800FA674[0].w = 0x20;
    D_800FA674[0].h = 0x20;
    SetDrawMode(D_80163C74, 0, 1, 0x1F, &D_800FA674[0]);
    prim = D_80163C74;
    D_80163C74 = (DR_MODE*)prim + 1;
    AddPrim(ot, prim);
}

static void BattleUnusedHook4(s32 charId) {}

void BattleSetPendingMarkerPos(s16 arg0, s16 arg1) {
    D_800F3138 = 1;
    D_800F313C = arg0;
    D_800F3140 = arg1;
}

void BattleBannerSetEncounterString(s16 stringId) {
    if (stringId == -1) {
        g_EncounterBannerActive = 0;
        return;
    }
    g_EncounterBannerActive = 1;
    g_EncounterBannerStringId = stringId;
}

extern char D_800F3144[];
void func_800C2864(u8 actor);
void func_800DC0CC(u_long* ot, s16 id, u8 kind, u16 index, s32 arg4);

void func_800DCFD4(u_long* ot) {
    u8 unused[0x108];
    s32 i;
    ActiveCharacterData* chara;
    MagicRecord* magics;
    BattleLimitData* limits;

    if (Savemap.memory_bank_1[0x7A] & 0x40) {
        for (i = 4; i < 12; i++) {
            if ((g_BattleData.unk152 >> i) & 1) {
                func_800C2864(i);
            }
        }
    }
    if (g_EncounterBannerActive) {
        D_800F55D4 = SysKernGetString(8, g_EncounterBannerStringId, 8);
        func_800DC0CC(ot, 0x19, 0, 0, 0);
    } else if (D_800F3138) {
        func_800DC0CC(ot, 0x16, D_800F313C, D_800F3140, 0);
        D_800F3138 = 0;
    }
    if (Savemap.config & 0x4000) {
        D_800F55D4 = D_800F3144;
        switch (D_800F3896) {
        case 1:
            if (D_800F514C[1] == 2) {
                chara = g_ActiveCharacters;
                D_800F55D4 = SysKernGetString(
                    5,
                    chara[D_800F38A0]
                        .commandMenu[D_800F90B4[D_800F38A0].table00.column * 4 + D_800F90B4[D_800F38A0].table00.row]
                        .id,
                    0);
            }
            break;
        case 2:
            if (D_800F514C[2] == 2) {
                D_800F55D4 = SysKernGetString(5, 0x12, 0);
            }
            break;
        case 3:
            if (D_800F514C[3] == 2) {
                D_800F55D4 = SysKernGetString(5, 0x13, 0);
            }
            break;
        case 5:
            if (D_800F514C[5] == 2) {
                if (D_801671B8[D_800F90B4[D_800F38A0].widget.cursorRow + D_800F90B4[D_800F38A0].widget.scroll].id !=
                    0xFFFF) {
                    D_800F55D4 = SysKernGetString(
                        4,
                        D_801671B8[D_800F90B4[D_800F38A0].widget.cursorRow + D_800F90B4[D_800F38A0].widget.scroll].id,
                        0);
                }
            }
            break;
        case 6:
            if (D_800F514C[6] == 2) {
                magics = g_ActiveCharacters[D_800F38A0].enabledMagic;
                if (magics[D_800F90B4[D_800F38A0].table24.rowOffset * 3 +
                           (D_800F90B4[D_800F38A0].table24.row * 3 + D_800F90B4[D_800F38A0].table24.column)]
                        .id != 0xFF) {
                    D_800F55D4 = SysKernGetString(
                        0,
                        magics[D_800F90B4[D_800F38A0].table24.rowOffset * 3 +
                               (D_800F90B4[D_800F38A0].table24.row * 3 + D_800F90B4[D_800F38A0].table24.column)]
                            .id,
                        0);
                }
            }
            break;
        case 7:
            if (D_800F514C[7] == 2) {
                magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[56];
                if (magics[D_800F90B4[D_800F38A0].table36.column + D_800F90B4[D_800F38A0].table36.row +
                           D_800F90B4[D_800F38A0].table36.rowOffset]
                        .id != 0xFF) {
                    D_800F55D4 = SysKernGetString(
                        1,
                        magics[D_800F90B4[D_800F38A0].table36.column + D_800F90B4[D_800F38A0].table36.row +
                               D_800F90B4[D_800F38A0].table36.rowOffset]
                            .id,
                        0);
                }
            }
            break;
        case 4:
            if (D_800F514C[4] == 2) {
                magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[72];
                if (magics[D_800F90B4[D_800F38A0].table48.rowOffset * 2 +
                           (D_800F90B4[D_800F38A0].table48.row * 2 + D_800F90B4[D_800F38A0].table48.column)]
                        .id != 0xFF) {
                    D_800F55D4 = SysKernGetString(
                        2,
                        magics[D_800F90B4[D_800F38A0].table48.rowOffset * 2 +
                               (D_800F90B4[D_800F38A0].table48.row * 2 + D_800F90B4[D_800F38A0].table48.column)]
                            .id,
                        0);
                }
            }
            break;
        case 0x18:
            if (D_800F514C[0x18] == 2) {
                limits = &g_ActiveCharacters[D_800F38A1].limits;
                D_800F55D4 = SysKernGetString(3, limits->limitId[D_800F90B4[D_800F38A1].table5A.row], 0);
            }
            break;
        case 0x14:
            if (D_800F514C[0x14] == 2) {
                chara = g_ActiveCharacters;
                D_800F55D4 = SysKernGetString(
                    5,
                    chara[D_800F38A0]
                        .commandMenu[D_800F90B4[D_800F38A0].table00.column * 4 + D_800F90B4[D_800F38A0].table00.row]
                        .id,
                    0);
            }
            break;
        case 0:
            if (D_800F310E == 0 && D_800FAFDC == 0) {
                if (D_800F38A6 & 4) {
                    if (D_800F38A9 >= 3) {
                        D_800F55D4 = SysKernGetString(8, 6, 8);
                    } else {
                        D_800F55D4 = SysKernGetString(8, 5, 8);
                    }
                } else if (D_800F38A9 >= 3) {
                    D_800F55D4 = SysKernGetString(7, D_800F38A9 - 4, 8);
                } else {
                    D_800F55D4 = (const char*)Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_800F38A9]]].name;
                }
            }
            break;
        }
        func_800DC0CC(ot, 0x17, 0, 0, 0);
    }
}

void BattleMenuDrawItemDescription(void);
static void BattleDrawSetupTypeInfo(OT_TYPE* ot, s16 arg1) {
    s32 setupType;
    s32 temp_v1;

    SysMenuSetOtag(ot);
    switch (arg1) {
    case 0:
        func_800E2098();
        break;
    case 1:
        func_800E2C6C(&D_800F90B4[D_800F38A0]);
        break;
    case 5:
        func_800E3088();
        break;
    case 6:
        func_800E3B64();
        break;
    case 4:
        func_800E3FB4();
        break;
    case 7:
        func_800E3E10();
        break;
    case 2:
        setupType = SETUP_SIDE_ATTACK_3;
        temp_v1 = g_BattleData.activeEncounter.setup.type;
        if (temp_v1 < NUM_SETUP) {
            setupType = -(temp_v1 <= SETUP_BACK_ATTACK) & 7;
        }
        SysMenuDrawString(8, 7, SysKernGetString(5, 0x12, 8), setupType);
        break;
    case 3:
        SysMenuDrawString(9, 7, SysKernGetString(5, 0x13, 8), 7);
        break;
    case 24:
        func_800E33A0();
        break;
    case 20:
        func_800E4180();
        break;
    case 21:
        func_800E4394();
        break;
    case 19:
        BattleMenuDrawSlotNameList();
        break;
    case 26:
        func_800E4C08();
        break;
    case 27:
        func_800E5530();
        break;
    case 28:
        func_800E5978();
        break;
    case 9:
        BattleMenuDrawItemDescription();
        break;
    }
}

void func_800DD85C(OT_TYPE* ot, s16 id) {
    SetDefDrawEnv(&D_800F57D8, D_800F1E54[id].x, D_800F1E54[id].y + ((g_dbIndex == 0) ? 0xF0 : 0) + 0xA6,
                  D_800F1E54[id].w, D_800F1E54[id].h);
    D_800F57D8.isbg = 0;
    D_800F57D8.dfe = 1;
    D_800F57D8.clip.x = D_800F1E54[id].halfW + D_800F1E54[id].x;
    D_800F57D8.clip.y = D_800F1E54[id].halfH + ((g_dbIndex == 0) ? 0xF0 : 0) + D_800F1E54[id].y + 0xA6;
    D_800F57D8.clip.w = D_800F1E54[id].unkC;
    if (id != 0 || (g_Pad0Keys & PAD_SQUARE)) {
        D_800F57D8.clip.h = D_800F1E54[id].unkE;
    } else if (D_800F514C[5] == 2 || D_800F514C[6] == 2 || D_800F514C[7] == 2 || D_800F514C[4] == 2) {
        D_800F57D8.clip.h = 10;
    } else {
        D_800F57D8.clip.h = D_800F1E54[id].unkE;
    }
    D_800F57D8.tpage = 0x5F;
    SetDrawEnv(g_PolyPtr.dr_env, &D_800F57D8);
    AddPrim(ot, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}

void BattleMenuDrawFrameWindows(OT_TYPE* ot, s16 id) {
    MenuRect window;
    RECT tw;
    s16 i;
    s16 x;
    s16 y;
    s16 w;
    s16 h;

    SysMenuSetOtag(ot);
    tw.x = 0;
    tw.y = 0;
    tw.w = 0xFF;
    tw.h = 0xFF;
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, 0x3C0, 0x100), &tw);
    for (i = 0; i < D_800F1E54[id].rectCount; i++) {
        x = D_800F1E54[id].rects[i][0];
        y = D_800F1E54[id].rects[i][1];
        w = D_800F1E54[id].rects[i][2] - x;
        h = D_800F1E54[id].rects[i][3] - y;
        SysMenuSetWindowRect(&window, x, y, w, h);
        SysMenuDrawWindow(&window);
    }
}

static void BattleAppendSetupInfoRow(OT_TYPE* ot, s16 arg1) {
    func_800DD85C(&ot[D_800F5628 * 5], arg1);
    BattleMenuDrawFrameWindows(&ot[D_800F5628 * 5 + 2], arg1);
    BattleDrawSetupTypeInfo(&ot[D_800F5628 * 5 + 4], arg1);
    D_800F5628++;
}

void BattleDrawPauseOverlay(OT_TYPE* ot) {
    MenuRect window;
    s32 width;
    s32 half;

    SysMenuSetOtag(ot);
    SetDefDrawEnv(&D_800F57D8, 0, (g_dbIndex == 0) ? 0x196 : 0xA6, 0x140, 0x4A);
    D_800F57D8.isbg = 0;
    D_800F57D8.dfe = 1;
    SetDrawEnv(g_PolyPtr.dr_env, &D_800F57D8);
    AddPrim(ot, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
    width = SysGetSingleStringWidth(D_800F3148);
    half = width / 2;
    SysMenuDrawString(0xA2 - half, 0x59, D_800F3148, (D_800F1998 & 0x20) ? 7 : 0);
    SysMenuSetWindowRect(&window, 0x9C - half, 0x53, width + 10, 0x18);
    SysMenuDrawWindow(&window);
    SetDefDrawEnv(&D_800F57D8, 0, (g_dbIndex == 0) ? 0xF0 : 0, 0x140, 0xA6);
    D_800F57D8.isbg = 0;
    D_800F57D8.dfe = 1;
    SetDrawEnv(g_PolyPtr.dr_env, &D_800F57D8);
    AddPrim(ot, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}

void BattleMenuDrawActiveWidgets(OT_TYPE* ot) {
    s16 i;

    if (g_SavemapBusy) {
        BattleDrawPauseOverlay(ot);
    }
    if ((D_800F514D != 0) && (Savemap.partyID[D_800F38A0] == 0xFF)) {
        for (i = 1; i < 32; i++) {
            if (D_800F514C[i] != 0) {
                BattleSetStatusFlashState(i);
            }
        }
    }
    D_800F5628 = 0;
    for (i = 0; i < 32; i++) {
        if (i == 0 || (D_800F514C[i] != 0 && !(g_Pad0Keys & PAD_SQUARE))) {
            if (D_800F514C[i] != 0) {
                BattleAppendSetupInfoRow(ot, i);
            }
        }
    }
    func_800D93E4(ot);
}

// BUG: no return value
s32 func_800DDFEC(void) {
    s32 actor;

    actor = D_800F38A0;
    func_800BB9B8(1);
    D_800F99E4 = 1;
    D_800F3896 = -1;
    if (D_800F514C[0x13] == 2) {
        actor = D_80158CFC + 4;
        BattleSetStatusFlashState(0x13);
    }
    if (D_800F514C[6] == 2) {
        BattleSetStatusFlashState(6);
    }
    if (D_800F514C[5] == 2) {
        BattleSetStatusFlashState(5);
    }
    if (D_800F514C[7] == 2) {
        BattleSetStatusFlashState(7);
    }
    if (D_800F514C[4] == 2) {
        BattleSetStatusFlashState(4);
        if (D_800F514C[4] == 2) {
            BattleSetStatusFlashState(4);
        }
    }
    if (D_800F514D == 2) {
        BattleSetStatusFlashState(1);
    }
    if (D_800F514C[0x14] == 2) {
        BattleSetStatusFlashState(0x14);
    }
    switch (D_800F38A6) {
    case 0:
    case 1:
    case 2:
        func_800A4350(actor, D_800F389C, D_800F389E, 1 << D_800F38A7);
        break;
    case 4:
        func_800A4350(actor, D_800F389C, D_800F389E, D_801516F8);
        break;
    case 5:
        switch (g_BattleData.activeEncounter.setup.type) {
        case SETUP_SIDE_ATTACK:
        case SETUP_PINCER_2:
        case SETUP_SIDE_ATTACK_2:
        case SETUP_SIDE_ATTACK_3:
            func_800A4350(actor, D_800F389C, D_800F389E, D_801516F8 & (g_BattleData.unitZoneMask[D_80151698] & 0xF));
            break;
        default:
            func_800A4350(actor, D_800F389C, D_800F389E, D_801516F8 & 0xF);
            break;
        }
        break;
    case 6:
        if (g_BattleData.activeEncounter.setup.type == SETUP_PINCER) {
            func_800A4350(actor, D_800F389C, D_800F389E, g_BattleData.unitZoneMask[D_80151698] & (D_801516F8 & 0xFFF0));
        } else {
            func_800A4350(actor, D_800F389C, D_800F389E, D_801516F8 & 0xFFF0);
        }
        break;
    }
}

void BattleMenuCommitWItemPair(void) {
    u8 newActor = D_800F5630;
    u16 newItem = D_800F314E;
    u16 newSlot = D_800F562C;
    u16 newTargets = D_800F5634;
    u8 newTargetIdx = D_800F5638;
    u8 newTargetType = D_800F563C;
    u16 item = D_800F389E;
    u16 slot = D_800FAFD4;
    u8 actor = D_800F38A6;
    u16 targets = D_801516F8;
    u8 targetIdx = D_800F38A7;
    u8 targetType = D_80151698;

    D_800F38A6 = newActor;
    D_801516F8 = newTargets;
    D_800F38A7 = newTargetIdx;
    D_800F389E = newItem;
    D_800FAFD4 = newSlot;
    D_80151698 = newTargetType;
    func_800DDFEC();
    D_800F38A6 = actor;
    D_801516F8 = targets;
    D_800F38A7 = targetIdx;
    D_800F389E = item;
    D_800FAFD4 = slot;
    D_80151698 = targetType;
    func_800DDFEC();
}

void func_800DE3CC(void) {
    D_800F38A4 = 0;
    D_800F90B4[0].table22E.column = 0;
    D_800F90B4[0].table22E.row = 0;
    D_800F90B4[0].table22E.colOffset = 0;
    D_800F90B4[0].table22E.rowOffset = 0;
    D_800F90B4[0].table22E.numColumns = 1;
    D_800F90B4[0].table22E.numTotalColumns = 1;
    D_800F90B4[0].table22E.numRowsPerPage = 3;
    D_800F90B4[0].table22E.numTotalRows = 3;
    D_800F90B4[0].table22E.wrapModeX = 0;
    D_800F90B4[0].table22E.wrapModeY = 1;
    D_800F90B4[0].table22E.scrollAnimX = 0;
    D_800F90B4[0].table22E.scrollAnimY = 0;
    D_800F90B4[0].table22E.scrolling = 0;
    D_800F389D = 0;
    D_800F38A5 = 1;
    D_800F977C = 0;
}

void BattleMenuInputState13(void) {
    Unk80166F78* entries;
    s32 index;

    if (D_800F977C == 0) {
        func_800BB9B8(2);
        D_800F977C = 1;
    }
    entries = D_80166F78[D_80158CFC];
    if (D_800F3896 == 0x13 && D_800F99E4 == 0) {
        SysMenuHandleButtons(&D_800F90B4[0].table22E);
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            D_800F99E4 = 1;
            index = D_800F90B4[0].table22E.row + D_800F90B4[0].table22E.rowOffset;
            if (!(entries[index].unk3 & 2)) {
                func_800BB9B8(1);
                D_800F389C = 0x20;
                D_800F389E = entries[index].attackIndex;
                D_801516F8 = g_BattleData.unk152;
                if (entries[index].unk1 == 0) {
                    D_800F3894 = 0x13;
                    D_800F3896 = 0;
                    D_800F38A2 = entries[index].targetFlags;
                    func_800E6B94();
                }
            } else {
                func_800BB9B8(3);
            }
        }
    }
}

void BattleSetupScreenNoop1(void) {}

void BattleSetupScreenNoop2(void) {}

void BattleSetupScreenNoop3(void) {}

void BattleSetupScreenNoop4(void) {}

void BattleSetupScreenNoop5(void) {}

void BattleSetupScreenNoop6(void) {}

void BattleSetupScreenNoop7(void) {}

void BattleSetupScreenNoop8(void) {}

void func_800DE618(void) {
    s16 i;
    s16 mask;
    s32 id;

    if (g_BattleData.limitReadyMask != D_800F3150) {
        mask = g_BattleData.limitReadyMask ^ D_800F3150;
        mask &= g_BattleData.limitReadyMask;
        if (mask != 0) {
            func_800BB9B8(2);
        }
        for (i = 0; i < 3; i++) {
            if ((mask >> i) & 1) {
                BattleUnusedHook4(Savemap.partyID[i]);
            }
        }
    }
    D_800F3150 = g_BattleData.limitReadyMask;
    if (g_Pad0KeysRepeat & PAD_R2) {
        Savemap.memory_bank_1[0x7A] ^= 0x40;
    }
    if (g_Pad0KeysRepeat & PAD_SELECT) {
        Savemap.config ^= 0x4000;
    }
    BattleMenuUpdateHpMpBars();
    if (D_800F5168 == 0) {
        id = func_800A4E00();
        if ((id & 0xFF) != 0xFF && D_800F514D == 0 && D_800F514C[0x13] == 0) {
            if ((id & 0xFF) >= 4) {
                D_80158CFC = id - 4;
                D_800F3896 = 0x13;
                BattleMenuWidgetOpen(-1, -1, 0x13);
            } else {
                D_800F38A0 = id;
                D_800F3896 = 1;
                BattleMenuWidgetOpen(-1, -1, 1);
            }
        }
        if (D_800F514D != 0) {
            if ((id & 0xFF) == 0xFF || (id & 0xFF) != D_800F38A0) {
                for (i = 1; i < 0x20; i++) {
                    if (D_800F514C[i] != 0) {
                        BattleSetStatusFlashState(i);
                        if (i == 0x1A || i == 0x1B) {
                            func_800BB9FC(0x1E3);
                        }
                    }
                }
                D_800F3896 = -1;
            }
        }
        if (D_800F514C[0x13] != 0) {
            if ((id & 0xFF) == 0xFF || (id & 0xFF) != D_80158CFC + 4) {
                for (i = 1; i < 0x20; i++) {
                    if (D_800F514C[i] != 0) {
                        BattleSetStatusFlashState(i);
                    }
                }
                D_800F3896 = -1;
            }
        }
    }
}

void BattleSetupScreenNoop9(void) {}

void BattleClampBattleTimer(void) {
    D_80151840 = Savemap.gil;
    if (D_80151840 > 600000) {
        D_80151840 = 600000;
    }
}

void func_800DE94C(void) {
    if (D_800F3896 == 0x14 && D_800F99E4 == 0) {
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            D_800F3896 = 0;
            D_800F99E4 = 1;
            D_800F3894 = 0x14;
            D_800F38A2 = 0x17;
            D_800F389E = D_80151840 / 10;
            func_800E6B94();
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            D_800F99E4 = 1;
            D_800F3896 = 1;
            BattleSetStatusFlashState(0x14);
            func_800BB9B8(4);
        } else {
            if (g_Pad0KeysRepeat & PAD_RIGHT) {
                D_80151840 += 1000;
            } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                D_80151840 -= 1000;
            } else if (g_Pad0KeysRepeat & PAD_UP) {
                D_80151840 += 10000;
            } else if (g_Pad0KeysRepeat & PAD_DOWN) {
                D_80151840 -= 10000;
            }
            if ((s32)D_80151840 < 0) {
                D_80151840 = 0;
            }
            if (D_80151840 > 600000) {
                D_80151840 = 600000;
            }
            if (D_80151840 > Savemap.gil) {
                D_80151840 = Savemap.gil;
            }
        }
    }
}

void BattleSetupScreenNoop10(void) {}

void BattleMenuWidgetCommandReset(void) {
    MenuTable* s;
    s16 rows;

    D_800F977C = 0;
    func_800A4F60(D_800F38A0, 0);
    rows = g_ActiveCharacters[D_800F38A0].unk21;
    D_800F1EF0 = D_800F3163[rows];
    D_800F1F02 = D_800F3163[rows];
    s = &D_800F90B4[D_800F38A0].table00;
    if (D_800F57CC == 0) {
        s->column = 0;
        s->row = 0;
        s->colOffset = 0;
        s->rowOffset = 0;
    }
    s->numRowsPerPage = 4;
    s->numTotalRows = 4;
    s->numColumns = rows;
    s->numTotalColumns = rows;
    s->wrapModeX = 0;
    s->wrapModeY = 1;
    s->scrollAnimX = 0;
    s->scrollAnimY = 0;
    s->scrolling = 0;
}

// Input handler of the command menu (window 1). Left or right that does not
// move the cursor opens window 0x12 or 0x13 beside the menu; circle runs the
// action of the selected command. In the target, case 10 jumps into the code
// of cases 3 and 5 and does not repeat it, hence the goto.
void func_800DEC10(void) {
    MenuTable* menu;
    ActiveCharCommandMenu* commands;
    s16 oldColumn;
    s16 oldRow;
    s16 dColumn;
    s16 dRow;
    s32 i;

    func_800A4F60(D_800F38A0, 0);
    if (D_800F977C == 0) {
        func_800BB9B8(2);
        D_800F977C = 1;
    }
    menu = &D_800F90B4[D_800F38A0].table00;
    commands = g_ActiveCharacters[D_800F38A0].commandMenu;
    if (D_800F3896 != 1 || D_800F99E4 != 0) {
        return;
    }
    oldColumn = menu->column;
    oldRow = menu->row;
    SysMenuHandleButtons(menu);
    dColumn = menu->column - oldColumn;
    dRow = menu->row - oldRow;
    for (i = 0; i < 20; i++) {
        if (commands[menu->column * 4 + menu->row].id != 0xFF) {
            break;
        }
        menu->row += dRow;
        menu->column += dColumn;
        menu->row &= 3;
        menu->column %= g_ActiveCharacters[D_800F38A0].unk21;
    }
    if (menu->column == oldColumn && (g_Pad0KeysRepeat & PAD_LEFT)) {
        func_800BB9B8(1);
        D_800F389C = 0x12;
        D_800F3896 = 2;
        BattleMenuWidgetOpen(D_800F1E54[1].x - 0x30, menu->row * 12 + 3, 2);
        D_800F99E4 = 1;
    } else if (menu->column == oldColumn && (g_Pad0KeysRepeat & PAD_RIGHT)) {
        func_800BB9B8(1);
        D_800F389C = 0x13;
        D_800F3896 = 3;
        BattleMenuWidgetOpen(D_800F1E54[1].x + D_800F1E54[1].w - 8, menu->row * 12 + 3, 3);
        D_800F99E4 = 1;
    } else if (g_Pad0KeysRepeat & PAD_CIRCLE) {
        D_800F38A5 = 1;
        D_800F99E4 = 1;
        if (!(commands[menu->column * 4 + menu->row].unk4 & 2)) {
            func_800BB9B8(1);
            D_800F389D = commands[menu->column * 4 + menu->row].initialCursorAction;
            D_800F389C = commands[menu->column * 4 + menu->row].id;
            D_801516F8 = g_BattleData.unk152;
            D_800F38A4 = 0;
            switch (D_800F389D) {
            case 0:
                D_800F38A5 = 1;
                D_800F3894 = 1;
                D_800F3896 = 0;
                D_800F38A2 = commands[menu->column * 4 + menu->row].targetFlags;
                func_800E6B94();
                break;
            case 7:
                D_800F38A5 = 0;
                D_800F3894 = 1;
                D_800F3896 = 0;
                D_800F38A2 = commands[menu->column * 4 + menu->row].targetFlags;
                func_800E6B94();
                break;
            case 8:
                D_800F38A4 = 1;
                /* fallthrough */
            case 1:
                D_800F3896 = 6;
                BattleMenuWidgetOpen(-1, -1, 6);
                break;
            case 10:
                D_800F38A4 = 1;
                goto open5;
            case 9:
                D_800F38A4 = 1;
                /* fallthrough */
            case 2:
                D_800F3896 = 7;
                D_800F99E4 = 1;
                BattleMenuWidgetOpen(-1, -1, 7);
                break;
            case 4:
                D_800F3896 = 4;
                D_800F99E4 = 1;
                BattleMenuWidgetOpen(-1, -1, 4);
                break;
            case 11:
                if (D_800F1998 & 0x40) {
                    D_800F3896 = 0x14;
                    D_800F99E4 = 1;
                    BattleMenuWidgetOpen(-1, -1, 0x14);
                } else {
                    D_800F3896 = 5;
                    D_800F99E4 = 1;
                    D_800F389D = 5;
                    D_800F389C = 8;
                    BattleMenuWidgetOpen(-1, -1, 5);
                }
                break;
            case 3:
            case 5:
            open5:
                D_800F3896 = 5;
                BattleMenuWidgetOpen(-1, -1, 5);
                break;
            case 6:
                D_800F99E4 = 1;
                D_800F38A1 = D_800F38A0;
                if (Savemap.partyID[D_800F38A1] == CHAR_TIFA) {
                    D_800F3896 = 0x1B;
                    BattleMenuWidgetOpen(-1, -1, 0x1B);
                    func_800BB9FC(0x1D3);
                } else if (
                    Savemap.partyID[D_800F38A1] == CHAR_CAITSITH && Savemap.party[CHAR_CAITSITH].limit_level == 2) {
                    D_800F3896 = 0x1A;
                    BattleMenuWidgetOpen(-1, -1, 0x1A);
                    func_800BB9FC(0x1D3);
                } else {
                    D_800F3896 = 0x18;
                    BattleMenuWidgetOpen(-1, -1, 0x18);
                }
                break;
            }
        } else {
            func_800BB9B8(3);
        }
    }
}

void BattleSetupScreenNoop11(void) {}

void BattleMenuWidgetInit(void) {
    BattleMenuWidget* widget = &D_800F90B4[D_800F38A0].widget;
    u8 v;

    if (D_800F57CC == 0) {
        widget->unkA = 0;
        widget->cursorRow = 0;
        widget->unk0 = 0;
        widget->scroll = 0;
    }
    widget->unkC = 1;
    widget->unkD = 3;
    *(u16*)widget->unk4 = 1;
    v = D_80166F74;
    widget->unk10 = 2;
    widget->unk11 = 0;
    widget->unkE = 0;
    widget->unkF = 0;
    widget->unk8 = 0;
    widget->unk6 = v << 1;
}

void func_800DF2CC(void) {
    MenuTable* menu = (MenuTable*)&D_800F90B4[D_800F38A0].widget;
    BattleItemEntry* items = D_801671B8;
    s16 index;
    s32 disabled;

    if (D_800F3896 == 5) {
        if (D_80166F75 != 0) {
            D_80166F75 = 0;
            D_800F99E4 = 1;
        }
        if (D_800F99E4 == 0) {
            SysMenuHandleButtons(menu);
            if (menu->scrolling == 0) {
                if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                    D_800F99E4 = 1;
                    index = menu->column + menu->row + menu->rowOffset;
                    if (D_800F389D == 3 || D_800F389D == 10) {
                        disabled = items[index].unk4 & 2;
                    } else {
                        disabled = items[index].unk4 & 8;
                    }
                    if (!disabled && items[index].id != 0xFFFF) {
                        func_800BB9B8(1);
                        D_800F389E = items[index].id;
                        D_800F38A2 = items[index].targetFlags;
                        D_800FAFD4 = index;
                        func_800E6B94();
                        D_800F3896 = 0;
                        D_800F3894 = 5;
                        D_8016208C = func_80014CBC(4, items[index].id);
                        if (D_8016208C != -1) {
                            BattleMenuWidgetOpen(-1, -1, 0x15);
                        }
                    } else {
                        func_800BB9B8(3);
                    }
                } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                    func_800BB9B8(4);
                    D_800F99E4 = 1;
                    D_800F3896 = 1;
                    BattleSetStatusFlashState(5);
                }
            }
        }
    }
}

void BattleMenuWidgetNoop1(void) {}

void BattleMenuWidgetSubReset(void) {
    MenuTable* s = &D_800F90B4[D_800F38A0].table24;

    if (D_800F57CC == 0) {
        s->column = 0;
        s->row = 0;
        s->colOffset = 0;
        s->rowOffset = 0;
    }
    s->numColumns = 3;
    s->numRowsPerPage = 3;
    s->numTotalColumns = 3;
    s->numTotalRows = 0x12;
    s->wrapModeX = 2;
    s->wrapModeY = 0;
    s->scrollAnimX = 0;
    s->scrollAnimY = 0;
    s->scrolling = 0;
    func_800A4F60(D_800F38A0, 1);
}

void func_800DF5C8(void) {
    MagicRecord* magics;
    MenuTable* menu;
    s32 index;

    func_800A4F60(D_800F38A0, 1);
    magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[0];
    menu = &D_800F90B4[D_800F38A0].table24;
    if (D_800F3896 == 6 && D_800F99E4 == 0) {
        SysMenuHandleButtons(menu);
        if (menu->scrolling == 0) {
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                D_800F99E4 = 1;
                index = menu->column + menu->row * 3 + menu->rowOffset * 3;
                if (!(magics[index].menuflags & 2) && magics[index].id != 0xFF) {
                    func_800BB9B8(1);
                    D_800F389E = magics[index].id;
                    D_800F38A2 = magics[index].targetFlags;
                    D_800FAFD4 = index;
                    func_800E6B94();
                    D_800F3896 = 0;
                    D_800F3894 = 6;
                    D_8016208C = func_80014CBC(0, magics[index].id);
                    if (D_8016208C != -1) {
                        BattleMenuWidgetOpen(-1, -1, 0x15);
                    }
                } else {
                    func_800BB9B8(3);
                }
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                func_800BB9B8(4);
                D_800F99E4 = 1;
                D_800F3896 = 1;
                BattleSetStatusFlashState(6);
            }
        }
    }
}

void BattleMenuWidgetNoop2(void) {}

void BattleMenuNoop1(void) {}

void func_800DF7CC(void) {
    s32 canConfirm;
    s32 type;

    canConfirm = 1;
    type = g_BattleData.activeEncounter.setup.type;
    if (type < NUM_SETUP) {
        canConfirm = type < SETUP_SIDE_ATTACK;
    }
    if (D_800F3896 == 2 && D_800F99E4 == 0) {
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            if (canConfirm) {
                func_800BB9B8(1);
                D_800F99E4 = 1;
                D_800F3896 = -1;
                func_800A4350(D_800F38A0, D_800F389C, D_800F389E, D_801516F8);
                BattleSetStatusFlashState(1);
                BattleSetStatusFlashState(2);
            } else {
                func_800BB9B8(3);
            }
        } else if ((g_Pad0KeysRepeat & PAD_RIGHT) || (g_Pad0KeysRepeat & PAD_CROSS)) {
            func_800BB9B8(4);
            D_800F99E4 = 1;
            D_800F3896 = 1;
            BattleSetStatusFlashState(2);
        }
    }
}

void BattleMenuNoop2(void) {}

void BattleMenuNoop3(void) {}

void BattleMenuInputState3(void) {
    u16* tapped;

    if (D_800F3896 == 3 && D_800F99E4 == 0) {
        tapped = &g_Pad0KeysRepeat;
        if (*tapped & PAD_CIRCLE) {
            func_800BB9B8(1);
            D_800F99E4 = 1;
            D_800F3896 = -1;
            func_800A4350(D_800F38A0, D_800F389C, D_800F389E, D_801516F8);
            BattleSetStatusFlashState(3);
            BattleSetStatusFlashState(1);
        } else if (g_Pad0KeysRepeat & (PAD_LEFT | PAD_CROSS)) {
            func_800BB9B8(4);
            D_800F99E4 = 1;
            D_800F3896 = 1;
            BattleSetStatusFlashState(3);
        }
    }
}

void BattleMenuNoop4(void) {}

void BattleMenuWidgetSub2Reset(void) {
    MenuTable* s = &D_800F90B4[D_800F38A0].table36;

    if (D_800F57CC == 0) {
        s->column = 0;
        s->row = 0;
        s->colOffset = 0;
        s->rowOffset = 0;
    }
    s->numColumns = 1;
    s->numRowsPerPage = 3;
    s->numTotalColumns = 1;
    s->numTotalRows = 0x10;
    s->wrapModeX = 2;
    s->wrapModeY = 0;
    s->scrollAnimX = 0;
    s->scrollAnimY = 0;
    s->scrolling = 0;
    func_800A4F60(D_800F38A0, 2);
}

void BattleMenuInputState7(void) {
    MagicRecord* summons = &g_ActiveCharacters[D_800F38A0].enabledMagic[56];
    MenuTable* menu = &D_800F90B4[D_800F38A0].table36;
    s32 index;
    MagicRecord* summon;
    u8 id;

    func_800A4F60(D_800F38A0, 2);
    if (D_800F3896 == 7 && D_800F99E4 == 0) {
        SysMenuHandleButtons(menu);
        if (menu->scrolling == 0) {
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                D_800F99E4 = 1;
                index = menu->column + menu->row + menu->rowOffset;
                summon = (MagicRecord*)((index * sizeof(MagicRecord)) + (s32)summons);
                if (!(summon->menuflags & 2) && summon->id != 0xFF) {
                    func_800BB9B8(1);
                    id = summon->id;
                    D_800FAFD4 = index;
                    D_800F389E = id;
                    D_800F38A2 = summon->targetFlags;
                    func_800E6B94();
                    D_800F3896 = 0;
                    D_800F3894 = 7;
                } else {
                    func_800BB9B8(3);
                }
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                func_800BB9B8(4);
                D_800F99E4 = 1;
                D_800F3896 = 1;
                BattleSetStatusFlashState(7);
            }
        }
    }
}

void BattleMenuNoop5(void) {}

void func_800DFC40(void) {
    if (D_800F57CC == 0) {
        D_800F90B4[D_800F38A0].table48.column = 0;
        D_800F90B4[D_800F38A0].table48.row = 0;
        D_800F90B4[D_800F38A0].table48.colOffset = 0;
        D_800F90B4[D_800F38A0].table48.rowOffset = 0;
    }
    D_800F90B4[D_800F38A0].table48.numColumns = 2;
    D_800F90B4[D_800F38A0].table48.numRowsPerPage = 3;
    D_800F90B4[D_800F38A0].table48.numTotalColumns = 2;
    D_800F90B4[D_800F38A0].table48.numTotalRows = 0xC;
    D_800F90B4[D_800F38A0].table48.wrapModeX = 2;
    D_800F90B4[D_800F38A0].table48.wrapModeY = 0;
    D_800F90B4[D_800F38A0].table48.scrollAnimX = 0;
    D_800F90B4[D_800F38A0].table48.scrollAnimY = 0;
    D_800F90B4[D_800F38A0].table48.scrolling = 0;
    func_800A4F60(D_800F38A0, 3);
}

void func_800DFE34(void) {
    MagicRecord* magics;
    MenuTable* menu;
    s32 index;

    func_800A4F60(D_800F38A0, 3);
    magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[72];
    menu = &D_800F90B4[D_800F38A0].table48;
    if (D_800F3896 == 4 && D_800F99E4 == 0) {
        SysMenuHandleButtons(menu);
        if (menu->scrolling == 0) {
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                D_800F99E4 = 1;
                index = menu->column + menu->row * 2 + menu->rowOffset * 2;
                if (!(magics[index].menuflags & 2) && magics[index].id != 0xFF) {
                    func_800BB9B8(1);
                    D_800F389E = magics[index].id;
                    D_800F38A2 = magics[index].targetFlags;
                    D_800FAFD4 = index;
                    func_800E6B94();
                    D_800F3896 = 0;
                    D_800F3894 = 4;
                } else {
                    func_800BB9B8(3);
                }
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                D_800F99E4 = 1;
                D_800F3896 = 1;
                BattleSetStatusFlashState(4);
            }
        }
    }
}

void BattleMenuNoop6(void) {}

void BattleMenuWidgetSub4Reset(void) {
    MenuTable* s;
    s32 rows;
    s32 index;

    rows = g_ActiveCharacters[D_800F38A0].limits.activeLimits;
    s = &D_800F90B4[D_800F38A0].table5A;
    D_80162970 = rows;
    if (Savemap.partyID[D_800F38A1] == 0xFF) {
        D_80162970 = 1;
    }
    index = rows - 1;
    D_800F1E54[24].h = D_800F3168[index];
    D_800F1E54[24].rects[0][3] = D_800F3168[index] - 3;
    if (D_800F57CC == 0) {
        s->column = 0;
        s->row = 0;
        s->colOffset = 0;
        s->rowOffset = 0;
    }
    s->numColumns = 1;
    s->numRowsPerPage = D_80162970;
    s->numTotalColumns = 1;
    s->numTotalRows = D_80162970;
    s->wrapModeX = 0;
    if (D_80162970 == 1) {
        s->wrapModeY = 0;
    } else {
        s->wrapModeY = 1;
    }
    s->scrollAnimX = 0;
    s->scrollAnimY = 0;
    s->scrolling = 0;
}

void BattleMenuInputState18(void) {
    BattleLimitData* limits = &g_ActiveCharacters[D_800F38A1].limits;
    MenuTable* menu = &D_800F90B4[D_800F38A1].table5A;

    if (D_800F3896 == 0x18 && D_800F99E4 == 0) {
        SysMenuHandleButtons(menu);
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            func_800BB9B8(1);
            D_800F38A2 = limits->unk3[menu->row];
            D_800F389E = limits->limitId[menu->row];
            D_800FAFD4 = menu->row;
            func_800E6B94();
            D_800F3894 = 0x18;
            D_800F3896 = 0;
            D_800F99E4 = 1;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            func_800BB9B8(4);
            D_800F99E4 = 1;
            D_800F3896 = 1;
            BattleSetStatusFlashState(0x18);
        }
    }
}

void BattleMenuNoop7(void) {}

void BattleMenuResetSelectorStateAlt();
void BattleMenuEnterStateA(void) { BattleMenuResetSelectorStateAlt(); }

void BattleMenuInputState1B(void) {
    BattleLimitData* temp_s0;

    temp_s0 = &g_ActiveCharacters[D_800F38A1].limits;
    if (D_800F3896 == 0x1B && D_800F99E4 == 0) {
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            if (BattleMenuGetSelectorStatusAlt() == 2) {
                D_800F99E4 = 1;
                func_800BB9B8(1);
                D_800F38A2 = temp_s0->unk3[0];
                D_800F389E = temp_s0->limitId[0];
                D_800FAFD4 = 0;
                func_800E6B94();
                func_800DDFEC();
                BattleMenuUpdateSelectorIconsAlt();
                BattleSetStatusFlashState(0x1B);
                BattleSetStatusFlashState(1);
            }
        } else if ((g_Pad0KeysRepeat & PAD_CROSS) && (BattleMenuGetSelectorStatusAlt() == 0)) {
            func_800BB9B8(4);
            D_800F99E4 = 1;
            D_800F3896 = 1;
            BattleSetStatusFlashState(0x1B);
        }
    }
}

void BattleMenuNoop8(void) {}

void BattleMenuEnterStateB(void) { BattleMenuResetSelectorState(); }

void BattleMenuInputState1A(void) {
    BattleLimitData* temp_s0;

    temp_s0 = &g_ActiveCharacters[D_800F38A1].limits;
    if ((D_800F3896 == 0x1A) && (D_800F99E4 == 0)) {
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            D_800F99E4 = 1;
            if (BattleMenuGetSelectorStatus() == 2) {
                func_800BB9B8(1);
                D_800F38A2 = temp_s0->unk3[0];
                D_800F389E = temp_s0->limitId[0];
                D_800FAFD4 = 0;
                func_800E6B94();
                func_800DDFEC();
                BattleMenuUpdateSelectorIcons();
                BattleSetStatusFlashState(0x1A);
                BattleSetStatusFlashState(1);
            }
        } else if ((g_Pad0KeysRepeat & PAD_CROSS) && (BattleMenuGetSelectorStatus() == 0)) {
            func_800BB9B8(4);
            D_800F99E4 = 1;
            D_800F3896 = 1;
            BattleSetStatusFlashState(0x1A);
        }
    }
}

void BattleMenuNoop9(void) {}

void BattleMenuInitCommandCursor(void) {
    s32 i;

    SysMenuSetCursorMovement(&D_800F90B4[0].table7E, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0);
    for (i = 1; i < 0x1C; i++) {
        if (D_800F514C[i] != 0) {
            BattleSetStatusFlashState(i);
        }
    }
    D_800F57D4 = 5;
    func_800E58CC();
}

void func_800E05E4(void) {
    if (D_800F3896 == 0x1C) {
        switch (D_800F57D4) {
        case 0:
            SysMenuHandleButtons(&D_800F90B4[0].table7E);
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (D_800F90B4[0].table7E.column == 0) {
                    BattleMenuResetSelectorCursor();
                    D_800F57D4 = 2;
                } else {
                    func_800A4844(0);
                }
            }
            break;
        case 1:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (BattleMenuGetActivePartyByte() != 0) {
                    D_800F57D4 = 3;
                }
            }
            break;
        case 2:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                func_800BB9FC(0x1D3);
                D_800F57D4 = 1;
            }
            break;
        case 3:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                func_800A4844(1);
                BattleSetStatusFlashState(0x1C);
                D_800F57D4 = 4;
                Savemap.memory_bank_1[0x74] = D_80163604;
                D_80163604++;
            }
            break;
        case 5:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                D_800F57D4 = 0;
            }
            break;
        }
    }
}

void BattleMenuNoop10(void) {}

void BattleMenuFlagTableReset(void) {
    s32 i;

    SysMenuSetCursorMovement(&D_800F90B4[0].table90, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0);
    i = 1;
    do {
        if ((i != 9) && (D_800F514C[i] != 0)) {
            BattleSetStatusFlashState(i);
        }
        i++;
    } while (i < 0x20);
}

void BattleMenuInputState9(void) {
    if (D_800F3896 == 9) {
        SysMenuHandleButtons(&D_800F90B4[0].table90);
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (D_800F90B4[0].table90.column == 0) {
                func_800A4844(1);
            } else {
                func_800A4844(0);
            }
            BattleSetStatusFlashState(9);
        }
    }
}

void func_800E08C4(s16 id) {
    if (id == 0) {
        D_800F1E54[id].unkC += D_800F1E54[id].w / 45;
        D_800F1E54[id].unkE++;
    } else {
        D_800F1E54[id].unkC += D_800F1E54[id].w / 5;
        D_800F1E54[id].unkE += D_800F1E54[id].h / 5;
    }
    if (D_800F1E54[id].unkC > D_800F1E54[id].w) {
        if (D_800F1E54[id].unkE > D_800F1E54[id].h) {
            D_800F514C[id] = 2;
        }
        if (D_800F1E54[id].w < D_800F1E54[id].unkC) {
            D_800F1E54[id].unkC = D_800F1E54[id].w;
        }
    }
    if (D_800F1E54[id].h < D_800F1E54[id].unkE) {
        D_800F1E54[id].unkE = D_800F1E54[id].h;
    }
    D_800F1E54[id].halfW = D_800F1E54[id].w / 2 - D_800F1E54[id].unkC / 2;
    D_800F1E54[id].halfH = D_800F1E54[id].h / 2 - D_800F1E54[id].unkE / 2;
}

void func_800E0BE0(s16 id) {
    D_800F1E54[id].unkC -= D_800F1E54[id].w / 4;
    D_800F1E54[id].unkE -= D_800F1E54[id].h / 4;
    if (D_800F1E54[id].unkC <= 0 && D_800F1E54[id].unkE <= 0) {
        D_800F514C[id] = 0;
    }
    if (D_800F1E54[id].unkC <= 0) {
        D_800F1E54[id].unkC = 1;
    }
    if (D_800F1E54[id].unkE <= 0) {
        D_800F1E54[id].unkE = 1;
    }
    D_800F1E54[id].halfW = D_800F1E54[id].w / 2 - D_800F1E54[id].unkC / 2;
    D_800F1E54[id].halfH = D_800F1E54[id].h / 2 - D_800F1E54[id].unkE / 2;
}

static void BattleMenuClearWidgetFlags(void) {
    s16 i;

    for (i = 0; i < 0x20; i++) {
        D_800F514C[i] = 0;
    }
}

// Per-frame update for the in-battle command/item/magic menus: refreshes the 32
// menu widgets (open/update/close via the handler table), then routes pad
// input.
//
// For the item list (menu state 0xA) this is where item counts change. Pressing
// OK decrements the count of the entry under the cursor in the battle item list
// (D_801671B8, one 6-byte entry per battle-usable item); on the first W-Item
// selection it also saves the chosen entry (id/index/target) into
// D_800F314E/D_800F562C/... before advancing to the second selection.
//
// Pressing Cancel during the second W-Item selection refunds one unit, but to
// the entry at the SAVED index (D_800F562C), not the one that was decremented,
// and without checking that a refund is still owed. Repeating select/cancel
// therefore adds one to the first item's count each time (clamped at 99), and
// restores its slot id if it had reached zero: the W-Item duplication glitch.
static void BattleMenuUpdate(void) {
    BattleItemEntry* list;
    BattleMenuWidget* menu;
    void (*handler)(void);
    s16 i;
    if ((D_800F514D != 0) && (Savemap.partyID[D_800F38A0] == 0xFF)) {
        for (i = 1; i < 0x20; i++) {
            if (D_800F514C[i] != 0) {
                BattleSetStatusFlashState(i);
            }
        }
    }
    menu = &D_800F90B4[D_800F38A0].widget;
    list = D_801671B8;
    if (g_Pad0Keys & PAD_SQUARE) {
        D_800F99E4 = 1;
    } else {
        D_800F99E4 = 0;
    }
    if ((D_800F99E4 == 0) && ((D_800F514D == 2) || (D_800F515F == 2))) {
        if ((D_800F5166 != 2) && (D_800F5167 != 2)) {
            if (g_Pad0KeysPressed & PAD_TRIANGLE) {
                func_800BB9B8(1);
                func_800A4E40();
                D_800F99E4 = 1;
                D_800F3896 = -1;
                for (i = 1; i < 0x20; i++) {
                    if (D_800F514C[i] != 0) {
                        BattleSetStatusFlashState(i);
                    }
                }
            }
        }
    }
    {
        for (i = 0; i < 0x20; i++) {
            switch (D_800F514C[i]) {
            case 1:
                func_800E08C4(i);
                break;

            case 2:
                if (i == 0x1C) {
                    D_800F300C[i]();
                } else if (D_800F5168 == 0) {
                    handler = D_800F300C[i];
                    handler();
                }
                break;

            case 3:
                func_800E0BE0(i);
                break;

            case 0:

            case 4:
                break;
            }
        }
    }
    if (D_800F3896 == 0) {
        BattleMenuSetTargetMask();
        func_800E7170();
        D_800F310E = 0;
        if (!((((s32)D_801516F8) >> D_800F38A9) & 1)) {
            D_800F310E = 1;
        }
        if ((D_80166F75 != 0) && (((D_800F389D == 0xA) || (D_800F389D == 3)) || (D_800F389D == 5))) {
            D_800F3120 = 1;
            D_80166F75 = 0;
            D_800F99E4 = 1;
            D_800F3896 = (s16)D_800F3894;
            if (D_800F5161 != 0) {
                BattleSetStatusFlashState(0x15);
            }
            return;
        }
        if (D_800F99E4 == 0) {
            if ((g_Pad0KeysRepeat & PAD_CIRCLE) != 0) { // pressed Confirm/OK
                if ((D_800FAFDC != 0) || (D_800F310E != 0)) {
                    func_800BB9B8(3);
                    D_800F99E4 = 1;
                    return;
                }
                if (D_800F38A4) {
                    if (D_800F38A4 == 2) {
                        if (D_800F389D == 0xA) {
                            list[menu->cursorRow + menu->scroll].count -= 1;
                            if (list[menu->cursorRow + menu->scroll].count == 0) {
                                list[menu->cursorRow + menu->scroll].id = 0xFFFF;
                            }
                        }
                        BattleMenuCommitWItemPair();
                        return;
                    }
                    if (D_800F389D == 0xA) {
                        list[menu->cursorRow + menu->scroll].count -= 1;
                        if (list[menu->cursorRow + menu->scroll].count == 0) {
                            list[menu->cursorRow + menu->scroll].id = 0xFFFF;
                        }
                    }
                    D_800F3120 = 1;
                    D_800F99E4 = 1;
                    D_800F38A4 += 1;
                    // remember the first item (id, slot, target); the second
                    // pick and the cancel refund read these back
                    D_800F314E = D_800F389E;
                    D_800F562C = D_800FAFD4;
                    D_800F5630 = D_800F38A6;
                    D_800F5634 = D_801516F8;
                    D_800F5638 = D_800F38A7;
                    D_800F563C = D_80151698;
                    D_800F3896 = (s16)D_800F3894;
                    if (D_800F5161 != 0) {
                        BattleSetStatusFlashState(0x15);
                    }
                    return;
                }
                if (((D_800F389D == 3) || (D_800F389D == 0xA)) || (D_800F389D == 5)) {
                    list[menu->cursorRow + menu->scroll].count -= 1;
                    if (list[menu->cursorRow + menu->scroll].count == 0) {
                        list[menu->cursorRow + menu->scroll].id = 0xFFFF;
                    }
                }
                func_800DDFEC();
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {          // pressed Cancel/Back
                if ((D_800F38A4 == 2) && (D_800F389D == 0xA)) { // in the item menu?
                    if (list[D_800F562C].count == 0) {
                        list[D_800F562C].id = D_800F314E;
                    }
                    list[D_800F562C].count += 1;
                    if (list[D_800F562C].count >= 0x64) { // max stack is 99
                        list[D_800F562C].count = 0x63;
                    }
                }
                func_800BB9B8(4);
                D_800F3120 = 1;
                D_800F99E4 = 1;
                D_800F3896 = (s16)D_800F3894;
                if (D_800F5161 != 0) {
                    BattleSetStatusFlashState(0x15);
                }
            }
        }
    }
}

void BattleMenuInit(void) {
    _D_80062DFD = 1;
    D_80163604 = 0;
    D_801635F8 = 0;
    D_80163600 = Savemap.time & 0x7F;
    BattleMenuUpdateHpMpBars();
    D_800F3150 = g_BattleData.limitReadyMask;
    D_800F3110 = 1;
    D_800F3896 = -1;
    BattleMenuClearWidgetFlags();
    if (D_800F3110 != 0) {
        D_800F3110 = 0;
    }
    D_80062D98 = 0;
    g_SavemapBusy = 0;
    D_800F198C = g_BattleData.limitReadyMask;
    D_800F57CC = (Savemap.config >> 4) & 3;
}

extern s32 D_800F316C[];

void func_800E16B8(OT_TYPE* ot, s32 x, s32 y, s32 value) {
    RECT rect;
    Gpu prim;
    s32 i;
    s32 digit;

    prim.sprt = D_80163C74;
    setSprt(prim.sprt);
    SetShadeTex(prim.sprt, 1);
    prim.sprt->x0 = x + 0x20;
    prim.sprt->y0 = y;
    prim.sprt->u0 = (value & 1) ? 0xA8 : 0xA0;
    prim.sprt->v0 = 0x50;
    prim.sprt->w = 8;
    prim.sprt->h = 0x15;
    prim.sprt->clut = GetClut(0x100, 0x1EC);
    AddPrim(ot, prim.sprt++);
    if (value >= 6000) {
        value = 5999;
    }
    for (i = 0; i < 4; i++) {
        digit = value / D_800F316C[i];
        setSprt(prim.sprt);
        SetShadeTex(prim.sprt, 1);
        prim.sprt->x0 = x;
        prim.sprt->y0 = y;
        prim.sprt->u0 = (digit % 5) * 16 - 0x50;
        prim.sprt->v0 = (digit >= 5) ? 0x68 : 0x50;
        prim.sprt->w = 0x10;
        prim.sprt->h = 0x15;
        prim.sprt->clut = GetClut(0x100, 0x1EC);
        AddPrim(ot, prim.sprt++);
        if (i == 1) {
            x += 8;
        }
        x += 0x10;
        value %= D_800F316C[i];
    }
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x100;
    SetDrawMode(prim.dr_mode, 0, 1, 0x3F, &rect);
    AddPrim(ot, prim.dr_mode++);
    D_80163C74 = prim.dr_mode;
}

// Old-style definition: its one caller, func_800E3088, passes four arguments
// and does not narrow the second one, so no prototype was in scope there.
static void BattleMenuDrawIcon(arg0, arg1, arg2) s16 arg0;
s16 arg1;
s32 arg2;
{
    s32 temp_a2;
    u32 var_a3;
    s32 x;
    s32 y;

    if (arg2 < 0x80) {
        var_a3 = 0;
    } else if (arg2 < 0x100) {
        temp_a2 = arg2 - 0x80;
        if (temp_a2 < 0x10) {
            var_a3 = 1;
        } else if (temp_a2 < 0x20) {
            var_a3 = 3;
        } else if (temp_a2 < 0x30) {
            var_a3 = 2;
        } else if (temp_a2 < 0x3E) {
            var_a3 = 5;
        } else if (temp_a2 < 0x49) {
            var_a3 = 4;
        } else if (temp_a2 < 0x57) {
            var_a3 = 9;
        } else if (temp_a2 < 0x65) {
            var_a3 = 6;
        } else if (temp_a2 < 0x72) {
            var_a3 = 7;
        } else {
            var_a3 = 8;
        }
    } else if (arg2 < 0x120) {
        var_a3 = 10;
    } else {
        var_a3 = 11;
    }
    x = ((var_a3 & 1) << 4) | 0x60;
    y = ((var_a3 >> 1) << 4) + 0x70;
    SysMenuDrawTexturedRect(arg0, arg1, x, y, 0x10, 0x10, 1, 0);
}

s32 BattleMenuCalcRatio16(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] == 0) {
            s16 val1 = g_ActiveCharacters[i].hp;
            s16 val2 = g_ActiveCharacters[i].baseHp;
            return (val1 * 0xFFFF) / val2;
        }
    }
}

void BattleMenuDrawPartyHpMpBars(s16 partyIndex) {
    MenuHpMpBar bar;
    ActiveCharacterData* character;

    character = &g_ActiveCharacters[partyIndex];
    bar.x = 0x90;
    bar.y = partyIndex * 16 + 0x10;
    bar.w = 0x3C;
    bar.h = 1;
    bar.barValue = D_8015174C[partyIndex] >> 8;
    bar.fillValue = D_801517C8[partyIndex] >> 8;
    bar.max = character->baseHp;
    bar.barMode = D_801031F4[partyIndex];
    bar.r = 0;
    bar.g = 0x80;
    bar.b = 0xFF;
    SysMenuDrawHpMpBar(&bar);
    bar.x = 0xCF;
    bar.y = partyIndex * 16 + 0x10;
    bar.w = 0x1E;
    bar.h = 1;
    bar.barValue = D_8015178C[partyIndex] >> 8;
    bar.fillValue = D_8015187C[partyIndex] >> 8;
    bar.max = character->baseMp;
    bar.barMode = D_80151688[partyIndex];
    bar.r = 0;
    bar.g = 0xFF;
    bar.b = 0x80;
    SysMenuDrawHpMpBar(&bar);
}

void BattleMenuUpdateHpMpBars(void) {
    ActiveCharacterData* activeCharacters = g_ActiveCharacters;
    s16 i;
    s32 hp;
    s32 mp;

    // Used for representation of active battle characters' HP and MP in battle
    // menu.
    if (!g_ActiveCharsHPMPInited) {
        for (i = 0; i < 3; i++) {
            D_801516A4[i] = activeCharacters[i].hp << 8;
            D_801516CC[i] = activeCharacters[i].mp << 8;
        }
        g_ActiveCharsHPMPInited = 1;
    }

    // Makes the ATB bar pulse orange after it's filled.
    g_AtbBarPulseColor += g_AtbBarPulseValue;
    if (g_AtbBarPulseColor > 176) {
        g_AtbBarPulseValue = -g_AtbBarPulseValue;
    }
    if (g_AtbBarPulseColor < 0) {
        g_AtbBarPulseColor = 0;
        g_AtbBarPulseValue = -g_AtbBarPulseValue;
    }

    for (i = 0; i < 3; i++) {
        if (Savemap.party[i].char_id != 0xFF) {
            hp = activeCharacters[i].hp << 8;
            if (D_801516A4[i] > hp) {
                D_801516A4[i] -= (activeCharacters[i].baseHp << 8) / 240;
                if (D_801516A4[i] < hp) {
                    D_801516A4[i] = activeCharacters[i].hp << 8;
                }
                D_8015174C[i] = hp;
                D_801517C8[i] = D_801516A4[i];
                D_801031F4[i] = 2;
            } else if (D_801516A4[i] < hp) {
                D_801516A4[i] += (activeCharacters[i].baseHp << 8) / 240;
                if (D_801516A4[i] > hp) {
                    D_801516A4[i] = activeCharacters[i].hp << 8;
                }
                D_8015174C[i] = D_801516A4[i];
                D_801517C8[i] = hp;
                D_801031F4[i] = 1;
            } else {
                D_8015174C[i] = hp;
                D_801517C8[i] = hp;
                D_801031F4[i] = 0;
            }

            mp = activeCharacters[i].mp << 8;
            if (D_801516CC[i] > mp) {
                D_801516CC[i] -= (activeCharacters[i].baseMp << 8) / 240;
                if (D_801516CC[i] < mp) {
                    D_801516CC[i] = activeCharacters[i].mp << 8;
                }
                D_8015178C[i] = mp;
                D_8015187C[i] = D_801516CC[i];
                D_80151688[i] = 2;
            } else if (D_801516CC[i] < mp) {
                D_801516CC[i] += (activeCharacters[i].baseMp << 8) / 240;
                if (D_801516CC[i] > mp) {
                    D_801516CC[i] = activeCharacters[i].mp << 8;
                }
                D_8015178C[i] = D_801516CC[i];
                D_8015187C[i] = mp;
                D_80151688[i] = 1;
            } else {
                D_8015187C[i] = mp;
                D_8015178C[i] = mp;
                D_80151688[i] = 0;
            }
        }
    }
}

static void BattleMenuDrawDigitString(s32 arg0, s32 arg1) {
    SysMenuDraw8widthFont(0xB0, arg0, &D_800F3184[arg1 * 10], 3);
}

extern s32 D_800F32E4[];
extern u8 D_800F32CC[][3];
s32 SysMenuDrawSingleLetter(s32 x, s32 y, s32 color, s32 character);

void func_800E2098(void) {
    ActiveCharacterData* chars = g_ActiveCharacters;
    RECT rect;
    s16 i;
    s16 j;
    s32 x;
    s16 alive;
    s32 r;
    s32 g;
    s32 b;
    u8 c;

    if (D_800F7DE8) {
        SysMenuDrawTexturedRect(0x117, 3, 0x60, 8, 0x18, 5, 1, 0);
    } else {
        SysMenuDrawTexturedRect(0x117, 3, 0x70, 0, 0x18, 5, 1, 0);
    }
    SysMenuDrawTexturedRect(0xE, 3, 0x80, 0x10, 0x1A, 5, 1, 0);
    SysMenuDrawTexturedRect(0x90, 3, 0x50, 0, 0x10, 5, 1, 0);
    SysMenuDrawTexturedRect(0xD2, 3, 0x60, 0, 0x10, 5, 1, 0);
    SysMenuDrawTexturedRect(0xF0, 3, 0x38, 0, 0x18, 5, 1, 0);
    SysMenuDrawTexturedRect(0x5D, 3, 0x38, 8, 0x26, 5, 1, 0);
    if ((BattleGetStatusFlashState(5) == 2 || BattleGetStatusFlashState(6) == 2 || BattleGetStatusFlashState(4) == 2 ||
         BattleGetStatusFlashState(7) == 2 || BattleGetStatusFlashState(0x1B) == 2 ||
         BattleGetStatusFlashState(0x1A) == 2) &&
        !(g_Pad0Keys & 0x80)) {
        return;
    }
    SysMenuSetDrawMode(0, 1, 0x5F, 0);
    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] == 0xFF) {
            continue;
        }
        D_800F9F28[i] &= 0xFF9CC7FC;
        if (!(D_800F1998 & 0xF) || !(D_800F9F28[i] & (1 << D_800F32E4[i]))) {
            if (D_800F9F28[i] != 0) {
                do {
                    D_800F32E4[i] = (D_800F32E4[i] + 1) % 27;
                } while (!(D_800F9F28[i] & (1 << D_800F32E4[i])));
            }
        }
        // the low half of the status word
        alive = !(*(u16*)&g_BattleData.actors[i].D_801636C4 & STATUS_DEATH);
        BattleMenuDrawPartyHpMpBars(i);
        SysMenuSetDrawMode(0, 1, 0x5F, 0);
        SysMenuUnkNoop(8);
        if (g_ActiveCharacters[i].hp == 7777) {
            x = 0xE;
            for (j = 0; j < 13; j++) {
                c = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name[j];
                if (c == 0xFF) {
                    break;
                }
                x = SysMenuDrawSingleLetter(x, i * 16 + 8, ((D_800F1998 >> 3) - j) & 7, c);
            }
            rect.x = 0;
            rect.y = 0;
            rect.w = 0xFF;
            rect.h = 0xFF;
            SetDrawMode(g_PolyPtr.dr_mode, 0, 1, 0x3E, &rect);
            AddPrim(g_CurrentOT, g_PolyPtr.dr_mode++);
        } else if (BattleGetStatusFlashState(1) == 2 && D_800F38A0 == i && BattleGetStatusFlashState(0x18) != 2) {
            SysMenuDrawString(0xE, i * 16 + 8, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name,
                              ((D_800F1998 >> 3) & 1) ? 0 : 7);
        } else {
            SysMenuDrawString(
                0xE, i * 16 + 8, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name, alive ? 7 : 2);
        }
        if (chars[i].atbTimer == 0xFFFF) {
            if (BattleGetStatusFlashState(1) == 2 && D_800F38A0 == i) {
                SysMenuDrawProgressBar(
                    0x118, i * 16 + 10, chars[i].atbTimer >> 11, 6, g_AtbBarPulseColor, g_AtbBarPulseColor / 2, 0);
            } else {
                SysMenuDrawProgressBar(0x118, i * 16 + 10, chars[i].atbTimer >> 11, 6, 0x80, 0x80, 0x20);
            }
        } else {
            SysMenuDrawProgressBar(0x118, i * 16 + 10, chars[i].atbTimer >> 11, 6, 0x10, 0x80, 0x40);
        }
        SysMenuDrawTexturedRect(0x115, (s16)(i * 16 + 9), 0x10, 0, 0x28, 0xA, 1, 0);
        if ((g_BattleData.limitReadyMask >> i) & 1) {
            r = D_800F32CC[(D_800F1998 >> 1) & 7][0];
            g = D_800F32CC[(D_800F1998 >> 1) & 7][1];
            b = D_800F32CC[(D_800F1998 >> 1) & 7][2];
        } else if (D_800F9F28[i] & 0x10) {
            r = D_800F32CC[0][0];
            g = D_800F32CC[0][1];
            b = D_800F32CC[0][2];
        } else if (D_800F9F28[i] & 0x20) {
            r = D_800F32CC[2][0];
            g = D_800F32CC[2][1];
            b = D_800F32CC[2][2];
        } else {
            r = 0x80;
            g = 0x20;
            b = 0x50;
        }
        SysMenuDrawProgressBar(0xF1, i * 16 + 10, chars[i].unk1A >> 11, 6, r, g, b);
        SysMenuDrawTexturedRect(0xEE, (s16)(i * 16 + 9), 0x10, 0, 0x28, 0xA, 1, 0);
        if (BattleGetStatusFlashState(1) != 2 || (g_Pad0Keys & 0x80)) {
            SysMenuDrawProgressBar(0x62, i * 16 + 9, chars[i].counterActionIndex >> 3, 4, 0x80, 0, 0);
            SysMenuDrawProgressBar(0x62, i * 16 + 14, chars[i].counterChance >> 3, 4, 0x80, 0x40, 0);
            SysMenuDrawTexturedRect(0x5F, (s16)(i * 16 + 8), 0xA0, 0x10, 0x26, 0xC, 1, 0);
        }
        if (chars[D_800F38A0].unk21 < 2 || BattleGetStatusFlashState(1) != 2 || (g_Pad0Keys & 0x80)) {
            if (alive) {
                SysMenuDrawDigitsWithoutLeadingZeroes(
                    0x90, i * 16 + 8, D_801516A4[i] >> 8, 4, (chars[i].baseHp / 4 < D_801516A4[i] >> 8) ? 7 : 6);
            } else {
                SysMenuDrawDigitsWithoutLeadingZeroes(0x90, i * 16 + 8, D_801516A4[i] >> 8, 4, 2);
            }
            SysMenuDrawTexturedRect(0xAC, (s16)(i * 16 + 8), 0xD8, 0, 4, 8, 1, 0);
        }
        if (chars[D_800F38A0].unk21 < 3 || BattleGetStatusFlashState(1) != 2 || (g_Pad0Keys & 0x80)) {
            SysMenuDrawDigitsWithoutLeadingZeroes(0xB0, i * 16 + 8, chars[i].baseHp, 4, alive ? 7 : 2);
        }
        if (alive) {
            SysMenuDrawDigitsWithoutLeadingZeroes(
                0xD0, i * 16 + 8, D_801516CC[i] >> 8, 4, (chars[i].baseMp / 4 < D_801516CC[i] >> 8) ? 7 : 6);
        } else {
            SysMenuDrawDigitsWithoutLeadingZeroes(0xD0, i * 16 + 8, D_801516CC[i] >> 8, 4, 2);
        }
        SysMenuSetDrawMode(0, 1, 0x3F, 0);
    }
}

// Draws the command menu: four rows per column, the name of command 0x14
// letter by letter, a blinking name for id 7, and the marker of bit 0x10.
void func_800E2C6C(BattleMenuSlot* slot) {
    u8* str;
    s32 width;
    s32 color;
    s32 x;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    ActiveCharacterData* chars = g_ActiveCharacters;

    if (BattleGetStatusFlashState(5) == 2 || BattleGetStatusFlashState(6) == 2 || BattleGetStatusFlashState(4) == 2 ||
        BattleGetStatusFlashState(7) == 2 || BattleGetStatusFlashState(0x1B) == 2 ||
        BattleGetStatusFlashState(0x1A) == 2) {
        return;
    }
    for (i = 0; i < chars[D_800F38A0].unk21; i++) {
        for (j = 0; j < 4; j++) {
            x = i * 0x2C + 6 + (i ? 8 : 0);
            k = i * 4 + j;
            if (chars[D_800F38A0].commandMenu[k].id == 0xFF) {
                continue;
            }
            color = (chars[D_800F38A0].commandMenu[k].unk4 & 2) ? 0 : 7;
            if (chars[D_800F38A0].commandMenu[k].id == 0x14) {
                str = (u8*)SysKernGetString(5, 0x14, 8);
                for (n = 0; n < 0x20; n++) {
                    if (str[n] == 0xFF) {
                        break;
                    }
                    x = SysMenuDrawSingleLetter(x, j * 12 + 5, ((D_800F1998 >> 1) - n) & 7, str[n]);
                }
                SysMenuSetDrawMode(0, 1, 0x3E, 0);
            } else if (chars[D_800F38A0].commandMenu[k].id == 7) {
                if (D_800F1998 & 0x40) {
                    SysMenuDrawString(i * 0x2C + 6 + (i ? 8 : 0), j * 12 + 5, SysKernGetString(5, 7, 8), color);
                } else {
                    SysMenuDrawString(i * 0x2C + 6 + (i ? 8 : 0), j * 12 + 5, SysKernGetString(5, 8, 8), color);
                }
            } else {
                SysMenuDrawString(i * 0x2C + 6 + (i ? 8 : 0), j * 12 + 5,
                                  SysKernGetString(5, chars[D_800F38A0].commandMenu[k].id, 8), color);
                width = SysGetSingleStringWidth((u8*)SysKernGetString(5, chars[D_800F38A0].commandMenu[k].id, 8));
            }
            if (chars[D_800F38A0].commandMenu[k].unk4 & 0x10) {
                SysMenuDrawTexturedRect(
                    (s16)((i * 0x2C + 6 + (i ? 8 : 0)) + width - 2), (s16)(j * 12 + 7), 0x80, 8, 8, 8, 2, 0);
                SysMenuSetDrawMode(0, 1, 0x3F, 0);
            }
        }
    }
}

void func_800E3088(void) {
    MenuScrollbar scrollbar;
    s16 y;
    MenuTable* table = (MenuTable*)&D_800F90B4[D_800F38A0].widget;
    BattleItemEntry* items = D_801671B8;
    s16 rowOffset;
    s16 count;
    s16 i;
    s32 index;
    s32 disabled;
    s32 color;

    if (D_80166F74 >= 4) {
        scrollbar.visibleRows = 3;
        scrollbar.totalRows = D_80166F74 * 2;
        scrollbar.topRow = table->rowOffset;
        scrollbar.track.x = 0x133;
        scrollbar.track.y = 3;
        scrollbar.track.w = 0xA;
        scrollbar.track.h = 0x32;
        SysMenuDrawScrollbar(&scrollbar);
    }
    y = table->scrollAnimY * 4;
    rowOffset = table->rowOffset;
    count = 3;
    if (y != 0) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        index = rowOffset + i;
        if (D_800F389D == 3 || D_800F389D == 10) {
            disabled = items[index].unk4 & 2;
        } else {
            disabled = items[index].unk4 & 8;
        }
        color = disabled ? 0 : 7;
        if (items[index].id != 0xFFFF) {
            BattleMenuDrawIcon(0x2F, y + 4 + i * 16, items[index].id, 0);
            SysMenuDrawSingleFontLetter(0xB7, y + 8 + i * 16, 0xD5, color);
            SysMenuDrawDigitsWithoutLeadingZeroes(0xBD, y + 8 + i * 16, items[index].count, 2, color);
        }
    }
    SysMenuSetDrawMode(0, 1, 0x3F, 0);
    SysMenuUnkNoop(8);
    for (i = 0; i < count; i++) {
        index = rowOffset + i;
        if (D_800F389D == 3 || D_800F389D == 10) {
            disabled = items[index].unk4 & 2;
        } else {
            disabled = items[index].unk4 & 8;
        }
        color = disabled ? 0 : 7;
        if (items[index].id != 0xFFFF) {
            SysMenuDrawString(0x41, y + 6 + i * 16, SysKernGetString(4, items[index].id, 8), color);
        }
    }
    func_800D9BF4(5);
}

extern u8 D_800F32EF[4];
extern u8 D_800F32F3[5];
extern TILE D_800F5740[2];

void func_800E33A0(void) {
    RECT rect;
    BattleLimitData* limits;
    s16 i;

    if (Savemap.partyID[D_800F38A1] != 0xFF) {
        limits = &g_ActiveCharacters[D_800F38A1].limits;
        SysMenuUnkNoop(8);
        for (i = 0; i < D_80162970; i++) {
            SysMenuDrawString(8, i * 15 + 10, SysKernGetString(3, limits->limitId[i], 8), 7);
        }
        SysMenuDrawTexturedRect(5, 4, 0x38, 0, 0x18, 6, 1, 0);
        SysMenuDrawTexturedRect(0x22, 4, 0xC8, 0x18, 0x1A, 6, 1, 0);
        SysMenuDrawTexturedRect(
            0x3C, 2, D_800F32F3[Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[D_800F38A1]]].limit_level], 0x10,
            8, 8, 1, 0);
        SetTile(&D_800F5740[g_dbIndex]);
        SetSemiTrans(&D_800F5740[g_dbIndex], 1);
        setXY0(&D_800F5740[g_dbIndex], 3, 3);
        setWH(&D_800F5740[g_dbIndex], 0x82, D_800F32EF[D_80162970] - 6);
        setRGB0(&D_800F5740[g_dbIndex], 0x90, 0, 0);
        AddPrim(g_CurrentOT, &D_800F5740[g_dbIndex]);
        rect.x = 0;
        rect.y = 0;
        rect.w = 0x100;
        rect.h = 0x100;
        SysMenuSetDrawMode(0, 1, 0x3F, &rect);
    }
}

// The battle copy calls it with a sixth argument, 0, that the function does
// not read; the prototype in game.h names five.
#define DrawDigits6 ((void (*)())SysMenuDrawDigitsWithoutLeadingZeroes)

void func_800E368C(s32 x, s32 y, s32 type) {
    RECT unused;
    MagicRecord* magics;
    s32 index;

    SysMenuDrawTexturedRect((s16)(x + 3), (s16)y, 0, 0x10, 0x28, 0x10, 1, 0);
    switch (type) {
    case 0:
        magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[0];
        index = D_800F90B4[D_800F38A0].table24.column + D_800F90B4[D_800F38A0].table24.row * 3 +
                D_800F90B4[D_800F38A0].table24.rowOffset * 3;
        if (magics[index].id != 0xFF && magics[index].quadraAttacksLeft != 0) {
            SysMenuSetDrawMode(0, 1, 0x3F, 0);
            SysMenuDrawString(x - 5, y + 0x27, SysKernGetString(5, 0xE, 8), 7);
        }
        break;
    case 1:
        magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[56];
        index = D_800F90B4[D_800F38A0].table36.column + D_800F90B4[D_800F38A0].table36.row +
                D_800F90B4[D_800F38A0].table36.rowOffset;
        break;
    case 2:
        magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[72];
        index = D_800F90B4[D_800F38A0].table48.column + D_800F90B4[D_800F38A0].table48.row * 2 +
                D_800F90B4[D_800F38A0].table48.rowOffset * 2;
        break;
    }
    if (magics[index].id != 0xFF) {
        if (type != 2) {
            if (magics[index].allAttacksLeft != 0) {
                SysMenuSetDrawMode(0, 1, 0x3F, 0);
                SysMenuDrawString(x - 5, y + 0x1C, SysKernGetString(5, 0xF, 8), 7);
                if (magics[index].allAttacksLeft != 0xFF) {
                    DrawDigits6(x + 0x13, y + 0x1E, magics[index].allAttacksLeft, 2, 7, 0);
                } else {
                    SysMenuDrawTexturedRect((s16)(x + 0x13), (s16)(y + 0x1E), 0x90, 0x60, 0x10, 8, 6, 0);
                }
                SysMenuDrawTexturedRect((s16)(x + 0x23), (s16)(y + 0x1E), 0x78, 8, 8, 8, 7, 0);
            }
            if (magics[index].quadraAttacksLeft != 0) {
                if (magics[index].quadraAttacksLeft != 0xFF) {
                    DrawDigits6(x + 0x13, y + 0x2A, magics[index].quadraAttacksLeft, 2, 7, 0);
                } else {
                    SysMenuDrawTexturedRect((s16)(x + 0x13), (s16)(y + 0x2A), 0x90, 0x60, 0x10, 8, 6, 0);
                }
                SysMenuDrawTexturedRect((s16)(x + 0x23), (s16)(y + 0x2A), 0x78, 8, 8, 8, 7, 0);
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x, y + 0x12, magics[index].mpCost, 3, 7);
    }
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 0x19, y + 0x12, g_ActiveCharacters[D_800F38A0].mp, 3, 7);
    SysMenuDrawTexturedRect((s16)(x + 0x15), (s16)(y + 0x12), 0xD8, 0, 4, 8, 1, 0);
}

void func_800E3B64(void) {
    MenuScrollbar scrollbar;
    s16 y;
    s16 first;
    MagicRecord* magics;
    MenuTable* table;
    s16 count;
    s16 i;
    s32 j;

    magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[0];
    table = &D_800F90B4[D_800F38A0].table24;
    scrollbar.visibleRows = 3;
    scrollbar.totalRows = 0x12;
    scrollbar.topRow = table->rowOffset;
    scrollbar.track.x = 0xEE;
    scrollbar.track.y = 3;
    scrollbar.track.w = 0xA;
    scrollbar.track.h = 0x32;
    SysMenuDrawScrollbar(&scrollbar);
    y = table->scrollAnimY * 4;
    first = table->rowOffset * 3;
    SysMenuUnkNoop(4);
    count = 3;
    if (y != 0) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            if (magics[i * 3 + (j + first)].id != 0xFF) {
                SysMenuDrawString(
                    j * 0x4E + 0x15, y + 6 + i * 16, SysKernGetString(0, magics[i * 3 + (j + first)].id, 8),
                    (magics[i * 3 + (j + first)].menuflags & 2) ? 0 : 7);
            }
        }
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            if (magics[i * 3 + (j + first)].id != 0xFF) {
                if (magics[i * 3 + (j + first)].menuflags & 0x10) {
                    SysMenuDrawTexturedRect((s16)(j * 0x4E + 0x49), (s16)(y + 8 + i * 16), 0x80, 8, 8, 8, 2, 0);
                }
            }
        }
    }
    func_800E368C(0x108, 0, 0);
    func_800D9BF4(6);
}

void func_800E3E10(void) {
    MenuScrollbar scrollbar;
    MagicRecord* summons;
    MenuTable* table;
    s32 animY;
    s16 rowOffset;
    s16 y;
    s16 count;
    s16 i;

    summons = &g_ActiveCharacters[D_800F38A0].enabledMagic[56];
    table = &D_800F90B4[D_800F38A0].table36;
    scrollbar.visibleRows = 3;
    scrollbar.totalRows = 0x10;
    scrollbar.topRow = table->rowOffset;
    scrollbar.track.x = 0xEE;
    scrollbar.track.y = 3;
    scrollbar.track.w = 0xA;
    scrollbar.track.h = 0x32;
    SysMenuDrawScrollbar(&scrollbar);
    animY = table->scrollAnimY;
    rowOffset = table->rowOffset;
    SysMenuUnkNoop(9);
    y = animY * 4;
    count = 3;
    if (y != 0) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        if (summons[rowOffset + i].id != 0xFF) {
            SysMenuDrawString(0x38, y + 6 + i * 16, SysKernGetString(1, summons[rowOffset + i].id, 8),
                              (summons[rowOffset + i].menuflags & 2) ? 0 : 7);
        }
    }
    SysMenuSetDrawMode(0, 1, 0x3E, 0);
    func_800E368C(0x108, 0, 1);
    func_800D9BF4(7);
}

void func_800E3FB4(void) {
    MenuScrollbar scrollbar;
    MagicRecord* magics;
    MenuTable* table;
    s16 first;
    s16 y;
    s16 count;
    s16 i;
    s32 j;

    magics = &g_ActiveCharacters[D_800F38A0].enabledMagic[72];
    table = &D_800F90B4[D_800F38A0].table48;
    scrollbar.visibleRows = 3;
    scrollbar.totalRows = 0xC;
    scrollbar.topRow = table->rowOffset;
    scrollbar.track.x = 0xEE;
    scrollbar.track.y = 3;
    scrollbar.track.w = 0xA;
    scrollbar.track.h = 0x32;
    SysMenuDrawScrollbar(&scrollbar);
    y = table->scrollAnimY * 4;
    first = table->rowOffset * 2;
    count = 3;
    if (y != 0) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < 2; j++) {
            if (magics[i * 2 + (j + first)].id != 0xFF) {
                SysMenuDrawString(
                    j * 0x78 + 0x18, y + 6 + i * 16, SysKernGetString(2, magics[i * 2 + (j + first)].id, 8),
                    (magics[i * 2 + (j + first)].menuflags & 2) ? 0 : 7);
            }
        }
    }
    SysMenuSetDrawMode(0, 1, 0x3E, 0);
    func_800E368C(0x108, 0, 2);
    func_800D9BF4(4);
}

void func_800E4180(void) {
    RECT rect;

    SysMenuDrawString(0xA, 6, D_800F32F8, 7);
    SysMenuDrawString(0x20, 0x13, D_800F3314, 5);
    SysMenuDrawString(0x20, 0x1F, D_800F3318, 5);
    SysMenuDrawString(0x20, 0x2B, D_800F3320, 5);
    SysMenuDrawDigitsWithoutLeadingZeroes(0x52, 0x15, D_80151840, 10, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(0x52, 0x21, Savemap.gil - D_80151840, 10, 7);
    SysMenuDrawDigitsWithoutLeadingZeroes(0x52, 0x2D, Savemap.gil, 10, 7);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x100;
    SysMenuSetDrawMode(0, 1, 0x3F, &rect);
    SetSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    g_PolyPtr.sprt->x0 = 3;
    g_PolyPtr.sprt->y0 = 3;
    g_PolyPtr.sprt->u0 = ((D_800F1998 * 2) & 0x3F) + 3;
    g_PolyPtr.sprt->v0 = 3 - (D_800F1998 & 0x1F);
    g_PolyPtr.sprt->w = 0x9E;
    g_PolyPtr.sprt->h = 0x34;
    g_PolyPtr.sprt->clut = GetClut(0x110, 0x1E0);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
    rect.x = 0xC0;
    rect.y = 0x20;
    rect.w = 0x40;
    rect.h = 0x20;
    SysMenuSetDrawMode(0, 1, 0x1F, &rect);
}

// Draws the party names, then by D_8016208C the HP rows (0), the MP rows (1)
// or the cycling status names (2).
void func_800E4394(void) {
    ActiveCharacterData* chars = g_ActiveCharacters;
    MenuHpMpBar bar;
    s16 i;
    s16 present;
    s16 alive;

    SysMenuUnkNoop(6);
    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] != 0xFF) {
            alive = !(g_BattleData.actors[i].D_801636C4 & STATUS_DEATH);
            SysMenuDrawString(
                8, i * 16 + 8, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name, alive ? 7 : 2);
        }
    }
    for (i = 0; i < 3; i++) {
        if (Savemap.partyID[i] == 0xFF) {
            continue;
        }
        present = (1 << i) & g_BattleData.unitPresentMask;
        switch (D_8016208C) {
        case 0:
            if (present) {
                SysMenuDrawDigitsWithoutLeadingZeroes(
                    0x7B, i * 16 + 10, D_801516A4[i] >> 8, 4, chars[i].baseHp / 4 < (D_801516A4[i] >> 8) ? 7 : 6);
            } else {
                SysMenuDrawDigitsWithoutLeadingZeroes(0x7B, i * 16 + 10, D_801516A4[i] >> 8, 4, 2);
            }
            SysMenuDrawTexturedRect(0x97, (s16)(i * 16 + 10), 0xD8, 0, 4, 8, 1, 0);
            SysMenuDrawDigitsWithoutLeadingZeroes(0x9B, i * 16 + 10, chars[i].baseHp, 4, present ? 7 : 2);
            bar.x = 0x7B;
            bar.y = i * 16 + 0x12;
            bar.w = 0x3C;
            bar.h = 1;
            bar.barValue = D_8015174C[i] >> 8;
            bar.fillValue = D_801517C8[i] >> 8;
            bar.max = chars[i].baseHp;
            bar.barMode = D_801031F4[i];
            bar.r = 0;
            bar.g = 0x80;
            bar.b = 0xFF;
            SysMenuDrawHpMpBar(&bar);
            break;
        case 1:
            if (present) {
                SysMenuDrawDigitsWithoutLeadingZeroes(
                    0x7B, i * 16 + 10, D_801516CC[i] >> 8, 4, chars[i].baseMp / 4 < (D_801516CC[i] >> 8) ? 7 : 6);
            } else {
                SysMenuDrawDigitsWithoutLeadingZeroes(0x7B, i * 16 + 10, D_801516CC[i] >> 8, 4, 2);
            }
            SysMenuDrawTexturedRect(0x97, (s16)(i * 16 + 10), 0xD8, 0, 4, 8, 1, 0);
            SysMenuDrawDigitsWithoutLeadingZeroes(0x9B, i * 16 + 10, chars[i].baseMp, 4, present ? 7 : 2);
            bar.x = 0x7B;
            bar.y = i * 16 + 0x12;
            bar.w = 0x3C;
            bar.h = 1;
            bar.barValue = D_8015178C[i] >> 8;
            bar.fillValue = D_8015187C[i] >> 8;
            bar.max = chars[i].baseMp;
            bar.barMode = D_80151688[i];
            bar.r = 0;
            bar.g = 0xFF;
            bar.b = 0x80;
            SysMenuDrawHpMpBar(&bar);
            break;
        case 2:
            D_800F9F28[i] &= 0xFF9CC7FC;
            if (!(D_800F1998 & 0xF) || !(D_800F9F28[i] & (1 << D_800F32E4[i]))) {
                if (D_800F9F28[i] == 0) {
                    break;
                }
                do {
                    D_800F32E4[i] = (D_800F32E4[i] + 1) % 27;
                } while (!(D_800F9F28[i] & (1 << D_800F32E4[i])));
            }
            if (D_800F9F28[i] != 0) {
                SysMenuDrawString(0x66, i * 16 + 8, &D_800F3184[D_800F32E4[i] * 10], 3);
            }
            break;
        }
    }
    SysMenuDrawTexturedRect(6, 3, 0x80, 0x10, 0x1A, 5, 1, 0);
    switch (D_8016208C) {
    case 0:
        SysMenuDrawTexturedRect(0x7F, 3, 0x50, 0, 0x10, 5, 1, 0);
        break;
    case 1:
        SysMenuDrawTexturedRect(0x7F, 3, 0x60, 0, 0x10, 5, 1, 0);
        break;
    case 2:
        SysMenuDrawTexturedRect(0x62, 3, 0x80, 0x18, 0x20, 5, 1, 0);
        break;
    }
}

// The table is read through its own symbol. It is D_800F90B4[0].table22E; with
// the field the compiler derives the table address from the scroll field
// address (`addiu s5,s0,-15`) and the function does not match.
void BattleMenuDrawSlotNameList(void) {
    MenuScrollbar scrollbar; // unused
    Unk80166F78* entries;
    MenuTable* table;
    s32 animY;
    s16 y;
    s16 count;
    s16 i;

    entries = D_80166F78[D_80158CFC];
    animY = D_800F90B4[0].table22E.scrollAnimY;
    SysMenuUnkNoop(9);
    table = &D_800F92E2;
    y = animY * 4;
    count = 3;
    if (y != 0) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        SysMenuDrawString(8, y + 6 + i * 16, SysKernGetString(9, entries[table->rowOffset + i].attackIndex, 8), 7);
    }
    SysMenuSetDrawMode(0, 1, 0x3E, 0);
    func_800D9BF4(0x13);
}
