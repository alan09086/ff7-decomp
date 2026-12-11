//! PSYQ=3.3 CC1=2.6.3 g=false gcoff=false
#include <game.h>
#include "world.h"
#include <libetc.h>
#include <psxsdk/inline_o.h>

#ifdef PLATFORM_PSYZ
// Native only: battle.c defines these two names too, and both overlays link
// into one program there.
#define func_800A71E8 WORLD_func_800A71E8
#define func_800ADC70 WORLD_func_800ADC70
// src/pc/stubs_world.c
extern POLY_GT3 g_WmTerrainPrims[2][WM_TERRAIN_PRIMS];
void NativeWorldInit(void);
void NativeDriveWorldVehicle(s32* exitAction, s32* fieldId);
void NativeDriveWorldVehicleCheck(s32 actual, s32 map);
void NativeTraceWorldControl(s32 enable, s32 reason, s32 last, s32 state); // src/pc/main.c
void NativeTraceWorldScriptControl(s32 actorType, s32 scriptIdx);          // src/pc/main.c
// A native primitive is at most 5/4 of its PS1 size (POLY_F3: 20 bytes, 16 on the PS1). The model
// packets that the PS1 builds from 0x80117000 to the model file at 0x8013A7CC, and from 0x8014FC00 to
// the map buffers at 0x80156000, get native buffers of 5/4 that room. On 2026-10-28 the player's
// packets ran 0x7D0 bytes into the first map buffer, and the next map block read a broken header.
extern u8 g_WmSetModelPackets[(0x8013A7CC - 0x80117000) * 5 / 4];
extern u8 g_WmPcModelPackets[(0x80156000 - 0x8014FC00) * 5 / 4];
extern u8 g_WmPackModelPackets[(0x801BD800 - 0x8016D000) * 5 / 4];
#define WM_SET_MODEL_PACKETS ((s32)g_WmSetModelPackets)
#define WM_PC_MODEL_PACKETS ((s32)g_WmPcModelPackets)
#else
#define WM_SET_MODEL_PACKETS 0x80117000
#define WM_PC_MODEL_PACKETS 0x8014FC00
#endif

static void WmSetActiveEntityDirectionAndRot(s16 arg0);
static void WmGetPosFromPcEntity(VECTOR* arg0);
static void WmGetPos2FromPcEntity(VECTOR* arg0);
static void WmSetPcEntityAsActiveEntity(void);
static void func_800B7820(void);
static s32 func_800BC1AC(void);
static s32 func_800A45F4(void);
static s32 WmGetPcEntityTerrainId(void);
static void func_800AA8D8(s16 arg0, s16 arg1, s16 arg2);
WorldListNode* WmAssignRegionToNode(WorldListNode* node);
static s32 WmGetPcEntityWalkmeshRegion(void);
static void CopyAreaName(s16 arg0);
static void WmSetPcEntityY(s32 arg0);
static void WmSetPcEntityYAndMarkMoved(s32 arg0);
void func_800A12AC(void);
s32 WmFadeIsStopped(void);
void WmWriteSavemap(void);
void WmSyncPartyAndPcModel(void);
void SysMenuShow(s32);
void WmRotateVectorByYAngle(SVECTOR* vec, s16 angle);
void WmQueueBlocksAroundPos(VECTOR* pos);
void func_800A5E28(void);
void WmRequestVisibleChunks(VECTOR* pos, s16 angle);
s32 func_800A63FC(WorldChunkHeader* chunk, s16 chunkX, s16 chunkZ, s16* x, s16* z);
static WorldChunkHeader* AllocChunk(void);
void func_800A6168(VECTOR* pos, s32 angle, s32 visible[5][5]);
void func_800A71E8(VECTOR* prev, VECTOR* pos, VECTOR* next, s16 angle);
void WmMovePcEntityByDistance(s32 distance);
static void WmRestoreEntityPosAndDirFromSavemap(WorldActor* arg0);
s32 func_800ADFC0(void);
static s32 func_800B0800(void);
static void WmCreateShadowPacket(POLY_FT4* prims, RECT* rect);
static s32 func_800B716C(void);
static s32 func_800B7B2C(void);
static s32 func_800B7B3C(void);
static void RegisterChunksForNode(WorldListNode* arg0);
static void WmAbortMapLoading(void);
static void func_800A9064(s16 x, s16 z);
static s32 WmAddMutexPriority(s16 arg0);
static void* WmGetSkyboxOverlayCurrRenderBuffer(void);
static void* WmGetSkyboxOverlayCurrTextureSettingBuffer(void);
void func_800AF1A8(u32 arg0, s32 arg1);
static s16 func_800AF9A0(VECTOR* arg0);
static void WmSetFadeIn(s32 arg0, s32 arg1);
static void WmSetFadeOut(s32 arg0, s32 arg1);
static void WmAbortModelLoading(void);
static s32 WmDialogSetWindowToCloseIfPossible(s16 window);
static void WmDialogSetPosAndSize(s16 window, s16 x, s16 y, s16 width, s16 height);
static s32 WmDialogSetMessageToShow(u8 window, u8 message);
static void WmDialogReset(s16 window);
static void WmDialogPlaySound(void);
static s32 WmDialogInitWindow(s16 window, s16 stringId);
static void WmDialogInscreaseWindow(s16 window);
static void WmDialogStringOutput(s16 window);
static void WmDialogTextScrollByRow(s16 window);
static void WmDialogTextScrollDuringOk(s16 window);
static void WmDialogStartText(s16 window);
static s32 WmDialogDiscreaseWindow(s16 window);
static u16 func_800BAE60(s16 window);
static void WmDialogAddDigitWithoutLeadingSpace(u16 value, u8* dst);
static void WmDialogAddDigitWithLeadingSpace(u16 value, u8* dst);
static void WmDialogAddHexDigitWithoutLeadingSpace(u16 value, u8* dst);
static void WmSetCamMode(s16 arg0);
static s16 WmGetCamMode(void);
static void func_800BCA48(void);
static s32 WmGetDistanceBetweenPoints(VECTOR* arg0, VECTOR* arg1);
static s32 WmGetDistanceToActivePoint(VECTOR* v);
static s32 func_800B785C(void);
static s32 func_800B786C(void);
static void WmDialogSetModeAndPermanency(s16 window, s16 style, s16 preventClose);
void func_800B4244(void);
void WmCalculateBoneMatrixes(void*, MATRIX*, s32, s32);
void WmCalculateModelLighting(void*, u8*);
void WmUpdateModelPacket(FieldModelEntry* model, u8* packet);
s32 WmUpdateModelLighting(FieldModelEntry* model, u8* light);
void WmUpdateModelPacket2(FieldModelEntry* model);
void func_800B5314(WorldActor* actor, s32 type);
void func_800B45DC(WorldActor* actor, s32 moving);
static void func_800AA2B8(void);
static void func_800AA6A4(void);
static void func_800AA6D0(WorldChunkHeader* arg0);
void func_800B3418(s16 x, s16 z);
void func_800BCA78(SVECTOR* vertices, s32 nearDepth);
void func_800BCB2C(void);
void func_800BCBE8(WorldTriangle* tris, WorldTriangle* end, SVECTOR* norms, u32* prims);
void func_800A9E14(VECTOR* pos);
static void SetCurrentTriangle(WorldChunkHeader* arg0, WorldTriangle* arg1);
static void BlendActorFacing(s16 arg0);
static void WmSetPcEntityTerrainData(s16 walkmesh);
void WmUpdateModelByAnimationFrame(FieldModelEntry* model, WorldActor* actor, s16 animId, s16 frame, SVECTOR* rot);
void func_800B39B4(s16 offsetAngle, s16 velocityAngle, s16 effect, s16 gravity);
void WmDialogUpdate(void);
void WmFadeInit(void);
void WmFadeRender(void);
void WmHandleButtons(void);
void WmLoadTxzDataAndInit(s32 arg0);
void WmRenderAll(s16 sync);
void WmScriptInitVariables(WorldScriptData* data);
void WmUiMapCreate(void);
void WmUiMapUpdate(s16 angle);
void WmUpdateLightingFromPoints(VECTOR* pos);
void WmUpdateSkyboxOverlayVertexes(s16 angle);
void func_800A12AC(void);
void WmUpdateWorldState(void);
void func_800A3C74(void);
void WmUpdateStreamingAndCamera(s16 angle, s32 arg1);
void func_800A835C(void);
void func_800AEA48(s16 angle);
void func_800B04AC(void);
void func_800B650C(void);
void WmReadSavemap(s32* arg0, s32* arg1, s32 arg2);
void func_800B0250(void);
void func_800B0334(s32 row);
static void WmInitModelVariablesAndArray(void);
static void func_800B7104(s16 arg0);
void WmInitMusicData(WmDataHeader* file);
void WmLzsDecompress(s32* file, u8* dst);
static void InitWorldState(void);
static void WmAbortMapLoadingWrapper(void);
static void func_800A886C(s32 arg0);
static void func_800A8A88(void);
static s32 WmGetPcEntityOriginalY(void);
static void WmSetPcEntityY(s32 arg0);
static void func_800AA238(void);
static void WmPrepareEntities(void);
static void func_800AB570(void);
static void WmScriptRunAll(void);
static void UpdateSurfaceEffect(void);
static void func_800AF0B0(void);
static void func_800B104C(void);
static void UpdateWorldMode(void);
static void InitEffectPool(void);
static void WmUpdateEffects(void);
static void func_800B63E0(s32 arg0);
static void WmPlayCurrentMusicTrack(void);
static s32 WmGetCurrentMusicTrack(void);
static void WmSetMusicVolume(u32 arg0);
static void func_800B6E78(void);
static void func_800B715C(s32 arg0);
static s32 func_800B717C(void);
static s32 func_800B7218(void);
static void GetSavedParams(s32* arg0, s32* arg1, s32* arg2);
static void func_800B76A8(void);
static void func_800B7C1C(void);
static void func_800B7C6C(s32 arg0);
static void func_800B832C(void);
static void WmDialogsInit(FieldScriptHeader* fieldScripts);
static void func_800BB8B0(void);
static void func_800BBD20(s32 arg0);
static s32 WmScriptIsAnyScriptRuns(void);
void func_800ADC70(void);
void WmInitOverlayTexturePrims(void);
void WmUpdateZolom(void);
void WmUpdateAmbientSoundTimers(void);
static s32 func_800A9878(void);
static s32 func_800A82F0(void);
static s32 WmIsPcEntityModelInMask(s32 arg0);

extern s32 D_800BD13C;
extern u8 D_800BE5E8[];
extern s32 D_800E55F8;
extern s32 D_800E5640;
extern s32 D_800E567C;

const char str_800A0000[] = "NEW  ";
static const char D_800A0008[] = "OLD  ";
static const char D_800A0010[] = "JUMP ";
static const char D_800A0018[] = "FROM ";
static const char D_800A0020[] = "SCR-H";

static void func_800A0B40(s32 arg) {}

void WmSetRenderBuffers(void) {
    s32 flip;
    u32* buf;

    flip = D_800D05E8 == 0;
    D_800D05E8 = flip;
    D_800BD130 = D_800C84F4[flip].ot;
    buf = (u32*)D_800C84F4[flip].gt3;
    D_800D05E4 = &D_800C84F4[flip];
    D_800D05DC = buf;
    D_800D05E0 = buf;
    D_800C752C = D_800D05E8;
}

static s32 WmGetCurrRenderBufferId(void) { return D_800D05E8; }

static u32* AllocPrims(s32 arg0) {
    u32* cur;
    u32* next;
    u32* ret;

    cur = D_800D05E0;
    next = (u32*)((arg0 * sizeof(POLY_GT3)) + (s32)cur);
    if (next < (u32*)((u8*)D_800D05DC + WM_TERRAIN_PRIMS * sizeof(POLY_GT3))) {
        D_800D05E0 = next;
        ret = cur;
    } else {
        func_800A0B40(1);
    }
    return ret;
}

void WmLoadTxzFile(s32 sector, s32 size, u_long* dst, s32 compressed) {
    int (*load)(int, size_t, u_long*, void (*)());
    s32 i;

    while (1) {
        load = SystemLoadFileBySector;
        if (compressed) {
            load = SysCdromStartLoadLzs;
        }
        if (load(sector, size, dst, NULL) != 0) {
            i = 10000;
        } else {
            for (i = 0; i < 10000; i++) {
                if (SystemCdromReadChain() == 0) {
                    break;
                }
                VSync(0);
            }
        }
        if (i < 10000) {
            break;
        }
        SysCdromInit();
    }
}

static void func_800A0D1C(void) { D_800E55EC = 0; }

void WmLoadTxzDataAndInit(s32 arg0) {
    s16 mapId = arg0;
    RECT rect;
    WmDataHeader* file;
    u32* src;
    u32* end;
    u32* dst;
    s32 i;

#ifdef PLATFORM_PSYZ
    // A native POLY_GT3 is 4 bytes larger: the two buffers are native storage (src/pc/stubs_world.c)
    D_800C84F4[0].gt3 = g_WmTerrainPrims[0];
    D_800C84F4[1].gt3 = g_WmTerrainPrims[1];
#else
    D_800C84F4[0].gt3 = (POLY_GT3*)0x801BD800;
    D_800C84F4[1].gt3 = (POLY_GT3*)0x801DE000;
#endif
    SetDefDrawEnv(&D_800C84F4[0].draw, 0, 8, 320, 224);
    SetDefDrawEnv(&D_800C84F4[1].draw, 0, 240, 320, 224);
    D_800C84F4[1].draw.isbg = 1;
    D_800C84F4[0].draw.isbg = 1;
    D_800C84F4[0].draw.r0 = 0;
    D_800C84F4[0].draw.g0 = 0;
    D_800C84F4[0].draw.b0 = 0;
    D_800C84F4[1].draw.r0 = 0;
    D_800C84F4[1].draw.g0 = 0;
    D_800C84F4[1].draw.b0 = 0;
    SetDefDispEnv(&D_800C84F4[0].disp, 0, 240, 320, 224);
    SetDefDispEnv(&D_800C84F4[1].disp, 0, 8, 320, 224);
    D_800C84F4[1].disp.screen.y = 8;
    D_800C84F4[0].disp.screen.y = 8;
    D_800C84F4[1].disp.screen.h = 224;
    D_800C84F4[0].disp.screen.h = 224;
    if (mapId >= 11) {
        D_800E567C = 0;
    }
    if (D_800E567C) {
        WmLzsDecompress((s32*)D_800E567C, (u8*)0x80117000);
        WmLoadTxzFile(*&D_800C744C[mapId].loc, *&D_800C744C[mapId].len, (u_long*)0x80190000, 1);
        while (D_80095DD4) {
            WAIT_VSYNC_CALLBACK();
        }
        for (src = (u32*)0x80117000; *src; src += *src >> 2) {
            LoadImage((RECT*)(src + 1), src + 3);
        }
        file = (WmDataHeader*)0x80190004;
        D_800E567C = 0;
        DrawSync(0);
        src = (u32*)file + (file->resumeData >> 2);
        end = src + (file->textures >> 2);
        for (dst = (u32*)0x8013A800; src < end;) {
            *dst++ = *src++;
        }
    } else {
        WmLoadTxzFile(*&D_800C73E4[mapId].loc, *&D_800C73E4[mapId].len, (u_long*)0x8013A7CC, 1);
        while (D_80095DD4) {
            WAIT_VSYNC_CALLBACK();
        }
        file = (WmDataHeader*)0x8013A7D0;
    }
    src = (u32*)file + (file->unk8 >> 2);
    for (i = 0; src < (u32*)file + (file->unk8 >> 2) + 0x200; i++) {
        D_800BD148[i] = *src++;
    }
    src = (u32*)file + ((file->unk8 >> 2) + 0x200);
    while (*src) {
        LoadImage((RECT*)(src + 1), src + 3);
        src += *src >> 2;
    }
    i = 0;
    src = (u32*)file + (file->unkC >> 2);
    do {
        D_800D75EC[i] = *src++;
        i++;
    } while (i < 0x3800);
    if (D_800E5634 >= 2) {
        D_800D75EC[0] = 0;
    }
    i = 0;
    src = (u32*)file + (file->scripts >> 2);
    do {
        ((u32*)&D_800D05EC)[i] = *src++;
        i++;
    } while (i < 0x1C00);
    WmInitMusicData(file);
    WmInitModelVariablesAndArray();
    func_800B7104(mapId);
    WmLoadTexturesToVram((WorldTextureBlock*)((u32*)file + (file->textures >> 2)));
    setRECT(&rect, 0, 0, 320, 480);
    ClearImage(&rect, 0, 0, 0);
    if (D_800E5634 == 2) {
        func_800B0250();
        for (i = 1; i < 16; i++) {
            func_800B0334(i);
            DrawSync(0);
        }
    }
    D_8011650C = 2;
    D_800E55FC = 1;
    D_800E564C = 160;
    D_800E55F0 = 160;
    D_800E5610 = 1500;
    D_800E5614 = 10000;
    D_800E5600 = 0;
    D_800E55F4 = 0;
    D_800E55F8 = 0;
    D_800E5628 = 0;
    D_800E563C = 0;
    D_800E5658 = 0;
    D_800E565C = 0;
    D_800E5660 = 0;
    D_800E5654 = 0;
    D_800E5604 = 0;
    D_800E560C = 0;
    D_800E5608 = 0;
    D_80116508 = 0;
    D_800E5664 = 0;
    D_800BD144 = 0;
    D_800E5624 = 0;
    D_800E5620 = 0;
    D_800E561C = 0;
    D_800E5668 = 0;
    D_800E5670 = 0;
    D_800E5674 = 0;
    D_800E5678 = 5000;
    D_800E5630 = 0;
    D_800D05E8 = 0;
    D_800E5618 = 0;
}

extern DR_MODE D_800E5680[2];
static void WmCreateSkyboxOverlayRenderBuffers(void);

// Tags every terrain primitive of both render buffers as POLY_GT3
void func_800A12AC(void) {
    POLY_GT3* prim;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0xD00; j++) {
            prim = &D_800C84F4[i].gt3[j];
            setPolyGT3(prim);
        }
        SetDrawMode(&D_800E5680[i], 0, 1, 0, NULL);
    }
    WmCreateSkyboxOverlayRenderBuffers();
}

static void WmPrepareForRender(void) {
    s32 temp_s0;
    s32 var_a0;
    s32 var_a1;

    WmSetRenderBuffers();
    SetGeomScreen(D_800C65EC);
    if (D_800E5630 != 0) {
        var_a0 = (func_800ADFC0() >> 6) + 0x9E;
        var_a1 = (func_800ADFC0() >> 6) - 2;
        SetGeomOffset(var_a0, var_a1 + D_800E55F0);
    } else {
        SetGeomOffset(0xA0, D_800E55F0);
    }
    D_800C752D = 0xC;
    D_800C7530 = D_800BD130;
    ClearOTagR(D_800BD130, 0x1000);
}

// One entry of the animated texture table that follows the count word in D_800D75EC.
typedef struct {
    u32 offset;
    u16 frameSize;
    u8 frameCount;
    u8 frameDuration;
} WorldTextureAnimation;

void WmRenderAll(s16 sync) {
    WorldTextureAnimation* animation;
    u32* image;
    u32 i;
    s32 otIndex;

    addPrim(&D_800BD130[0x9C4], &D_800E5680[WmGetCurrRenderBufferId()]);
    otIndex = 0x9C4;
    if (D_800E55F4 != 0) {
        addPrim(&D_800BD130[0x9C4], WmGetSkyboxOverlayCurrRenderBuffer());
        addPrim(&D_800BD130[0x9C4], WmGetSkyboxOverlayCurrTextureSettingBuffer());
    }
    VSync(1);
    animation = (WorldTextureAnimation*)&D_800D75EC[1];
    for (i = 0; i < D_800D75EC[0]; i++) {
        image = D_800D75EC + (animation->offset >> 2) +
                (animation->frameSize >> 2) * ((VSync(-1) / animation->frameDuration) % animation->frameCount);
        animation++;
        LoadImage((RECT*)(image + 1), (u_long*)(image + 3));
    }
    DrawSync(0);
    VSync(sync - (sync == 1));
    ResetGraph(1);
    PutDrawEnv(&D_800D05E4->draw);
    PutDispEnv(&D_800D05E4->disp);
    DrawOTag(&D_800BD130[otIndex]);
}

static void WmSetShaking(s32 arg0) { D_800E5630 = arg0; }

// OT slot the cloud layer is sorted into, or NULL while it is hidden
static OT_TYPE* func_800A16E0(void) {
    if (D_800E55F4 == 0) {
        return NULL;
    }
    return &D_800BD130[0x9C4];
}

// Says whether a model type may enter a terrain type. Each model has a bit mask over the 32 terrain types, and
// some depend on the map (func_800BC1AC) and on a player who stands on terrain 13 or 14 in that model.
extern s32 D_800C6614[]; // terrain masks of model 19, by func_800A45F4

s32 WmIsTerrainPassableByModel(s32 terrain, u8 modelType) {
    s32 open;
    s32 riding;

    open = (terrain & 0xE0) != 0xE0;
    riding = 0;
    if ((WmGetPcEntityTerrainId() == 13 || WmGetPcEntityTerrainId() == 14) && WmGetModelIdFromPcEntity() == modelType) {
        riding = 1;
    }
    switch (modelType) {
    case 0:
    case 1:
    case 2:
        return ((riding ? 0x20006000 : 0x721B6F83) >> (terrain & 0x1F)) & 1;
    case 4:
        if (func_800BC1AC() == 2) {
            s32 result = 0;

            if ((((riding ? 0x20006000 : 0x321B6F83) >> (terrain & 0x1F)) & 1) && open) {
                result = 1;
            }
            return result;
        }
        return ((riding ? 0x20006000 : 0x321B6F83) >> (terrain & 0x1F)) & 1;
    case 19:
        if (func_800BC1AC() == 2) {
            s32 result = 0;

            if ((((riding ? 0x20006000 : 0x321B6F83) >> (terrain & 0x1F)) & 1) && open) {
                result = 1;
            }
            return result;
        }
        return ((!riding ? D_800C6614[func_800A45F4()] : 0x20006000) >> (terrain & 0x1F)) & 1;
    case 3:
        if (func_800BC1AC() == 2) {
            s32 result = 0;

            if ((0x021B6F83 >> (terrain & 0x1F)) & 1) {
                result = open != 0;
            }
            return result;
        }
        if (D_800E5658 < 0) {
            return (terrain & 0x1F) == 0;
        }
        break;
    case 5:
        if (WmIsPcEntityPosNeedRecalculation()) {
            if (func_800BC1AC() == 2) {
                return (0x70 >> (terrain & 0x1F)) & 1;
            }
            if (D_800E5658 < 0) {
                return (0x70 >> (terrain & 0x1F)) & 1;
            }
            break;
        }
        if (func_800BC1AC() == 2) {
            return (0x20800 >> (terrain & 0x1F)) & 1;
        }
        return (0x70 >> (terrain & 0x1F)) & 1;
    case 6:
        if (func_800BC1AC() == 2) {
            s32 result = 0;

            if ((0x021B6F83 >> (terrain & 0x1F)) & 1) {
                result = open != 0;
            }
            return result;
        }
        return (0x331B6F13 >> (terrain & 0x1F)) & 1;
    case 13:
        if (func_800BC1AC() == 2) {
            s32 result = 0;

            if ((0x021B6F83 >> (terrain & 0x1F)) & 1) {
                result = open != 0;
            }
            return result;
        }
        return (0x04048008 >> (terrain & 0x1F)) & 1;
    case 8:
        return (0x04040008 >> (terrain & 0x1F)) & 1;
    case 100:
        return (terrain & 0x1F) == 7;
    }
    return 1;
}

s32 func_800BCECC(WorldTriangle* tri, SVECTOR* point, s32* height);

// Finds the triangle of the chunk under a point: first among the stored triangles of the caller, then among
// all triangles of the chunk, where the one closest in height wins. Returns whether the model may stand on it.
s32 func_800A19FC(WorldChunkHeader* chunk, SVECTOR* pos, WorldStoredTriangle* stored, s16* height,
                  WorldTriangle** outTri, s16* outTerrain, u8 modelType) {
    SVECTOR* point = (SVECTOR*)0x1F8003F8;
    s32 y;
    WorldStoredTriangle* it;
    WorldTriangle* tri;
    WorldTriangle* bestTri;
    s32 found;
    s32 best;
    s32 bestY;
    s32 distance;
    s32 terrain;
    s32 current;
    s32 oldY;

    found = 0;
    *point = *pos;
    best = 0x7FFFFFFF;
    oldY = *height;
    bestTri = NULL;
    if (stored != NULL) {
        for (it = stored; it < &stored[6]; it++) {
            if (found > 0) {
                break;
            }
            // Compare both 16-bit chunk coordinates as one word.
            if (it->tri != NULL && *(s32*)&it->x == *(s32*)&chunk->x && func_800BCECC(it->tri, point, &y)) {
                found = -1;
                bestY = y;
                terrain = it->tri->walkabilityAndScript | (((u8*)it->tri)[0xB] << 8);
                if (WmIsTerrainPassableByModel(terrain, modelType)) {
                    bestTri = it->tri;
                    found = 1;
                }
            }
        }
    }
    if (found == 0) {
        for (tri = chunk->tris; tri < &chunk->tris[chunk->numTris]; tri++) {
            if (func_800BCECC(tri, point, &y)) {
                current = tri->walkabilityAndScript | (((u8*)tri)[0xB] << 8);
                if (modelType != 3 && modelType != 5 && D_800E5634 != 2) {
                    distance = ABS(y - oldY);
                } else {
                    distance = y;
                }
                if (distance < best) {
                    found++;
                    bestTri = tri;
                    bestY = y;
                    terrain = current;
                    best = distance;
                }
            }
        }
        if (found != 0) {
            if (stored != NULL && bestTri != NULL) {
                for (it = &stored[4]; it >= stored; it--) {
                    it[1] = it[0];
                }
                stored[0].tri = bestTri;
                stored[0].x = chunk->x;
                stored[0].z = chunk->z;
            }
            if (!WmIsTerrainPassableByModel(terrain, modelType)) {
                bestTri = NULL;
                found = 0;
            }
        }
    }
    if (outTerrain != NULL) {
        *outTerrain = terrain;
    }
    if (height != NULL) {
        *height = bestY;
    }
    if (outTri != NULL) {
        *outTri = bestTri;
    }
    return found > 0;
}

static s32 func_800A1D04(void) { return D_800E5648; }

static s32 WmGetRealCamRot(void) { return D_800E560C & 0xFFF; }

static void WmSetDesiredCamRot(s32 arg0) { D_800E5608 = arg0 & 0xFFF; }

static void WmSetCamRot(s32 arg0) { D_800E560C = D_800E5608 = arg0 & 0xFFF; }

static void func_800A1D54(s32 arg0) {
    D_800E5618 = arg0;
    if (arg0 == 1) {
        D_800E5638 = D_800C6638[D_800E5648];
        D_800E563C = D_800C6628[D_800E5648];
    }
}

static s32 func_800A1DB0(void) { return D_800E5618; }

static s32 func_800A1DC0(void) { return D_800E5654; }

static void func_800A1DD0(s32 arg0) { D_800E5654 = arg0; }

static s32 WmGetWmId(void) { return D_800E5634; }

void WmCalcViewMatrix(s16 rotY) {
    SVECTOR rot;
    VECTOR trans;
    VECTOR out;
    MATRIX m;
    MATRIX tilt;
    s32 value;

    rot.vx = WmUpdateCameraTransition();
    rot.vz = 0;
    rot.vy = 0;
    RotMatrix(&rot, &m);
    trans.vz = 0;
    trans.vy = 0;
    trans.vx = 0;
    TransMatrix(&m, &trans);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = D_800E5614;
    RotTrans(&rot, &out, &value);
    trans.vx = 0;
    trans.vy = 0;
    value = out.vy * 16 - D_80116508;
    trans.vz = D_800E5614;
    TransMatrix(&D_800E56B8, &trans);
    value = (value * 256) / (out.vz * 16);
    if (value < 0) {
        value = 0;
    } else if (value >= 512) {
        value = 511;
    }
    D_800E56D8 = rot.vx = D_800BE1E8[value] + 0x800;
    rot.vy = rotY;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = D_800E5654;
    RotMatrix(&rot, &tilt);
    MulMatrix0(&tilt, &m, &D_800E5698);
}

static void WmSetTranslationVectorInScreenSpace(SVECTOR* arg0) {
    MATRIX m;
    SVECTOR v;
    VECTOR out;
    int flag;

    v = *arg0;
    v.vy = -D_80116508;
    SetRotMatrix(&D_800E5698);
    SetTransMatrix(&D_800E56B8);
    RotTrans(&v, &out, &flag);
    TransMatrix(&m, &out);
    SetTransMatrix(&m);
}

static void WmApplyViewMatrix(void) {
    SetRotMatrix(&D_800E5698);
    SetTransMatrix(&D_800E56B8);
}

static s16 func_800A2078(void) { return D_800E56D8; }

static void WmSetCamView(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_800E5648;
    D_800E5648 = arg0;
    D_800E5650 = temp_v0;
    if (arg0 < 2U && D_800E5634 != 3) {
        D_800E5608 = 0;
    }
    D_800E564C = D_800E5648 == 0 ? 0x78 : 0xA0;
    D_800E5604 = -(D_800E5648 != 3) & 0x78;
}

static void func_800A2108(s32 arg0, s32 arg1) {
    VECTOR sp10;
    s32 var_a1;

#ifdef PLATFORM_PSYZ
    NativeTraceWorldControl(arg0, arg1, D_800E5600, D_800E566C);
#endif
    if (arg0 != 0) {
        if (arg1 == D_800E5600 || D_800E5600 == 6) {
            D_800E55FC = 1;
            WmGetPosFromPcEntity(&sp10);
            func_800A6994(&sp10, arg1 != 3 || D_800E5600 == 6);
        }
    } else {
        D_800E55FC = 0;
        D_800E5600 = arg1;
    }
}

static s32 func_800A21A4(void) { return D_800E55FC; }

static s32 WmSnowUpdate(s32 arg0, s32 arg1);
static void WmSetActiveEntityDirection(s16 arg0);
static void WmAddToActiveEntityY(s32 arg0);
static s32 func_800A984C(void);
static void func_800B65A4(u32 arg0, s32 arg1);
static void WmSubmarineFloatToPlanet(void);
static void WmSubmarineSubmergeUnderwater(void);
static void func_800B37E0(s32* arg0, s32* arg1);
static void WmMoveActiveEntity(s32 arg0, s32 arg1);
static WorldActor* func_800AA640(void);
static s32 func_800A9240(void);
extern s32 D_800C84C4;
extern u32 D_800C84C8;
extern s16 D_800C84CC;
extern s16 D_800C84D0;

void WmHandleButtons(void) {
    MATRIX m;
    SVECTOR move;
    SVECTOR rot;
    VECTOR out;
    VECTOR pos;
    long flag;
    s32 dx;
    s32 dz;
    u32 pad;
    s32 modelId;
    s32 speed;
    s32 flying;
    s32 turn;
    s32 climb;
    s32 n;
    s32 shoulder;
    s32 decrease;
    s32 increase;
    s32 step;
    s32 shift;
    s32 swing;
    s32 dir;
    s32 banking;

    dz = 0;
    dx = 0;
    WmSetPcEntityAsActiveEntity();
    modelId = WmGetModelIdFromPcEntity();
    if (D_800E55FC) {
        if (D_800E5628 <= 0 && func_800A82F0()) {
            pad = InputReadPads();
            if (D_800E5648 != 2 && D_800E5648 != 3 && D_800E5634 != 3 && (pad & 0xC)) {
                WmSetCamView(2);
            }
            if (modelId == 5 && (pad & 0x40)) {
                pad &= ~0xF000;
            }
            if (WmIsPcEntityModelInMask(0x2000) && D_800E5648 == 2 && D_800E5634 != 2 && (pad & 0x20)) {
                pad &= ~0x4000;
            }
            if (func_800A9240()) {
                speed = D_8011650C * 60;
            } else {
                switch (modelId) {
                case 3:
                    speed = D_8011650C * 120;
                    break;
                case 5:
                    speed = D_8011650C * 60;
                    break;
                case 6:
                    speed = D_8011650C * 45;
                    break;
                default:
                    speed = D_8011650C * 30;
                    break;
                }
            }
            if ((((pad & 1) && !(D_800C84C8 & 1)) || ((pad & 2) && !(D_800C84C8 & 2))) && D_800E5648 != 3 &&
                D_800E563C == 0 && D_800E5634 != 2 && D_800E5634 != 3) {
                WmSetCamView((D_800E5648 == 0) * 2);
                D_800E564C = D_800E5648 == 0 ? 120 : 160;
            }
            if (WmIsPcEntityModelInMask(0x2000) && D_800E5648 == 2 && D_800E5634 != 2 && (pad & 0x20)) {
                pad |= 0x1000;
            }
            D_800C84CC = -1;
            if (pad & 0x8000) {
                dx = -speed;
                D_800C84CC = -0x400;
            }
            if (pad & 0x2000) {
                dx = speed;
                D_800C84CC = 0x400;
            }
            if (pad & 0x1000) {
                if (D_800C84CC == -1) {
                    dz = -speed;
                    D_800C84CC = 0x800;
                } else {
                    dz = -(speed * 3) >> 2;
                    D_800C84CC += D_800C84CC >> 1;
                    dx = dx * 3 >> 2;
                }
            }
            if (pad & 0x4000) {
                if (D_800C84CC == -1) {
                    dz = speed;
                    D_800C84CC = 0;
                } else {
                    dz = speed * 3 >> 2;
                    D_800C84CC -= D_800C84CC >> 1;
                    dx = dx * 3 >> 2;
                }
            }
            flying = 0;
            if (D_800E5648 == 2 || D_800E5648 == 3 || D_800E5634 == 3) {
                flying = D_800E5648 == 3 && (pad & 0x80);
                if (D_800E5634 == 3) {
                    D_800E5608 += WmSnowUpdate(pad & 0xF000, (pad & 0x20) && !(D_800C84C8 & 0x20));
                } else if (!flying) {
                    shoulder = (pad & 4) != 0;
                    n = (D_800E5648 == 2 && D_800E5634 != 2 && (pad & 0x4000)) ? pad >> 13 : pad >> 15;
                    n &= 1;
                    n += shoulder;
                    if (n) {
                        decrease = (D_8011650C << 3) * n;
                        shift = D_800E5634 == 2 && !(pad & 4);
                        if (pad & 0x5000) {
                            D_800E5608 -= decrease >> shift;
                        } else {
                            D_800E5608 -= (decrease * 2) >> shift;
                        }
                    }
                    shoulder = (pad & 8) != 0;
                    n = (D_800E5648 == 2 && D_800E5634 != 2 && (pad & 0x4000)) ? pad >> 15 : pad >> 13;
                    n &= 1;
                    n += shoulder;
                    if (n) {
                        increase = (D_8011650C << 3) * n;
                        shift = D_800E5634 == 2 && !(pad & 8);
                        if (pad & 0x5000) {
                            D_800E5608 += increase >> shift;
                        } else {
                            D_800E5608 += (increase * 2) >> shift;
                        }
                    }
                }
                if (D_800E5608 < 0) {
                    D_800E5608 += 0x1000;
                } else if (D_800E5608 >= 0x1000) {
                    D_800E5608 -= 0x1000;
                }
                turn = 0;
                if (pad & 0x8000) {
                    turn = 0x80;
                } else if (pad & 0x2000) {
                    turn = -0x80;
                }
                if (D_800E5648 == 3 || D_800E5634 == 2) {
                    // NOLINTBEGIN(readability-avoid-nested-conditional-operator): only the nested ternary matches
                    swing = (flying ? (pad & 0xF000) : (pad & 0x20)) ? speed : 0;
                    // NOLINTEND(readability-avoid-nested-conditional-operator)
                    D_800C84D0 = D_800E5634 == 2 ? swing : (u32)(D_800C84D0 * 3 + swing) >> 2;
                    if (flying) {
                        if (pad & 0x8000) {
                            dx = -D_800C84D0;
                        } else if (pad & 0x2000) {
                            dx = D_800C84D0;
                        } else {
                            dx = 0;
                        }
                        if (pad & 0x1000) {
                            dz = -D_800C84D0;
                        } else if (pad & 0x4000) {
                            dz = D_800C84D0;
                        } else {
                            dz = 0;
                        }
                    } else {
                        dx = 0;
                        dz = -D_800C84D0;
                    }
                    if (!(pad & 0x20)) {
                        turn = 0;
                    }
                } else if (D_800C84CC != -1) {
                    WmSetActiveEntityDirection(D_800C84CC - D_800E5608);
                }
                move.vy = 0;
                rot.vx = rot.vz = 0;
                move.vx = dx;
                move.vz = dz;
                rot.vy = -D_800E5608;
                RotMatrix(&rot, &m);
                pos.vx = pos.vy = pos.vz = 0;
                TransMatrix(&m, &pos);
                SetRotMatrix(&m);
                SetTransMatrix(&m);
                RotTrans(&move, &out, &flag);
                dx = out.vx;
                dz = out.vz;
                climb = 0;
                if (D_800E5648 == 3 && !flying) {
                    WmGetPosFromPcEntity(&pos);
                    if (((pad & 0x1000) && pos.vy > 500 && D_800E55F8 != 0 && WmGetPcEntityTerrainId() != 27) ||
                        pos.vy > D_800E5640) {
                        climb = 10;
                        WmAddToActiveEntityY(-(D_8011650C * 50));
                    } else if ((pad & 0x4000) && pos.vy < D_800E5640 - D_8011650C * 50) {
                        WmAddToActiveEntityY(D_8011650C * 50);
                        climb = -10;
                    }
                }
                if (D_800E5634 == 2) {
                    WmGetPosFromPcEntity(&pos);
                    if ((pad & 0x1000) && pos.vy > -5000 && D_800E55F8 != 0) {
                        climb = 10;
                        WmAddToActiveEntityY(-(D_8011650C * 30));
                    }
                    if ((pad & 0x4000) && pos.vy < -3000) {
                        climb = -10;
                        WmAddToActiveEntityY(D_8011650C * 30);
                    }
                }
                if (D_800E5648 == 3) {
                    banking = (func_800A984C() && ABS(D_800E5654) >= 16) || turn != 0;
                    // The two locals of the turn steps change roles here: shift holds the doubled flag and
                    // step the smoothing shift (the register allocation of the target shows it).
                    shift = banking * 2;
                    if (D_8011650C == 1) {
                        step = (shift | 1) + 3;
                    } else {
                        step = shift + 3;
                    }
                    D_800C84C4 = (D_800C84C4 * 3 + climb) >> 2;
                    D_800E5654 = (((1 << step) - 1) * D_800E5654 + turn + (1 << (step - 1))) >> step;
                    func_800AA8D8(D_800C84C4 + 4, D_800E5654 << 2, -D_800E5654 << 1);
                }
                if (turn == 0 && ABS(D_800E5654) < 5) {
                    D_800E5654 = 0;
                }
                if (D_800E5634 != 3) {
                    if (D_800C84CC != -1) {
                        D_800C84CC += 0x800;
                        if (D_800C84CC > 0x800) {
                            D_800C84CC -= 0x1000;
                        }
                        if (!(pad & 0x4000)) {
                            D_800C84CC >>= 1;
                        }
                        D_800E5668 = D_800C84CC;
                    } else {
                        D_800C84CC = D_800E5668;
                    }
                    dir = 0x800 - D_800E5608;
                    if (D_800E5648 == 2 && D_800E5634 != 2) {
                        dir += D_800C84CC;
                    }
                    WmSetActiveEntityDirection(dir);
                }
            } else {
                D_800E5654 >>= 1;
                if (D_800C84CC != -1) {
                    WmSetActiveEntityDirection(D_800C84CC);
                }
            }
            if (modelId == 6) {
                if (pad & 0xF000) {
                    if (!(D_800C84C8 & 0xF000)) {
                        func_800B65A4(8, 0x20);
                    }
                } else if (D_800C84C8 & 0xF000) {
                    func_800B65A4(8, 0);
                }
            }
            if (WmIsPcEntityModelInMask(0x2000) && (pad & 0x40) && !(D_800C84C8 & 0x40)) {
                if (D_800E5634 == 2 && WmGetPcEntityTerrainId() == 3) {
                    WmSubmarineFloatToPlanet();
                } else if (WmGetPcEntityTerrainId() == 3) {
                    WmSubmarineSubmergeUnderwater();
                }
            }
            if (((pad & 0x800) && !(D_800C84C8 & 0x800)) || ((pad & 0x100) && !(D_800C84C8 & 0x100))) {
                if (D_800E5634 == 0) {
                    WmSetCamMode((WmGetCamMode() + 1) % 3);
                } else {
                    WmSetCamMode((WmGetCamMode() == 0) * 2);
                }
            }
            if ((pad & 0x10) && !(D_800C84C8 & 0x10) && D_800E566C == 1) {
                if (modelId == 3) {
                    func_800ABA18(6);
                } else if (WmIsPcEntityModelInMask(0x47) && WmGetPcEntityTerrainId() != 14) {
                    WmSetFadeOut(0x10, 1);
                    func_800A2108(0, 1);
                    D_800E566C = 2;
                }
            }
            if (pad & 0xA00C) {
                func_800ADFC0();
            }
            D_800C84C8 = pad;
            if (WmGetPcEntityTerrainId() == 14) {
                func_800B37E0(&dx, &dz);
            }
            if (modelId == 5) {
                ToggleAmbientSound((dx | dz) ? 0x1ED : -0x1ED);
            }
            WmMoveActiveEntity(dx, dz);
            func_800AA640();
        }
    }
    if (!D_800E55FC && WmGetPcEntityTerrainId() == 14) {
        func_800B37E0(&dx, &dz);
        WmMoveActiveEntity(dx, dz);
        func_800AA640();
    }
    if (D_800E5648 != 3) {
        D_800E55F0 = (D_800E55F0 * 3 + D_800E564C) >> 2;
    }
    if (D_800E560C < D_800E5608 - 0x800) {
        D_800E560C += 0x1000;
    } else if (D_800E560C > D_800E5608 + 0x800) {
        D_800E560C -= 0x1000;
    }
    if (D_8011650C == 1) {
        D_800E560C = (D_800E560C * 31 + D_800E5608) >> 5;
    } else {
        D_800E560C = (D_800E560C * 15 + D_800E5608) >> 4;
    }
}

void func_800A31C0(s16 arg0) { D_800E5668 = arg0 - 0x800 + D_800E5608; }

static s32 func_800A31E8(void) { return !D_800E5628; }

static void UpdateFogRanges(void) {
    s32 level;

    if (D_800E5650 == 0) {
        level = 120 - ((D_800E5660 * 30) >> 8);
    } else {
        level = 160 - ((D_800E5660 * 70) >> 8);
    }
    D_800E55F0 = level;
    D_800C65EC = 400 - ((D_800E5660 * 200) >> 8);
    D_800E5614 = 10000 - ((D_800E5660 * 6000) >> 8);
    D_800E5678 = 5000 - ((D_800E5660 * 2500) >> 8);
}

static s32 func_800A32F4(void) { return D_800E5678; }

s16 WmUpdateCameraTransition(void) {
    VECTOR pos;
    VECTOR pos2;
    s32 step;
    s32 rate;
    s32 y;
    s32 target;
    s32 camView;
    s32 camX;
    s32 camZ;
    s32 next;
    s32 next2;

    if (D_800E5658 != 0) {
        if (D_800E565C == 0) {
            if (D_800E5658 > 0) {
                WmSetCamView(3);
                D_800E5640 = WmGetModelIdFromPcEntity() == 3 ? 4000 : 2000;
            }
            D_800C84D4 = D_800E5608;
            if (D_800E5608 >= 2048) {
                D_800C84D4 = D_800E5608 - 4096;
            }
        }
        if (D_800E5660 < 128) {
            step = D_800E565C + D_8011650C;
        } else {
            rate = D_8011650C;
            step = D_800E565C - rate;
        }
        D_800E565C = step;
        if (D_800E565C != 0) {
            D_800E5660 += D_800E565C;
            if (D_800E5660 < 0) {
                D_800E5660 = 0;
            } else if (D_800E5660 > 256) {
                D_800E5660 = 256;
            }
            UpdateFogRanges();
            WmGetPosFromPcEntity(&pos);
            WmGetPos2FromPcEntity(&pos2);
            y = WmGetPcEntityOriginalY();
            if (D_800E5658 > 0) {
                target = D_800E5640;
            } else {
                target = pos2.vy;
            }
            target = ((target - y) * D_800E5660) >> 8;
            WmSetPcEntityYAndMarkMoved(y + target);
            if ((u32)D_800E5650 < 2) {
                D_800E5608 = (D_800E5660 * D_800C84D4) >> 8;
            }
        } else {
            if (D_800E5658 < 0) {
                WmSetCamView(D_800E5650);
                func_800A2108(0, 2);
            }
            D_800E5658 = 0;
        }
    }
    if (D_800E5658 >= 0 || D_800E5650 != 0) {
        camView = D_800E5648;
    } else {
        camView = 0;
    }
    camX = D_800E563C;
    if (camX == 0) {
        camX = D_800C6628[camView] + D_800E5664;
    }
    if (D_8011650C == 1) {
        next = ((D_800E5610 * 7) + camX) >> 3;
    } else {
        next = ((D_800E5610 * 3) + camX) >> 2;
    }
    camZ = D_800E5638;
    D_800E5610 = next;
    if (camZ == 0) {
        camZ = D_800C6638[camView];
    }
    if (D_8011650C == 1) {
        next2 = ((D_800E5614 * 7) + camZ) >> 3;
    } else {
        next2 = ((D_800E5614 * 3) + camZ) >> 2;
    }
    D_800E5614 = next2;
    return ((((D_80116508 >> 5) + 1750) * D_800E5660) + ((256 - D_800E5660) * D_800E5610)) >> 8;
}

void func_800A368C(s32 arg0) { D_800E5658 = arg0; }

static s32 func_800A369C(void) { return D_800E5658; }

void WmSetModelTransformMatrix(FieldModelEntry* model, SVECTOR* rot, MATRIX* m, s32 arg3) {
    MATRIX tmp;
    VECTOR trans;
    SVECTOR v;

    tmp.m[0][0] = tmp.m[1][1] = tmp.m[2][2] = 0x1000;
    tmp.m[0][1] = tmp.m[0][2] = tmp.m[1][0] = tmp.m[1][2] = tmp.m[2][0] = tmp.m[2][1] = 0;
    RotMatrixX(rot->vx, &tmp);
    RotMatrixZ(rot->vz, &tmp);
    RotMatrixY(rot->vy, &tmp);
    MulMatrix0(&D_800E5698, &tmp, m);
    SetRotMatrix(&D_800E5698);
    if (D_800E5670 > 0 && arg3 != 0) {
        trans.vx = D_800E56B8.t[0] / 8;
        trans.vy = D_800E56B8.t[1] / 8;
        trans.vz = D_800E56B8.t[2] / 8;
        D_800E5670--;
        if (D_800E5670 == 0) {
            PlayMusicTrack(D_80116510);
        }
    } else {
        trans.vx = D_800E56B8.t[0] / 4;
        trans.vy = D_800E56B8.t[1] / 4;
        trans.vz = D_800E56B8.t[2] / 4;
    }
    TransMatrix(m, &trans);
    SetTransMatrix(m);
    v.vx = model->translationX;
    v.vy = model->translationY;
    v.vz = model->translationZ;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&trans);
    model->translationX = model->translationY = model->translationZ = 0;
    TransMatrix(m, &trans);
}

static void func_800A38C8(void) {
    if (g_PartyUpdatedByFieldScript == 1) {
        func_800260DC();
        func_80026090();
        g_PartyUpdatedByFieldScript = 0;
    }
}

static void func_800A3908(void) {
    s32 ret;

    do {
        ret = BreakDraw();
        if (ret == -1) {
            VSync(0);
        }
    } while (ret == -1);
    if (ret) {
        do {
        } while (IsIdleGPU(1));
    }
}

void WmUpdateWorldState(void) {
    VECTOR pos;

    switch (D_800E566C) {
    case 0:
        if (D_800E5638 != 0) {
            D_800E5638 += 80;
            if ((D_800E5638 >= (D_800C6638[D_800E5648] >> 1)) && (D_800E5634 != 2)) {
                D_800E55F4 = 1;
            }
            if (D_800E5638 >= D_800C6638[D_800E5648]) {
                D_800E5638 = 0;
                if (D_800E563C == 0) {
                    D_800E566C = 1;
                }
            }
        }
        if (D_800E563C != 0) {
            D_800E563C += 3;
            if (D_800E563C >= D_800C6628[D_800E5648]) {
                D_800E563C = 0;
                if (D_800E5634 != 2) {
                    D_800E55F4 = 1;
                }
                if (D_800E5638 == 0) {
                    D_800E566C = 1;
                }
            }
        }
        break;
    case 2:
        if (WmFadeIsStopped() != 0) {
            CopyAreaName(WmGetPcEntityWalkmeshRegion());
            WmWriteSavemap();
            WmAddMutexPriority(3);
            func_800A38C8();
            func_800A3908();
            SysMenuShow(0);
            WmRemoveMutexPriority(3);
            func_800A2108(1, 1);
            WmSyncPartyAndPcModel();
            func_800A12AC();
            WmPrepareForRender();
            WmSetFadeIn(16, 1);
            D_800E566C = 1;
        }
        break;
    case 4:
    case 5:
        WmGetPosFromPcEntity(&pos);
        WmSetPcEntityY(pos.vy + D_800E5644);
        D_800E5644 += D_800E5644 >> 2;
        if (WmFadeIsStopped() != 0) {
            D_800E566C = (D_800E566C == 4) ? 6 : 7;
        }
        break;
    case 3:
        D_800E566C = 9;
        break;
    default:
        if (D_800E566C < 0) {
            D_800E566C = D_800E566C + 1;
            if (D_800E566C == 0) {
                SetDispMask(1);
                if (D_800E5634 != 2) {
                    D_800E55F4 = 1;
                }
                D_800E566C = 1;
                WmSetFadeIn(16, 1);
            }
        }
        break;
    }
}

extern s32 D_800C84D8;
extern s32 D_800C84DC;
extern s32 D_800C84E0;
extern s32 D_800C84E4;
extern s32 D_800C84E8;
extern s32 D_800C84EC;

void func_800A3C74(void) {
    if (D_800E566C == 1 && D_800E5634 != 2) {
        D_800C84E4 = (D_800C84E4 * 7 + (D_800BD13C << 8)) >> 3;
        D_800C84D8 = D_800C84E4 > 128;
        D_800C84EC = D_800C84D8 ? D_800C84EC + 1 : 0;
        if (D_800C84E0 != D_800C84D8) {
            D_800C84DC = 0;
            D_800C84E8 = 15;
        }
        if (func_800A9878() || D_800C84EC >= 15) {
            if (D_800C84E8-- < 0) {
                D_800C84DC = 1;
            }
        }
        if (D_800C84DC) {
            if (D_800C84D8) {
                if (D_800E5664 >= -349) {
                    D_800E5664 -= 5;
                }
            } else if (D_800E5664 < 0) {
                D_800E5664 += 5;
            }
        }
        D_800C84E0 = D_800C84D8;
    }
}

static void WmSubmarineFloatToPlanet(void) {
    D_800E566C = 5;
    D_800E5644 = 0x14;
    WmSetFieldToLoad(0);
    func_800A2108(0, 0);
    WmSetFadeOut(0x10, 1);
}

static void WmSubmarineSubmergeUnderwater(void) {
    D_800E566C = 4;
    D_800E5644 = -0x14;
    WmSetFieldToLoad(0);
    func_800A2108(0, 0);
    WmSetFadeOut(0x10, 1);
}

static void WmRequestFieldLoad(s32 arg0) {
    WmSetFieldToLoad(arg0);
    D_800E566C = 8;
}

static void func_800A3EC8(s32 arg0) {
    if (D_800E566C <= 0) {
        D_800E563C = 0;
        D_800E5638 = 0;
        D_800E55F4 = 1;
        D_800E566C = 1;
    }
    if (D_800E566C == 1) {
        D_800E566C = 3;
        func_800A2108(0, 0);
        WmSetFieldToLoad(arg0);
    }
}

static void func_800A3F4C(s32 arg0) {
    if (D_800E566C <= 0) {
        D_800E563C = 0;
        D_800E5638 = 0;
        D_800E55F4 = 1;
        D_800E566C = 1;
    }
    if (D_800E566C > 0 && D_800E566C < 3) {
        if (g_BattleLock == 0) {
            D_800E566C = 3;
            func_800A2108(0, 0);
            func_800B77A8(arg0);
            return;
        }
        D_800E5670 = 0x1E;
        func_800B7C44();
    }
}

static void WmResetGame(void) {
    if (D_800E566C <= 0) {
        D_800E563C = 0;
        D_800E5638 = 0;
        D_800E55F4 = 1;
        D_800E566C = 1;
    }
    if (D_800E566C == 1) {
        D_800E566C = 3;
        func_800A2108(0, 0);
        func_800B7838();
    }
}

static s32 WmGetCamViewAndMode(void) { return (D_800E5648 & 3) | ((WmGetCamMode() * 4) & 0xC); }

static void WmSetCamViewAndMode(s32 arg0) {
    WmSetCamView(arg0 & 3);
    WmSetCamMode((arg0 >> 2) & 3);
}

static s32 func_800A40F0(s16 arg0) {
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= D_800BE5F0[0]) {
        return 0;
    }

    return (s32)D_800BE5F0 + D_800BE5F0[arg0 + 1];
}

static void InitSpritePrims(void) {
    s32 i;
    s32 tpage;

    D_800E56F4 = 0;
    for (i = 0; i < 2; i++) {
        setSprt(&D_800C6648[i]);
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            tpage = 0x29;
        } else {
            tpage = 0x19;
        }
        SetDrawMode((DR_MODE*)((i * sizeof(DR_MODE)) + (u_long)D_800E56DC), 0, 0, tpage, NULL);
    }
}

static void func_800A41E8(s32 arg0) {
    switch (arg0) {
    case 1:
        func_800A2108(0, 4);
        WmSetFadeOut(4, 1);
        break;
    case 4:
        func_800A2108(1, 4);
        WmSetFadeIn(0x10, 1);
        arg0 = 0;
        break;
    }
    D_800E56F4 = arg0;
}

static void UpdateFadeOverlay(void) {
    s32 slot;
    s32 vsync;

    slot = WmGetCurrRenderBufferId();
    switch (D_800E56F4) {
    case 1:
        if (WmFadeIsStopped() != 0) {
            D_800E56F4 = 2;
        }
        break;
    case 2:
        vsync = VSync(-1);
        D_800C6648[slot].v0 = ((vsync >> 2) & 0x10) - 128;
        addPrim(D_800BD130, &D_800C6648[slot]);
        addPrim(D_800BD130, &D_800E56DC[slot]);
        if ((vsync - D_800C84F0) >= 4 && (vsync - D_800C84F0) <= 5) {
            D_800E56F4 = 3;
        }
        D_800C84F0 = vsync;
        break;
    case 3:
        D_800C6648[slot].v0 = 160;
        addPrim(D_800BD130, &D_800C6648[slot]);
        addPrim(D_800BD130, &D_800E56DC[slot]);
        break;
    }
}

static void func_800A4494(s32 arg0) { D_800E561C = arg0; }

static void func_800A44A4(s32 arg0) { D_800E5620 = arg0; }

static void func_800A44B4(s32 arg0) { D_800E5624 = arg0; }

static void func_800A44C4(void) {
    s32 temp_a1;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v0_2;

    switch (D_800E5618) {
    case 0:
        D_800E563C = 0;
        D_800E5638 = 0;
        D_800E5608 += D_800E561C;
        return;
    case 1:
        D_800E5608 += D_800E561C;
        D_800E5638 = D_800E5638 + D_800E5624;
        if (D_800E5638 > 0x3A98) {
            D_800E5638 = 0x3A98;
        } else if (D_800E5638 < 0x3E8) {
            D_800E5638 = 0x3E8;
        }

        D_800E563C = D_800E563C + D_800E5620;
        if (D_800E563C > 0x780) {
            D_800E563C = 0x780;
        } else if (D_800E563C < 0x480) {
            D_800E563C = 0x480;
        }
    }
}

static void func_800A45C4(s32 arg0) { D_800E5638 = arg0; }

static void func_800A45D4(s32 arg0) { D_800E563C = arg0; }

static void func_800A45E4(s32 arg0) { D_800E5674 = arg0; }

static s32 func_800A45F4(void) { return D_800E5674; }

static void func_800A4604(void) {}

s32 WORLD_Main(s32* arg0, s32* arg1, s32* arg2, s32 arg3) {
    VECTOR pcEntityPos;
    s32 temp_v0;
    s16 var_a0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;

#ifdef PLATFORM_PSYZ
    NativeWorldInit();
    NativeDriveWorldVehicle(arg0, arg1);
#endif
    D_800E566C = 0;
    D_800E567C = arg3;
    D_800E566C = 0;
    while (D_800E566C < 9) {
        if (*arg0 != 0) {
            var_v1 = func_800B7218();
        } else {
            var_v1 = 2;
            if (D_800E566C != 6) {
                if (*arg1 != 0x1E && *arg1 != 0x1F && *arg1 != 0x2A && *arg1 != 0x38) {
                    var_v1 = 0;
                    if (D_800E566C != 7) {
                        var_v1 = -(*arg1 >= 0x3C) & 3;
                    }
                }
            }
        }
        D_800E5634 = var_v1;
        temp_s0 = func_800B717C();
        if ((*arg0 == 0) && ((u32)(*arg1 - 0x24) < 4U)) {
            WmLoadTxzDataAndInit(temp_s0 > 0 ? 10 : 9);
        } else {
            var_v0 = (D_800E5634 == 0 ? temp_s0 : (u16)D_800E5634 + 9);
            var_v0 <<= 16;
            WmLoadTxzDataAndInit(var_v0 >> 16);
        }
        func_800B650C();
        func_800B715C(temp_s0 == 3 || temp_s0 == 4 || temp_s0 == 6 || temp_s0 == 8);
        D_800E5648 = 0;
        WmUiMapCreate();
        InitWorldState();
        WmReadSavemap(arg0, arg1, D_800E5634 != 3);
        if (D_800E5634 == 2) {
            WmSetCamView(2);
        }
        D_800E5604 = 0;
        UpdateFogRanges();
        func_800A12AC();
        func_800ADC70();
        func_800AF0B0();
        WmFadeInit();
        func_800B104C();
        func_800B7C1C();
        func_800B7C6C(1);
        InitSpritePrims();
        WmDialogsInit((FieldScriptHeader*)D_800BE5E8);
        func_800B04AC();
        WmInitOverlayTexturePrims();
        InitEffectPool();
        func_800A8A88();
        func_800BB8B0();
        WmSetMusicVolume(127);
        WmScriptInitVariables(&D_800D05EC);
        func_800ABA18(0);
        WmScriptRunAll();
        D_800E5640 = WmGetModelIdFromPcEntity() == 3 ? 0xFA0 : 0x7D0;
        if (*arg0 == 1 || *arg0 == 2 || D_800E566C == 6 || D_800E566C == 7) {
            func_800B76A8();
#ifdef PLATFORM_PSYZ
            NativeDriveWorldVehicleCheck(WmGetModelIdFromPcEntity(), D_800E5634);
            if (D_800E566C == 6 || D_800E566C == 7) {
                INFOF("world: submarine entered map %d", D_800E5634);
            }
#endif
            if (D_800E566C == 6 || D_800E566C == 7) {
                func_800A886C(0xBB8);
            }
        }
        if (D_800E5634 == 2) {
            func_800A98A4(1);
            WmSetPcEntityY(-0xBB8);
        }
        func_800A835C();
        WmGetModelDataByModelId(WmGetPcCharModelIdFromParty());
        if (WmGetCurrentMusicTrack() < 6) {
            func_800B63E0(1);
        }
        if (WmGetCurrentMusicTrack() != 0) {
            WmPlayCurrentMusicTrack();
        } else {
            PlayMusicTrack(1);
        }
        WmHandleButtons();
        D_800E566C = -15;
        while (D_800E566C < 6) {
            WmPrepareForRender();
            D_800BD13C = 0;
            WmPrepareEntities();
            WmGetPosFromPcEntity(&pcEntityPos);
            var_s0 = pcEntityPos.vy - D_80116508;
            if (var_s0 <= 0) {
                var_s0 = D_80116508 - pcEntityPos.vy;
            }
            if (D_800E5618 != 2) {
                if (func_800A9878() || var_s0 > 0xC8) {
                    var_v0_2 = ((D_80116508 * 7) + pcEntityPos.vy) >> 3;
                } else if (var_s0 > 0x32) {
                    var_v0_2 = pcEntityPos.vy <= D_80116508 ? D_80116508 - 0x32 : D_80116508 + 0x32;
                } else {
                    var_v0_2 = pcEntityPos.vy;
                }
                var_v1 = var_v0_2;
                D_80116508 = var_v1;
            }
            WmHandleButtons();
            func_800A44C4();
            WmGetPosFromPcEntity(&pcEntityPos);
            WmUpdateLightingFromPoints(&pcEntityPos);
            WmScriptRunAll();
            WmCalcViewMatrix(D_800E560C);
            WmUpdateStreamingAndCamera(D_800E560C, 1);
            UpdateSurfaceEffect();
            func_800A3C74();
            WmUpdateWorldState();
            if (D_800E566C < 9) {
                WmDialogUpdate();
            }
            WmUpdateAmbientSoundTimers();
            if ((D_800E5648 == 3 && D_800E5658 == 0) || (D_800E5634 == 2 && func_800A82F0())) {
                WmGetPosFromPcEntity(&pcEntityPos);
                temp_v0 = WmGetPcEntityOriginalY();
                temp_s0_2 = temp_v0 + 0xC8;
                D_800E55F8 = temp_s0_2 < pcEntityPos.vy;
                if (!D_800E55F8 && !D_800E5658) {
                    if (WmIsPcEntityModelInMask(0x2000)) {
                        WmSetPcEntityY(temp_s0_2 > -0xBB8 ? -0xBB8 : temp_s0_2);
                    } else if (WmGetModelIdFromPcEntity() == 3 || temp_v0 < 0x7D0) {
                        WmSetPcEntityY(temp_s0_2);
                    } else {
                        func_800AA238();
                    }
                }
            }
            WmUpdateSkyboxOverlayVertexes(D_800E560C);
            func_800AEA48(D_800E560C);
            UpdateFadeOverlay();
            WmFadeRender();
            if ((D_800E566C < 9) && (D_800E5634 != 3)) {
                WmUiMapUpdate(D_800E560C);
            }
            func_800BBD20(0);
            UpdateWorldMode();
            SetGeomScreen(D_800C65EC);
            if (D_800E566C >= 0) {
                func_800AB570();
            }
            WmUpdateEffects();
            WmUpdateZolom();
            func_800B6E78();
            if (D_800E566C == 1) {
                func_800B832C();
            }
            WmRenderAll(D_8011650C == 1 ? D_8011650C - 1 : D_8011650C);
            if ((InputReadPadsRaw() & 0x90F) == 0x90F) {
                WmResetGame();
            }
        }
        func_800ABA18(1);
        while (WmScriptIsAnyScriptRuns() != 0) {
            WmScriptRunAll();
        }
        WmAbortMapLoadingWrapper();
        GetSavedParams(arg0, arg1, arg2);
        if (*arg0 == 1) {
            WmAddMutexPriority(3);
            func_800A38C8();
        }
        func_800B650C();
        while (DrawSync(1) != 0) {
        }
        func_800A3908();
    }
    return WmGetCurrRenderBufferId();
}

void WmInitLoadMapFileStruct(void) {
    s16 i;

    D_800E5714 = 0x80156000;
    for (i = 0; i < 8; i++) {
        D_800E5718[i].next = &D_800E5718[i + 1];
    }
    D_800E5718[i].next = NULL;
    D_800E5760 = D_800E5718;
    D_800E5768 = NULL;
    D_800E5764 = NULL;
    for (i = 0; i < 19; i++) {
        D_800E576C[i].next = &D_800E576C[i + 1];
    }
    D_800E576C[i].next = NULL;
    D_800E580C = D_800E576C;
    D_800E5810 = NULL;
    D_800E5814 = 0;
    D_800E5818 = 0;
    D_800E581C = 0;
    D_800E5820 = -1;
    D_800E5824 = 0;
}

// Converts x and y coords of megachunk into index
static s16 WmGetBlockIdByXZForPlanet(s16 x, s16 y) {
    s16 var_a2;
    s16 var_v1;

    var_a2 = x;
    var_v1 = y;
    if (x < 0) {
        var_a2 = x + 9;
    }
    if (var_a2 >= 9) {
        var_a2 -= 9;
    }
    if (y < 0) {
        var_v1 = y + 7;
    }
    if (var_v1 >= 7) {
        var_v1 -= 7;
    }
    return var_a2 + var_v1 * 9;
}

void WmQueueBlocksAroundPos(VECTOR* pos) {
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
    s32 x;
    s32 z;
    WorldListNode* list;
    WorldListNode* node;
    WorldListNode* prev;
    WorldListNode* cur;
    WorldListNode* last;

    x0 = (pos->vx - 0x4000) / 32768;
    z0 = (pos->vz - 0x4000) / 32768;
    x1 = (pos->vx + 0x4000) / 32768;
    z1 = (pos->vz + 0x4000) / 32768;
    list = NULL;
    for (z = z0; z <= z1; z++) {
        for (x = x0; x <= x1; x++) {
            node = D_800E580C;
            if (node == NULL) {
                func_800A0B40(10);
            }
            D_800E580C = node->next;
            node->next = list;
            list = node;
            node->unk4 = WmGetBlockIdByXZForPlanet(x, z);
        }
    }
    cur = D_800E5764;
    last = NULL;
    while (cur != NULL) {
        prev = NULL;
        node = list;
        while (node != NULL) {
            if (node->unk4 == cur->unk4) {
                break;
            }
            prev = node;
            node = node->next;
        }
        if (node != NULL) {
            if (prev != NULL) {
                prev->next = node->next;
            } else {
                list = node->next;
            }
            node->next = D_800E580C;
            D_800E580C = node;
            if (last != NULL) {
                last->next = cur->next;
                cur->next = D_800E5764;
                D_800E5764 = cur;
                cur = last->next;
                continue;
            }
        }
        last = cur;
        cur = cur->next;
    }
    cur = D_800E5768;
    while (cur != NULL) {
        prev = NULL;
        node = list;
        while (node != NULL) {
            if (node->unk4 == cur->unk4) {
                break;
            }
            prev = node;
            node = node->next;
        }
        if (node != NULL) {
            if (prev != NULL) {
                prev->next = node->next;
            } else {
                list = node->next;
            }
            node->next = D_800E580C;
            D_800E580C = node;
        }
        cur = cur->next;
    }
    node = list;
    while (node != NULL) {
        node = WmAssignRegionToNode(node);
    }
}

static WorldListNode* AllocRegionNode(void);

WorldListNode* WmAssignRegionToNode(WorldListNode* node) {
    WorldListNode* p;
    s16 idx;

    p = AllocRegionNode();
    if (p != NULL) {
        idx = p - D_800E5718;
        node->unk6 = idx;
        D_800E5718[idx].unk4 = node->unk4;
        p = node->next;
        node->next = D_800E5810;
        D_800E5810 = node;
    } else {
        p = node->next;
        node->next = D_800E580C;
        D_800E580C = node;
    }
    return p;
}

static WorldListNode* AllocRegionNode(void) {
    WorldListNode* node;
    WorldListNode* prev;
    WorldListNode* head;

    if (D_800E5760 != NULL) {
        node = D_800E5760;
        D_800E5760 = node->next;
    } else {
        node = D_800E5764;
        if (node != NULL) {
            prev = NULL;
            while (node->next != NULL) {
                prev = node;
                node = node->next;
            }
            if (prev != NULL) {
                prev->next = NULL;
            } else {
                node = NULL;
            }
        }
    }
    if (node != NULL) {
        head = D_800E5768;
        D_800E5768 = node;
        node->next = head;
    }
    return node;
}

void WmStartLoadingMapFileBlock(WorldListNode* node);

static void FreeListNode(WorldListNode* arg0, WorldListNode* arg1) {
    WorldListNode* tmp;

    if (arg1 != NULL) {
        arg1->next = arg0->next;
    } else {
        D_800E5810 = arg0->next;
    }
    WmStartLoadingMapFileBlock(arg0);

    tmp = D_800E580C;
    D_800E580C = arg0;
    arg0->next = tmp;
}

static void WmLoadClosestMapFileBlock(s16 arg0, s16 arg1) {
    WorldListNode* node;
    WorldListNode* prev;
    WorldListNode* best;
    WorldListNode* bestPrev;
    s32 bestDist;
    s32 dist;
    s32 dx;
    s32 dz;
    s32 row;
    s32 col;
    s16 idx;

    if (D_800E5814 != 0 || D_800E5810 == NULL) {
        return;
    }
    if (WmAddMutexPriority(0) == 0) {
        return;
    }
    bestPrev = NULL;
    best = NULL;
    bestDist = 0x7FFF;
    node = D_800E5810;
    prev = NULL;
    while (node != NULL) {
        idx = node->unk4;
        row = idx / 4;
        col = idx - row * 4;
        dx = col - arg0;
        if (dx <= 0) {
            dx = arg0 - col;
        }
        if (dx >= 0x13) {
            dx = 0x24 - dx;
        }
        dz = row - arg1;
        if (dz <= 0) {
            dz = arg1 - row;
        }
        if (dz >= 0xF) {
            dz = 0x1C - dz;
        }
        dist = dx + dz;
        if (dist < bestDist) {
            bestDist = dist;
            best = node;
            bestPrev = prev;
        }
        prev = node;
        node = node->next;
    }
    if (best == NULL) {
        func_800A0B40(0x22);
    }
    FreeListNode(best, bestPrev);
}

static void WmMapLoadFinishedCallback(void);

void WmStartLoadingMapFileBlock(WorldListNode* node) {
    s32 wmId;
    s32 block;
    s32 x;
    s32 z;

    wmId = WmGetWmId();
    if (wmId == 0) {
        // Blocks that change with the story progress have a second version after the 63 plain ones.
        // NOLINTBEGIN(readability-avoid-nested-conditional-operator): only the nested ternary matches
        D_800E581C =
            D_800E5824 >= 1 && node->unk4 == 0x32   ? 0x3F
            : D_800E5824 >= 2 && node->unk4 == 0x29 ? 0x40
            : D_800E5824 >= 2 && node->unk4 == 0x2A ? 0x41
            : D_800E5824 >= 3 && node->unk4 == 0x3C ? 0x42
            : D_800E5824 >= 4 && node->unk4 == 0x2F ? 0x43
            : D_800E5824 >= 4 && node->unk4 == 0x30
                ? 0x44
                : node->unk4;
        // NOLINTEND(readability-avoid-nested-conditional-operator)
    } else {
        D_800E581C = node->unk4;
    }
    block = D_800E581C;
    if (wmId == 2) {
        x = D_800E581C / 9 - 2;
        if (x < 0) {
            x += 4;
        } else if (x >= 4) {
            x -= 4;
        }
        z = D_800E581C % 9 - 3;
        if (z < 0) {
            z += 3;
        } else if (z >= 3) {
            z -= 3;
        }
        block = x * 3 + z;
    } else if (wmId == 3) {
        x = D_800E581C / 9;
        if (x >= 3) {
            x -= 7;
        }
        if (x < 0) {
            x += 2;
        } else if (x >= 2) {
            x -= 2;
        }
        z = D_800E581C % 9;
        if (z >= 4) {
            z -= 9;
        }
        if (z < 0) {
            z += 2;
        } else if (z >= 2) {
            z -= 2;
        }
        block = x * 2 + z;
    }
    SystemLoadFileBySector(D_800C74E4[wmId][0] + block * 23, 0xB800, (u_long*)(node->unk6 * 0xB800 + D_800E5714),
                           WmMapLoadFinishedCallback);
    SystemCdromReadChain();
    D_800E5814 = D_8011650C * 5;
    D_800E5820 = node->unk6;
}

static void UpdateRegionLoad(void) {
    WorldListNode* node;
    WorldListNode* prev;
    WorldListNode* head;
    s32 tick;

    if (D_800E5814 >= D_8011650C * 5) {
        SystemCdromReadChain();
    }
    if (D_800E5814 < D_8011650C * 5 && D_800E5820 >= 0) {
        node = D_800E5768;
        prev = NULL;
        while (node != NULL) {
            if (node == &D_800E5718[D_800E5820]) {
                break;
            }
            prev = node;
            node = node->next;
        }
        if (node == NULL) {
            func_800A0B40(0xB);
        }
        if (prev != NULL) {
            prev->next = node->next;
        } else {
            D_800E5768 = node->next;
        }
        head = D_800E5764;
        D_800E5764 = node;
        node->next = head;
        RegisterChunksForNode(node);
        D_800E5820 = -1;
    }
    tick = 0;
    if (D_800E5814 != 0) {
        tick = D_800E5814 < D_8011650C * 5;
    }
    D_800E5814 -= tick;
}

static void WmMapLoadFinishedCallback(void) {
    if (D_800E5820 >= 0) {
        D_800E5814 = (D_8011650C * 5) - 1;
        WmRemoveMutexPriority(0);
    }
}

static s16 WmGetNumberOfMapToLoad(void) {
    WorldListNode* p;
    s32 count;

    p = D_800E5768;
    count = 0;
    if (p != NULL) {
        do {
            p = p->next;
            count++;
        } while (p != NULL);
    }

    return count;
}

static void InitChunkNodePool(void) {
    s16 i;

    for (i = 0; i < 0x3F; i++) {
        D_800E582C[i].next = &D_800E582C[i + 1];
    }
    D_800E582C[i].next = NULL;
    D_800E5A30 = D_800E582C;
    D_800E5A2C = 0;
    D_800E5A34 = 0;
}

static WorldListNode* WmGetElementWithBlockIdAndSetItFirst(s16 arg0) {
    WorldListNode* node;
    WorldListNode* prev;
    WorldListNode* head;
    WorldListNode* next;

    node = D_800E5764;
    prev = NULL;
    while (node != NULL) {
        if (node->unk4 == arg0) {
            break;
        }
        prev = node;
        node = node->next;
    }
    if (node != NULL && prev != NULL) {
        next = node->next;
        head = D_800E5764;
        D_800E5764 = node;
        prev->next = next;
        node->next = head;
    }
    return node;
}

static s32 IsRegionLoading(s16 arg0) {
    WorldListNode* node;

    node = D_800E5768;
    while (node != NULL) {
        if (node->unk4 == arg0) {
            break;
        }
        node = node->next;
    }
    return node != NULL;
}

void func_800A5AD8(WorldChunkHeader* chunk) {
    WorldChunkNode* node;
    WorldChunkNode* next;

    for (node = D_800E5A2C; node != NULL; node = node->next) {
        // Compare both 16-bit chunk coordinates as one word.
        if (*(s32*)&node->chunk->x == *(s32*)&chunk->x) {
            break;
        }
    }
    if (node == NULL) {
        if (D_800E5A30 == NULL) {
            func_800A0B40(0x16);
        }
        node = D_800E5A30;
        next = node->next;
        node->next = D_800E5A2C;
        D_800E5A2C = node;
        node->chunk = chunk;
        D_800E5A30 = next;
    }
}

static void RegisterChunksForNode(WorldListNode* arg0) {
    WorldChunkHeader* c;

    c = D_80109D40;
    while (c != NULL) {
        if ((((c->z >> 2) * 9) + (c->x >> 2)) == arg0->unk4) {
            func_800A5AD8(c);
        }
        c = c->next;
    }
}

void WmLzsDecompress(s32* file, u8* dst) {
    u8* in;
    s32 count;
    s32 flags;
    u8* start;
    u8* end;
    s32 back;
    s32 length;
    s32 pos;
    u8* copy;
    u8* copyEnd;

    in = (u8*)file;
    count = 0;
    start = dst;
    end = in + *file + 3;
    in += 4;
    while (1) {
        if (count == 0) {
            count = 8;
            if (in >= end) {
                return;
            }
            flags = *in++;
        }
        if (flags & 1) {
            if (in >= end) {
                return;
            }
            *dst++ = *in++;
        } else {
            if (in >= end) {
                return;
            }
            back = *in++;
            length = *in++;
            back |= (length & 0xF0) << 4;
            pos = dst - start + 0xFEE;
            copy = dst - ((pos - back) & 0xFFF);
            copyEnd = dst + (length & 0xF) + 3;
            while (copy < start) {
                *dst++ = 0;
                copy++;
            }
            while (dst < copyEnd) {
                *dst++ = *copy++;
            }
        }
        flags >>= 1;
        count--;
    }
}

static void WmLoadChunkGeometry(WorldChunkHeader* chunk, WorldListNode* node) {
    s32* file;
    u8* buf;
    s16 numTris;

    file = (s32*)(((node - D_800E5718) * 0xB800) + D_800E5714);
    buf = D_800E5A38[chunk - D_80109A38];
    WmLzsDecompress((s32*)((u_long)file + (((u32)file[((chunk->z & 3) * 4) | (chunk->x & 3)] >> 2) * 4)), buf);
    chunk->tris = (WorldTriangle*)(buf + 4);
    numTris = *(u16*)buf;
    chunk->numTris = numTris;
    chunk->verts = (SVECTOR*)((u_long)chunk->tris + (numTris * 12));
    chunk->norms = (SVECTOR*)((u_long)chunk->verts + (*(s16*)(buf + 2) * 8));
}

void func_800A5E28(void) {
    WorldChunkNode* pending;
    WorldChunkNode* node;
    WorldChunkNode* next;
    WorldListNode* region;
    WorldChunkHeader* chunk;
    WorldChunkHeader* previous;
    s32 blockId;
    s32 busy;

    node = D_800E5A2C;
    if (node != NULL) {
        do {
            pending = node;
            if (node->chunk == NULL) {
                func_800A0B40(12);
            }
            blockId = (node->chunk->z >> 2) * 9 + (node->chunk->x >> 2);
            for (region = D_800E5764; region != NULL; region = region->next) {
                if (region->unk4 == blockId) {
                    break;
                }
            }
            if (region != NULL) {
                previous = NULL;
                WmLoadChunkGeometry(pending->chunk, region);
                for (chunk = D_80109D40; chunk != NULL; chunk = chunk->next) {
                    if (chunk == pending->chunk) {
                        break;
                    }
                    previous = chunk;
                }
                if (chunk == NULL) {
                    func_800A0B40(23);
                }
                if (previous != NULL) {
                    previous->next = chunk->next;
                } else {
                    D_80109D40 = chunk->next;
                }
                chunk->next = D_80109D3C;
                next = pending->next;
                D_80109D3C = chunk;
                pending->next = D_800E5A30;
                D_800E5A30 = pending;
                D_800E5A2C = next;
            }
            node = D_800E5A2C;
            busy = D_800E5A34;
        } while (node != NULL && busy == 0);
    }
    D_800E5A34 = 1;
}

static s32 ExpireChunks(void) {
    WorldChunkHeader* chunk;
    WorldChunkHeader* prev;
    WorldChunkNode* node;
    WorldChunkNode* nodePrev;
    WorldChunkHeader* freeChunk;
    WorldChunkNode* freeNode;
    s32 live;
    u16 age;

    live = 0;
    chunk = D_80109D40;
    prev = NULL;
    while (chunk != NULL) {
        age = chunk->numVerts;
        chunk->numVerts = age + 1;
        if ((s16)age >= 0x96) {
            if (prev != NULL) {
                prev->next = chunk->next;
            } else {
                D_80109D40 = chunk->next;
            }
            node = D_800E5A2C;
            freeChunk = D_80109D38;
            nodePrev = NULL;
            D_80109D38 = chunk;
            chunk->next = freeChunk;
            while (node != NULL) {
                if (node->chunk == chunk) {
                    break;
                }
                nodePrev = node;
                node = node->next;
            }
            if (node != NULL) {
                if (nodePrev != NULL) {
                    nodePrev->next = node->next;
                } else {
                    D_800E5A2C = node->next;
                }
                freeNode = D_800E5A30;
                D_800E5A30 = node;
                node->next = freeNode;
            }
            if (prev != NULL) {
                chunk = prev->next;
            } else {
                chunk = D_80109D40;
            }
        } else {
            prev = chunk;
            chunk = chunk->next;
            live++;
        }
    }
    return live;
}

static void InitChunkPool(void) {
    s16 i;

    for (i = 0; i < 0x1F; i++) {
        D_80109A38[i].next = &D_80109A38[i + 1];
    }
    D_80109A38[i].next = NULL;
    D_80109D38 = D_80109A38;
    D_80109D40 = NULL;
    D_80109D3C = 0;
}

static const s32 D_800A01D8[];
static const s32 D_800A01E0[];
static const s32 D_800A01E8[];

void func_800A6168(VECTOR* pos, s32 angle, s32 visible[5][5]) {
    MATRIX matrix;
    SVECTOR forward;
    SVECTOR rot;
    VECTOR center;
    VECTOR toChunk;
    VECTOR crossLeft;
    VECTOR crossRight;
    VECTOR left;
    VECTOR right;
    VECTOR trans;
    s32 flags;
    s32 inverseAngle;
    s16 x;
    s16 z;

    forward = *(SVECTOR*)D_800A01D8;
    rot = *(SVECTOR*)D_800A01E0;
    trans = *(VECTOR*)D_800A01E8;
    TransMatrix(&matrix, &trans);
    SetTransMatrix(&matrix);
    inverseAngle = -angle;
    rot.vy = inverseAngle + 0x380;
    RotMatrix(&rot, &matrix);
    SetRotMatrix(&matrix);
    RotTrans(&forward, &left, &flags);
    rot.vy = inverseAngle - 0x380;
    RotMatrix(&rot, &matrix);
    SetRotMatrix(&matrix);
    RotTrans(&forward, &right, &flags);
    center.vx = (pos->vx & 0x1FFF) - 0x1000;
    center.vy = 0;
    center.vz = (pos->vz & 0x1FFF) - 0x1000;
    toChunk.vy = 0;
    for (z = -2; z < 3; z++) {
        for (x = -2; x < 3; x++) {
            if ((x < 0 ? -x : x) < 2 && (z < 0 ? -z : z) < 2) {
                visible[z + 2][x + 2] = 1;
            } else {
                toChunk.vx = (x << 13) - center.vx;
                toChunk.vz = (z << 13) - center.vz;
                OuterProduct12(&left, &toChunk, &crossLeft);
                OuterProduct12(&right, &toChunk, &crossRight);
                visible[z + 2][x + 2] = crossLeft.vy < 0 && crossRight.vy > 0;
            }
        }
    }
}

s32 func_800A63FC(WorldChunkHeader* chunk, s16 chunkX, s16 chunkZ, s16* x, s16* z) {
    *x = (u16)chunk->x - chunkX;
    if (*x > 18) {
        *x -= 36;
    } else if (*x < -18) {
        *x += 36;
    }
    *z = (u16)chunk->z - chunkZ;
    if (*z > 14) {
        *z -= 28;
    } else if (*z < -14) {
        *z += 28;
    }
    return ABS(*x) < 3 && ABS(*z) < 3;
}

void WmRequestVisibleChunks(VECTOR* pos, s16 angle) {
    s32 visible[5][5];
    s16 chunkX;
    s16 chunkZ;
    s16 x;
    s16 z;
    WorldChunkHeader* chunk;
    WorldListNode* node;
    s16 cx;
    s16 cz;
    s16 blockId;

    if (ExpireChunks() < 16) {
        WmExtractLoopCoordsTopBottomParts(pos, NULL, &chunkX, &chunkZ);
        func_800A6168(pos, angle, visible);
        for (chunk = D_80109D3C; chunk != NULL; chunk = chunk->next) {
            if (func_800A63FC(chunk, chunkX, chunkZ, &x, &z) != 0) {
                visible[z + 2][x + 2] = 0;
            }
        }
        for (chunk = D_80109D40; chunk != NULL; chunk = chunk->next) {
            if (func_800A63FC(chunk, chunkX, chunkZ, &x, &z) != 0) {
                visible[z + 2][x + 2] = 0;
            }
        }
        for (z = 0; z < 5; z++) {
            for (x = 0; x < 5; x++) {
                if (visible[z][x] != 0) {
                    cx = (x + (u16)chunkX) - 2;
                    if (cx < 0) {
                        cx = (x + (u16)chunkX) + 34;
                    } else if (cx >= 36) {
                        cx = (x + (u16)chunkX) - 38;
                    }
                    cz = ((u16)z + (u16)chunkZ) - 2;
                    if (cz < 0) {
                        cz = ((u16)z + (u16)chunkZ) + 26;
                    } else if (cz >= 28) {
                        cz = ((u16)z + (u16)chunkZ) - 30;
                    }
                    chunk = AllocChunk();
                    if (chunk != NULL) {
                        blockId = ((cz >> 2) * 9) + (cx >> 2);
                        chunk->z = cz;
                        chunk->x = cx;
                        if (WmGetElementWithBlockIdAndSetItFirst(blockId) != 0) {
                            func_800A5AD8(chunk);
                        } else if (IsRegionLoading(blockId) == 0) {
                            if (D_800E580C == NULL) {
                                func_800A0B40(15);
                            }
                            node = D_800E580C;
                            node->unk4 = blockId;
                            D_800E580C = node->next;
                            WmAssignRegionToNode(node);
                        }
                    }
                }
            }
        }
    }
}

static WorldChunkHeader* AllocChunk(void) {
    WorldChunkHeader* chunk;
    WorldChunkHeader* prev;
    WorldChunkHeader* head;

    chunk = NULL;
    if (D_80109D38 != NULL) {
        chunk = D_80109D38;
        D_80109D38 = chunk->next;
    } else if (D_80109D3C != NULL) {
        chunk = D_80109D3C;
        prev = NULL;
        while (chunk->next != NULL) {
            prev = chunk;
            chunk = chunk->next;
        }
        if (prev != NULL) {
            prev->next = NULL;
        } else {
            D_80109D3C = NULL;
        }
        func_800A9064(chunk->x, chunk->z);
    }
    if (chunk != NULL) {
        head = D_80109D40;
        D_80109D40 = chunk;
        chunk->numVerts = 0;
        chunk->next = head;
    }
    return chunk;
}

void WmExtractLoopCoordsTopBottomParts(VECTOR* arg0, SVECTOR* arg1, s16* arg2, s16* arg3) {
    if (arg2 != NULL) {
        *arg2 = arg0->vx >> 0xD;
        if (*arg2 < 0) {
            *arg2 = *arg2 + 0x24;
        } else if (*arg2 >= 0x24) {
            *arg2 = *arg2 - 0x24;
        }
    }
    if (arg3 != NULL) {
        *arg3 = arg0->vz >> 0xD;
        if (*arg3 < 0) {
            *arg3 = *arg3 + 0x1C;
        } else if (*arg3 >= 0x1C) {
            *arg3 = *arg3 - 0x1C;
        }
    }
    if (arg1 != NULL) {
        arg1->vx = arg0->vx & 0x1FFF;
        arg1->vy = 0;
        arg1->vz = arg0->vz & 0x1FFF;
    }
}

void WmLoopCoordsAroundWorld(VECTOR* arg0) {
    if (arg0 != NULL) {
        if (arg0->vx > 0x47FFF) {
            arg0->vx -= 0x48000;
        } else if (arg0->vx < 0) {
            arg0->vx += 0x48000;
        }
        if (arg0->vz > 0x37FFF) {
            arg0->vz -= 0x38000;
        } else if (arg0->vz < 0) {
            arg0->vz += 0x38000;
        }
    }
}

void func_800A6994(VECTOR* arg0, s32 arg1) {
    if (func_800A1DB0() != 2) {
        if (arg1 < 0) {
            D_800E56F8 = 0;
        } else if (D_800E5A34 != 0) {
            D_800E56F8 |= arg1;
        }
        if (D_800E56F8 != 0) {
            if (arg0->vx - D_80109D44.vx > 0x24000) {
                D_80109D44.vx += 0x48000;
            } else if (arg0->vx - D_80109D44.vx < -0x24000) {
                D_80109D44.vx -= 0x48000;
            }
            if (arg0->vz - D_80109D44.vz > 0x1C000) {
                D_80109D44.vz += 0x38000;
            } else if (arg0->vz - D_80109D44.vz < -0x1C000) {
                D_80109D44.vz -= 0x38000;
            }
            D_80109D44.vx = ((D_80109D44.vx * 3) + arg0->vx) >> 2;
            D_80109D44.vz = ((D_80109D44.vz * 3) + arg0->vz) >> 2;
            WmLoopCoordsAroundWorld(&D_80109D44);
            D_800E56F8 = ABS(arg0->vx - D_80109D44.vx) + ABS(arg0->vz - D_80109D44.vz) >= 0xB;
            return;
        }
        D_80109D44 = *arg0;
    }
}

static void func_800A6B8C(VECTOR* arg0) {
    if (arg0 != NULL) {
        *arg0 = D_80109D44;
    }
}

static void func_800A6BCC(SVECTOR* arg0) {
    if (arg0 != NULL) {
        WmExtractLoopCoordsTopBottomParts(&D_80109D44, arg0, NULL, NULL);
    }
}

static void func_800A6C00(SVECTOR* arg0) {
    if (func_800A1DB0() != 2) {
        WmSetTranslationVectorInScreenSpace(arg0);
    }
}

static s32 func_800A9240(void);
static WorldStoredTriangle* func_800A9134(void);

// Resolves the pending positions (unk24 == 1) that lie in this chunk: 2 when a triangle is found, 3 when not.
// Returns the first pending position of another chunk. The table has eight groups of five positions.
WorldMapPos* func_800A6C3C(WorldChunkHeader* chunk, WorldMapPos (*table)[5], s16 x, s16 z) {
    VECTOR pos;
    WorldMapPos* result;
    WorldMapPos* entry;
    s32 modelType;
    WorldStoredTriangle* stored;
    s32 i;
    s32 done;

    result = NULL;
    WmGetPosFromPcEntity(&pos);
    stored = func_800A9134();
    modelType = WmGetModelIdFromActiveEntity();
    i = 0;
    if (func_800BC1AC() == 2 && func_800A9240()) {
        do {
            for (entry = table[i]; entry < &table[i][5]; entry++) {
                if (entry->unk24 == 1) {
                    if (entry->chunkX == x && entry->chunkZ == z) {
                        entry->unk18 = (s32)chunk;
                        entry->unk28 = pos.vy;
                        if (func_800A19FC(chunk, &entry->offset, stored, &entry->unk28, (WorldTriangle**)&entry->unk1C,
                                          &entry->unk2A, modelType)) {
                            if (ABS(entry->unk28 - pos.vy) < 200) {
                                entry->unk24 = 2;
                            } else {
                                entry->unk24 = 3;
                            }
                        } else {
                            entry->unk24 = 3;
                        }
                    } else if (result == NULL) {
                        result = entry;
                    }
                }
            }
            done = table[i][0].unk24 == 2 && table[i][1].unk24 == 2 && table[i][2].unk24 == 2 &&
                   table[i][3].unk24 == 2 && table[i][4].unk24 == 2;
            if (i == 0 && done) {
                break;
            }
        } while (++i < 8);
    } else {
        do {
            for (entry = table[i]; entry < &table[i][5]; entry++) {
                if (entry->unk24 == 1) {
                    if (entry->chunkX == x && entry->chunkZ == z) {
                        entry->unk18 = (s32)chunk;
                        entry->unk28 = pos.vy;
                        if (func_800A19FC(chunk, &entry->offset, stored, &entry->unk28, (WorldTriangle**)&entry->unk1C,
                                          &entry->unk2A, modelType)) {
                            entry->unk24 = 2;
                        } else {
                            entry->unk24 = 3;
                        }
                    } else if (result == NULL) {
                        result = entry;
                    }
                }
            }
            done = table[i][0].unk24 == 2 && table[i][1].unk24 == 2 && table[i][2].unk24 == 2 &&
                   table[i][3].unk24 == 2 && table[i][4].unk24 == 2;
            if (i == 0 && done) {
                break;
            }
        } while (++i < 8);
    }
    return result;
}

void WmSetMapPosAndNeighbors(WorldMapPos* out, SVECTOR* dir, SVECTOR* rot, s32 dist) {
    MATRIX m;
    VECTOR pos;

    RotMatrix(rot, &m);
    SetRotMatrix(&m);
    gte_ldv0(dir);
    gte_rt();
    gte_stlvnl(&pos);

    out[0].pos = pos;
    WmExtractLoopCoordsTopBottomParts(&out[0].pos, &out[0].offset, &out[0].chunkX, &out[0].chunkZ);
    out[0].unk24 = 1;
    out[0].unk28 = 0;
    out[0].unk1C = 0;
    out[0].rotY = rot->vy;

    out[1].pos = pos;
    out[1].pos.vx -= dist;
    WmExtractLoopCoordsTopBottomParts(&out[1].pos, &out[1].offset, &out[1].chunkX, &out[1].chunkZ);
    out[1].unk24 = 1;
    out[1].unk28 = 0;
    out[1].unk1C = 0;
    out[1].rotY = rot->vy;

    out[2].pos = pos;
    out[2].pos.vx += dist;
    WmExtractLoopCoordsTopBottomParts(&out[2].pos, &out[2].offset, &out[2].chunkX, &out[2].chunkZ);
    out[2].unk24 = 1;
    out[2].unk28 = 0;
    out[2].unk1C = 0;
    out[2].rotY = rot->vy;

    out[3].pos = pos;
    out[3].pos.vz -= dist;
    WmExtractLoopCoordsTopBottomParts(&out[3].pos, &out[3].offset, &out[3].chunkX, &out[3].chunkZ);
    out[3].unk24 = 1;
    out[3].unk28 = 0;
    out[3].unk1C = 0;
    out[3].rotY = rot->vy;

    out[4].pos = pos;
    out[4].pos.vz += dist;
    WmExtractLoopCoordsTopBottomParts(&out[4].pos, &out[4].offset, &out[4].chunkX, &out[4].chunkZ);
    out[4].unk24 = 1;
    out[4].unk28 = 0;
    out[4].unk1C = 0;
    out[4].rotY = rot->vy;
}

extern VECTOR D_800E56FC;
extern s32 D_800E570C;
extern s32 D_800E5710;
extern WorldTriangle* D_800BD140;

// Fills two half-tables of eight rows of map positions (D_800E570C picks the current half) and visits the chunks
// they fall in breadth first, moving each chunk from D_80109D3C to a new list and drawing it. The first row of the
// current half whose five entries all have unk24 == 2 gives D_800E56FC; after eight frames the other half is tried
// and the halves swap. Then the other visible chunks are drawn and the new list goes back to the head of D_80109D3C.
void func_800A71E8(VECTOR* prev, VECTOR* pos, VECTOR* next, s16 angle) {
    WorldMapPos table[2][8][5];
    WorldMapPos* queue[10];
    SVECTOR delta;
    SVECTOR rot;
    SVECTOR trans;
    SVECTOR offset;
    SVECTOR centerOffset;
    VECTOR center;
    MATRIX m;
    s32 visible[5][5];
    s16 chunkX;
    s16 chunkZ;
    s16 cx;
    s16 cz;
    s16 x;
    s16 z;
    WorldMapPos(*row)[5];
    WorldMapPos* entry;
    WorldMapPos* found;
    WorldMapPos** p;
    WorldMapPos** q;
    WorldMapPos** end;
    WorldChunkHeader* node;
    WorldChunkHeader* last;
    WorldChunkHeader* head;
    WorldChunkHeader* tail;
    VECTOR* landed;
    s32 d;
    s32 shift;
    s32 step;

    landed = NULL;
    head = NULL;
    tail = NULL;
    delta.vy = 0;
    D_80109D58 = 0;
    d = next->vx - prev->vx;
    if (d < -0x24000) {
        d += 0x48000;
    } else if (d > 0x23FFF) {
        d -= 0x48000;
    }
    delta.vx = d;
    d = next->vz - prev->vz;
    if (d < -0x1C000) {
        d += 0x38000;
    } else if (d > 0x1BFFF) {
        d -= 0x38000;
    }
    delta.vz = d;
    TransMatrix(&m, prev);
    rot.vx = rot.vz = 0;
    WmExtractLoopCoordsTopBottomParts(pos, &offset, &chunkX, &chunkZ);
    func_800A6994(pos, 0);
    func_800A6B8C(&center);
    WmExtractLoopCoordsTopBottomParts(&center, &centerOffset, &cx, &cz);
    if (cx - chunkX > 18) {
        cx -= 36;
    } else if (cx - chunkX < -18) {
        cx += 36;
    }
    if (cz - chunkZ > 14) {
        cz -= 28;
    } else if (cz - chunkZ < -14) {
        cz += 28;
    }
    if (cx > chunkX) {
        centerOffset.vx += 0x2000;
    } else if (cx < chunkX) {
        centerOffset.vx -= 0x2000;
    }
    if (cz > chunkZ) {
        centerOffset.vz += 0x2000;
    } else if (cz < chunkZ) {
        centerOffset.vz -= 0x2000;
    }
    rot.vy = 0;
    SetTransMatrix(&m);
    d = 200;
    if (WmGetModelIdFromPcEntity() == 5) {
        d = 350;
    }
    shift = 0;
    if (D_80109D64 == 1 || D_80109D6C != 0) {
        shift = 1;
    }
    step = (0x500 << shift) >> 3;
    for (row = table[0]; row < table[1]; row++) {
        WmSetMapPosAndNeighbors(*row, &delta, &rot, d);
        rot.vy += step;
    }
    rot.vy = 0;
    for (row = table[1]; row < table[2]; row++) {
        WmSetMapPosAndNeighbors(*row, &delta, &rot, d);
        rot.vy -= step;
    }
    queue[0] = table[0][0];
    end = &queue[1];
    for (p = queue; p < end;) {
        cx = (*p)->chunkX;
        cz = (*p)->chunkZ;
        last = NULL;
        if (p == queue) {
            func_800AA6A4();
        }
        p++;
        for (node = D_80109D3C; node != NULL; node = node->next) {
            if (node->x == cx && node->z == cz) {
                break;
            }
            last = node;
        }
        if (node == NULL) {
            func_800AA2B8();
            goto done;
        }
        if (last != NULL) {
            last->next = node->next;
        } else {
            D_80109D3C = node->next;
        }
        node->next = NULL;
        if (head == NULL) {
            tail = head = node;
        }
        if (tail == NULL) {
            func_800A0B40(0x11);
        }
        tail->next = node;
        tail = node;
        func_800A63FC(tail, chunkX, chunkZ, &x, &z);
        trans.vx = (x << 13) - centerOffset.vx;
        trans.vy = -centerOffset.vy;
        trans.vz = (z << 13) - centerOffset.vz;
        WmSetTranslationVectorInScreenSpace(&trans);
        func_800BCA78(tail->verts, func_800A32F4());
        ReadRotMatrix(&m);
        if (p == &queue[1]) {
            func_800B3418(chunkX, chunkZ);
        }
        entry = func_800A6C3C(tail, table[D_800E570C], cx, cz);
        if (entry != NULL) {
            for (q = p; q < end; q++) {
                if (*(s32*)&(*q)->chunkX == *(s32*)&entry->chunkX) {
                    break;
                }
            }
            if (q >= end) {
                if (end < &queue[10]) {
                    *end++ = entry;
                } else {
                    func_800A0B40(0x14);
                }
            }
        }
        entry = func_800A6C3C(node, table[D_800E570C ? 0 : 1], cx, cz);
        if (entry != NULL) {
            for (q = p; q < end; q++) {
                if (*(s32*)&(*q)->chunkX == *(s32*)&entry->chunkX) {
                    break;
                }
            }
            if (q >= end) {
                if (end < &queue[10]) {
                    *end++ = entry;
                } else {
                    func_800A0B40(0x15);
                }
            }
        }
        for (row = table[0]; row < table[2]; row++) {
            for (entry = *row; entry < *row + 5; entry++) {
                if (entry->chunkX == cx && entry->chunkZ == cz && entry->unk24 == 1) {
                    entry->unk24 = 4;
                }
            }
        }
        SetRotMatrix(&m);
        func_800AA6D0(node);
        WmSetTranslationVectorInScreenSpace(&trans);
        func_800BCB2C();
        func_800BCBE8(node->tris, &node->tris[node->numTris], node->norms, AllocPrims(node->numTris));
    }
    for (row = table[D_800E570C]; row < table[D_800E570C] + 8; row++) {
        if ((*row)[0].unk24 == 2 && (*row)[1].unk24 == 2 && (*row)[2].unk24 == 2 && (*row)[3].unk24 == 2 &&
            (*row)[4].unk24 == 2) {
            break;
        }
    }
    if (row < table[D_800E570C] + 8) {
        D_800E56FC = (*row)[0].pos;
        D_800E56FC.vy = (*row)[0].unk28;
        WmSetPcEntityTerrainData((*row)[0].unk2A);
        func_800A9E14(&D_800E56FC);
        landed = &D_800E56FC;
        if (D_80109D54) {
            D_80109D54 = 0;
            SetCurrentTriangle((WorldChunkHeader*)(*row)[0].unk18, (WorldTriangle*)(*row)[0].unk1C);
        }
        D_80109D5C = (u8*)(*row)[0].unk18;
        D_80109D60 = (u8*)(*row)[0].unk1C;
        D_800BD140 = (WorldTriangle*)(*row)[0].unk1C;
        BlendActorFacing((*row)[0].rotY);
    } else if (D_800E5710 >= 8) {
        for (row = table[D_800E570C ? 0 : 1]; row < table[D_800E570C ? 0 : 1] + 8; row++) {
            if ((*row)[0].unk24 == 2 && (*row)[1].unk24 == 2 && (*row)[2].unk24 == 2 && (*row)[3].unk24 == 2 &&
                (*row)[4].unk24 == 2) {
                break;
            }
        }
        if (row < table[D_800E570C ? 0 : 1] + 8) {
            D_800E56FC = (*row)[0].pos;
            D_800E56FC.vy = (*row)[0].unk28;
            WmSetPcEntityTerrainData((*row)[0].unk2A);
            func_800A9E14(&D_800E56FC);
            landed = &D_800E56FC;
            if (D_80109D54) {
                D_80109D54 = 0;
                SetCurrentTriangle((WorldChunkHeader*)(*row)[0].unk18, (WorldTriangle*)(*row)[0].unk1C);
            }
            D_80109D5C = (u8*)(*row)[0].unk18;
            D_80109D60 = (u8*)(*row)[0].unk1C;
            D_800BD140 = (WorldTriangle*)(*row)[0].unk1C;
            BlendActorFacing((*row)[0].rotY);
            D_800E5710 = 0;
            D_800E570C = D_800E570C == 0;
        }
    }
    D_80109D58 = 1;
    if (landed != NULL) {
        if (D_80109D64) {
            D_80109D64 = 0;
        }
    } else if (D_80109D64 == 2) {
        D_80109D64 = 1;
    }
    D_80109D6C -= D_80109D6C > 0;
done:
    if (landed == NULL) {
        func_800AA238();
        if (WmGetPcEntityTerrainId() == 14) {
            D_80109D6C = 5;
        }
    }
    D_800E5710++;
    WmExtractLoopCoordsTopBottomParts(pos, &offset, &cx, &cz);
    func_800A6168(pos, angle, visible);
    for (last = NULL, node = D_80109D3C; node != NULL;) {
        if (func_800A63FC(node, cx, cz, &x, &z) && visible[z + 2][x + 2]) {
            trans.vx = (x << 13) - centerOffset.vx;
            trans.vy = -centerOffset.vy;
            trans.vz = (z << 13) - centerOffset.vz;
            WmSetTranslationVectorInScreenSpace(&trans);
            func_800BCA78(node->verts, func_800A32F4());
            func_800AA6D0(node);
            WmSetTranslationVectorInScreenSpace(&trans);
            func_800BCB2C();
            func_800BCBE8(node->tris, &node->tris[node->numTris], node->norms, AllocPrims(node->numTris));
            if (last != NULL) {
                last->next = node->next;
            } else {
                D_80109D3C = node->next;
            }
            node->next = NULL;
            if (head == NULL) {
                tail = head = node;
            }
            if (tail == NULL) {
                func_800A0B40(0x13);
            }
            tail->next = node;
            tail = node;
            node = last != NULL ? last->next : D_80109D3C;
        } else {
            last = node;
            node = node->next;
        }
    }
    if (head != NULL && tail != NULL) {
        tail->next = D_80109D3C;
        D_80109D3C = head;
    }
}

static s32 func_800A7E7C(void) { return D_80109D6C; }

static void func_800A7E8C(s32 arg0) { D_80109D6C = arg0; }

static void func_800A7E9C(void) {}

static void InitWorldState(void) {
    WmInitLoadMapFileStruct();
    InitChunkNodePool();
    InitChunkPool();
    D_80109D54 = 0;
    D_80109D58 = 0;
    D_80109D5C = NULL;
    D_80109D60 = NULL;
    D_800E5828 = 1;
    D_80109D64 = 0;
    D_80109D68 = 0;
    D_80109D6C = 0;
}

static void WmAbortMapLoadingWrapper(void) { WmAbortMapLoading(); }

static void WmAbortMapLoading(void) {
    WorldListNode* node;
    WorldListNode* prev;
    WorldListNode* head;

    D_800E5828 = 0;
    if (D_800E5820 >= 0) {
        if (D_800E5814 >= D_8011650C * 5) {
            prev = NULL;
            SystemCdromAbortLoading();
            node = D_800E5768;
            while (node != NULL) {
                if (node == &D_800E5718[D_800E5820]) {
                    break;
                }
                prev = node;
                node = node->next;
            }
            if (node == NULL) {
                func_800A0B40(0xD);
            }
            if (prev != NULL) {
                prev->next = node->next;
            } else {
                D_800E5768 = node->next;
            }
            head = D_800E5760;
            D_800E5760 = node;
            D_800E5814 = 0;
            D_800E5820 = -1;
            node->next = head;
        }
    }
}

static void func_800A8048(void) { D_800E5828 = 1; }

static s32 func_800A805C(void) { return D_800E5828; }

void WmUpdateStreamingAndCamera(s16 angle, s32 arg1) {
    VECTOR pos;
    VECTOR newPos;
    VECTOR pos2;
    SVECTOR offset;
    VECTOR target;
    s16 mapX;
    s16 mapZ;
    s32 prev;

    WmSetPcEntityAsActiveEntity();
    WmGetPosFromPcEntity(&pos);
    WmGetPos2FromPcEntity(&pos2);
    if (D_800E5828 != 0) {
        offset.vx = offset.vy = 0;
        offset.vz = -8192;
        WmRotateVectorByYAngle(&offset, -angle);
        target.vx = offset.vx + pos.vx;
        target.vy = pos.vy;
        target.vz = offset.vz + pos.vz;
        if (target.vx < 0) {
            target.vx += 0x48000;
        } else if (target.vx > 0x47FFF) {
            target.vx -= 0x48000;
        }
        if (target.vz < 0) {
            target.vz += 0x38000;
        } else if (target.vz > 0x37FFF) {
            target.vz -= 0x38000;
        }
        WmQueueBlocksAroundPos(&target);
        WmRequestVisibleChunks(&pos, angle);
        WmExtractLoopCoordsTopBottomParts(&target, NULL, &mapX, &mapZ);
        WmLoadClosestMapFileBlock(mapX, mapZ);
        UpdateRegionLoad();
        func_800A5E28();
        prev = D_800E5818;
        D_800E5818 = (WmGetNumberOfMapToLoad() >= 3) ? D_800E5818 + 1 : 0;
        if (prev < 300) {
            if (D_800E5818 >= 300) {
                func_800A41E8(1);
            }
        } else if (D_800E5818 == 0) {
            func_800A41E8(4);
        }
    }
    if (func_800BC1AC() == 2) {
        WmMovePcEntityByDistance(0);
    } else if (D_80109D64 == 1) {
        WmMovePcEntityByDistance(D_80109D68);
    }
    WmGetPosFromPcEntity(&newPos);
    D_800BD134 = 5500;
    D_800BD138 = (WmGetWmId() == 2) ? 16000 : 0;
    if (arg1 != 0) {
        func_800A71E8(&pos2, &pos, &newPos, angle);
    }
    if (func_800A31E8() != 0) {
        func_800A7E9C();
    }
}

static void func_800A82DC(void) { D_80109D54 = 1; }

static s32 func_800A82F0(void) { return D_80109D58; }

static s32 IsChunkLoaded(s16 arg0, s16 arg1) {
    WorldChunkHeader* chunk;

    chunk = D_80109D3C;
    while (chunk != NULL) {
        if (chunk->x == arg0 && chunk->z == arg1) {
            break;
        }
        chunk = chunk->next;
    }
    return chunk != NULL;
}

extern u8 D_800C6670[]; // columns of map blocks, for each world map
extern u8 D_800C6674[]; // rows of map blocks, for each world map
extern s32 D_800C74A4[][2];

// Loads the four map blocks around the player with one read, and names the block of each of the four buffers.
void func_800A835C(void) {
    VECTOR pos;
    s32 x;
    s32 z;
    s32 wmId;
    s32 block;
    s32 i;
    s32 j;

    WmGetPosFromPcEntity(&pos);
    x = (pos.vx - 0x4000) >> 15;
    z = (pos.vz - 0x4000) >> 15;
    wmId = WmGetWmId();
    if (wmId == 2) {
        x -= 3;
        z -= 2;
    }
    if (x < 0) {
        x += D_800C6670[wmId];
    }
    if (z < 0) {
        z += D_800C6674[wmId];
    }
    block = D_800C6670[wmId] * z + x;
    if (wmId == 0) {
        if (D_800E5824 >= 1 && x >= 4 && x < 6 && z >= 4 && z < 6) {
            block = (z - 4) * 2 + x + 0x3B;
        }
        if (D_800E5824 >= 2 && x >= 4 && x < 7 && z >= 3 && z < 5) {
            block = (z - 3) * 3 + x + 0x3F;
        }
        if (D_800E5824 >= 3 && x >= 5 && x < 7 && z >= 5) {
            block = z * 2 + x + 0x3A;
        }
        if (D_800E5824 >= 4 && x >= 1 && x < 4 && z >= 4 && z < 6) {
            block = (z - 4) * 3 + x + 0x4C;
        }
    }
    SystemLoadFileBySector(D_800C74A4[wmId][0] + block * 92, 0x2E000, (u_long*)D_800E5714, NULL);
    while (SystemCdromReadChain() != 0) {
    }
    D_800E5760 = &D_800E5718[4];
    D_800E5764 = &D_800E5718[0];
    D_800E5718[3].next = NULL;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            // NOLINTBEGIN(readability-avoid-nested-conditional-operator): only the nested ternary matches
            D_800E5718[i * 2 + j].unk4 =
                wmId == 2   ? ((z + i) % 4 + 2) * 9 + (x + j) % 3 + 3
                : wmId == 3 ? ((z + i) & 1) * 9 + ((x + j) & 1)
                            : ((z + i) % 7) * 9 + (x + j) % 9;
            // NOLINTEND(readability-avoid-nested-conditional-operator)
        }
    }
}

s32 WmReserveMapBuffer(s16 slot) {
    WorldListNode* node;
    WorldListNode* last;
    WorldListNode* prev;

    if (D_800E5828 != 0) {
        func_800A0B40(14);
    }
    last = NULL;
    for (node = D_800E5810; node != NULL; node = node->next) {
        last = node;
    }
    prev = NULL;
    if (last != NULL) {
        last->next = D_800E580C;
        D_800E580C = D_800E5810;
        D_800E5810 = NULL;
    }
    for (last = D_800E5768; last != NULL; last = last->next) {
        prev = last;
    }
    if (prev != NULL) {
        prev->next = D_800E5760;
        D_800E5760 = D_800E5768;
        D_800E5768 = NULL;
    }
    prev = NULL;
    last = D_800E5764;
    while (last != NULL) {
        if (last >= &D_800E5718[slot]) {
            if (prev != NULL) {
                prev->next = last->next;
            } else {
                D_800E5764 = last->next;
            }
            last->next = D_800E5760;
            D_800E5760 = last;
            if (prev != NULL) {
                last = prev->next;
            } else {
                last = D_800E5764;
            }
        } else {
            prev = last;
            last = last->next;
        }
    }
    return (slot * 0xB800) + D_800E5714;
}

static void func_800A886C(s32 arg0) {
    D_80109D64 = 2;
    D_80109D68 = arg0;
}

static void WmSetWorldProgress(s32 arg0) { D_800E5824 = arg0; }

static void func_800A8898(VECTOR* out) {
    u8* idx;
    SVECTOR* base;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;

    idx = D_80109D60;
    base = *(SVECTOR**)(D_80109D5C + 0xC);
    /* the index must lead the addition; &base[i] emits the operands the
       other way round and costs the match */
    a = (SVECTOR*)((idx[0] * sizeof(SVECTOR)) + (s32)base);
    b = (SVECTOR*)((idx[1] * sizeof(SVECTOR)) + (s32)base);
    c = (SVECTOR*)((idx[2] * sizeof(SVECTOR)) + (s32)base);

    out->vx = a->vx + b->vx + c->vx;
    out->vy = a->vy + b->vy + c->vy;
    out->vz = a->vz + b->vz + c->vz;
}

void WmInitAllEntityStructs(u8* savemap) {
    WorldActor* next;
    s32 off;

    next = &D_8010AC54;
    for (off = 14 * sizeof(WorldActor); off >= 0; off -= sizeof(WorldActor)) {
        *(WorldActor**)((u8*)D_80109F34 + off) = next;
        next--;
    }
    D_8010AC54.next = NULL;
    D_8010AD34 = D_80109F34;
    D_8010AD38 = D_8010AD3C = D_8010AD40 = NULL;

    WmCleanEntityStruct(&D_80109D74);
    WmCleanEntityStruct(&D_80109E54);
    D_80109E54.actorType = 9;
    D_80109D74.next = NULL;
    D_80109E54.next = NULL;
    func_800AA8D8(0, 0, 0);
    D_8010AD50 = savemap;
    D_8010AD54 = D_8010AD58 = 0;
    D_8010AD5C = D_8010AD60 = D_8010AD64 = 0;
}

static WorldActor* WmInsertInEntityStructList(void) {
    WorldActor* temp_s0;
    WorldActor* temp_v1;
    WorldActor* next;

    temp_s0 = D_8010AD34;
    if (temp_s0 == NULL) {
        func_800A0B40(0x32);
    }
    next = temp_s0->next;
    temp_v1 = D_8010AD38;
    D_8010AD3C = temp_s0;
    D_8010AD38 = temp_s0;
    D_8010AD34 = next;
    temp_s0->next = temp_v1;
    WmCleanEntityStruct(temp_s0);
    return temp_s0;
}

static void func_800A8A88(void) {
    WorldActor* var_v0;

    for (var_v0 = D_8010AD38; var_v0 != NULL; var_v0 = var_v0->next) {
        var_v0->unk5E = -1;
    }
}

void WmCleanEntityStruct(WorldActor* arg0) {
    WorldActor** var_v1;

    arg0->unk5E = -1;

    for (var_v1 = &arg0->collide; var_v1 < (WorldActor**)(arg0 + 1); var_v1++) {
        *var_v1 = NULL;
    }
}

static void WmUnlinkEntityAndInsertAsNew(WorldActor* arg0) {
    WorldActor* temp_v0;

    WmUnlinkEntityFromAll(arg0);
    temp_v0 = D_8010AD34;
    D_8010AD34 = arg0;
    arg0->next = temp_v0;
}

void WmUnlinkEntityFromAll(WorldActor* actor) {
    WorldActor* it;
    WorldActor* prev;
    FieldModelEntry* model;

    if (actor == D_8010AD3C) {
        D_8010AD3C = NULL;
    }
    if (actor == D_8010AD40) {
        D_8010AD40 = NULL;
    }
    for (it = D_8010AD38; it != NULL; it = it->next) {
        if (it->collide == actor) {
            it->collide = NULL;
        }
        if (it->riding == actor) {
            it->riding = NULL;
        }
    }
    prev = NULL;
    for (it = D_8010AD38; it != NULL; it = it->next) {
        if (it == actor) {
            break;
        }
        prev = it;
    }
    if (it != NULL) {
        if (prev != NULL) {
            prev->next = it->next;
        } else {
            D_8010AD38 = it->next;
        }
    }
    if (it != NULL) {
        it->next = NULL;
    }
    model = WmGetModelDataByModelId(actor->actorType);
    if (model != NULL && (s8)model->kawaiType == 12) {
        WmSetCalculateAllPartsLighting(model);
        actor->unk5E = -1;
    }
}

void WmInsertStructInEntityStructList(WorldActor* arg0) {
    WorldActor* temp_v0;

    if ((arg0 != NULL) && (arg0->next == NULL)) {
        temp_v0 = D_8010AD38;
        D_8010AD38 = arg0;
        arg0->next = temp_v0;
    }
}

static s32 func_800A8CA4(void) {
    WorldActor* var_v1;
    for (var_v1 = D_8010AD38; var_v1 != NULL && var_v1->actorType < 0x20; var_v1 = var_v1->next)
        ;
    return var_v1 != NULL;
}

void WmLinkPcToActiveEntity(void) {
    WorldActor* temp_s0;

    temp_s0 = D_8010AD40;
    if ((temp_s0 != NULL) && (D_8010AD3C != NULL) && (D_8010AD3C->riding == NULL)) {
        WmUnlinkEntityFromAll(temp_s0);
        D_8010AD3C->riding = temp_s0;
        D_8010AD40 = D_8010AD3C;
    }
}

static void func_800A8D58(void) {
    WorldActor* temp_s0;
    WorldActor* temp_v0;
    u16 temp_v1;

    if (D_8010AD40 == NULL) {
        return;
    }
    temp_s0 = D_8010AD40->riding;
    if (temp_s0 != NULL) {
        WmInsertStructInEntityStructList(temp_s0);
        temp_s0->collide = D_8010AD40;
        temp_s0->pos = D_8010AD40->pos;
        temp_s0->altPos = D_8010AD40->altPos;
        temp_s0->direction = D_8010AD40->direction;
        temp_s0->facing = D_8010AD40->facing;
        temp_s0->unk3C = D_8010AD40->unk3C;
        temp_v1 = D_8010AD40->unk3E;
        temp_s0->flags1 |= 2;
        temp_v0 = D_8010AD40;
        D_8010AD40 = temp_s0;
        temp_s0->unk3E = temp_v1;
        temp_v0->riding = NULL;
    }
}

static void func_800A8E50(void) {
    WorldActor* temp_s0;
    WorldActor* temp_v0;
    u16 temp_v1;

    if (D_8010AD3C == NULL) {
        return;
    }
    temp_s0 = D_8010AD3C->riding;
    if (temp_s0 != NULL) {
        WmInsertStructInEntityStructList(temp_s0);
        temp_s0->collide = D_8010AD3C;
        temp_s0->pos = D_8010AD3C->pos;
        temp_s0->altPos = D_8010AD3C->altPos;
        temp_s0->direction = D_8010AD3C->direction;
        temp_s0->facing = D_8010AD3C->facing;
        temp_s0->unk3C = D_8010AD3C->unk3C;
        temp_v1 = D_8010AD3C->unk3E;
        temp_s0->flags1 |= 2;
        temp_v0 = D_8010AD3C;
        D_8010AD3C = temp_s0;
        temp_s0->unk3E = temp_v1;
        temp_v0->riding = NULL;
    }
}

static s32 WmIsActiveEntityRiding(void) { return D_8010AD3C == NULL ? 0 : D_8010AD3C->riding != NULL; }

void WmUnlinkPcEntityFromAll(void) {
    if (D_8010AD40) {
        WmUnlinkEntityAndInsertAsNew(D_8010AD40);
    }
}

static void WmUnlinkActiveEntityFromAll(void) {
    if (D_8010AD3C) {
        WmUnlinkEntityAndInsertAsNew(D_8010AD3C);
    }
}

void WmUnlinkPcLinkedEntityFromAll(void) {
    WorldActor* temp_a0;

    if (D_8010AD40 == NULL) {
        return;
    }
    temp_a0 = D_8010AD40->riding;
    if (temp_a0 != NULL) {
        WmUnlinkEntityAndInsertAsNew(temp_a0);
        D_8010AD40->riding = NULL;
    }
}

static void func_800A9018(void) {
    WorldActor* temp_a0;

    if (D_8010AD3C == NULL) {
        return;
    }
    temp_a0 = D_8010AD3C->riding;
    if (temp_a0 != NULL) {
        WmUnlinkEntityAndInsertAsNew(temp_a0);
        D_8010AD3C->riding = NULL;
    }
}

static void func_800A9064(s16 x, s16 z) {
    WorldActor* a;
    WorldStoredTriangle* tri;

    for (a = D_8010AD38; a != NULL; a = a->next) {
        for (tri = &a->storedTris[0]; tri < &a->storedTris[6]; tri++) {
            if ((tri->x == x) && (tri->z == z)) {
                tri->tri = NULL;
            }
        }
    }
}

static void WmSetPcEntityAsActiveEntity(void) {
    if (D_8010AD40 != NULL) {
        D_8010AD3C = D_8010AD40;
    }
}

void WmSetActiveEntityAsPcEntity(void) {
    if (D_8010AD3C != NULL) {
        D_8010AD40 = D_8010AD3C;
    }
}

static WorldStoredTriangle* func_800A9134(void) { return D_8010AD40 != NULL ? D_8010AD40->storedTris : NULL; }

s32 WmGetModelIdFromActiveEntity(void) { return D_8010AD3C != NULL ? D_8010AD3C->actorType : NULL; }

s32 WmGetModelIdFromPcEntity(void) { return D_8010AD40 != NULL ? D_8010AD40->actorType : NULL; }

static WorldActor* WmGetActiveEntity(s32 modelId) { return D_8010AD3C; }

static s32 WmIsPcEntityModelInMask(s32 arg0) {
    return D_8010AD40 != NULL && D_8010AD40->actorType < 0x20 ? (arg0 >> D_8010AD40->actorType) & 1 : 0;
}

static s32 WmIsActiveEntityModelInMask(s32 arg0) {
    return D_8010AD3C != NULL && D_8010AD3C->actorType < 0x20 ? (arg0 >> D_8010AD3C->actorType) & 1 : 0;
}

static s32 WmIsModelIdInMask(s32 arg0, u8 arg1) { return arg1 >= 0x20 ? 0 : (arg0 >> arg1) & 1; }

static s32 func_800A9240(void) {
    s32 out;

    if (D_8010AD40 != NULL) {
        out = 0;
        if (D_8010AD40->actorType == 4 || D_8010AD40->actorType == 0x13 || D_8010AD40->actorType == 0x29 ||
            D_8010AD40->actorType == 0x2A) {
            out = 1;
        }
    } else {
        out = 0;
    }
    return out;
}

s32 func_800A929C(void) {
    s32 out;

    if (D_8010AD3C != NULL) {
        out = 0;
        if (D_8010AD3C->actorType == 4 || D_8010AD3C->actorType == 0x13 || D_8010AD3C->actorType == 0x29 ||
            D_8010AD3C->actorType == 0x2A) {
            out = 1;
        }
    } else {
        out = 0;
    }
    return out;
}

static s32 func_800A92F8(u8 actorType) {
    return actorType == 4 || actorType == 0x13 || actorType == 0x29 || actorType == 0x2A;
}

static const s32 D_800A01D8[] = {0, 0xF000};
static const s32 D_800A01E0[] = {0, 0};
static const s32 D_800A01E8[] = {0, 0, 0, 0};

// TODO: this -> 800b624c, 800b58f8, 800ada64
static void WmInitActiveEntityStruct(s32 arg0) {
    RECT rect;

    if (D_8010AD3C != NULL) {
        D_8010AD3C->actorType = (u8)arg0;
        switch (arg0) {
        case 5:
        case 13:
        case 28:
            break;
        case 3:
            if (func_800B716C() == 0) {
                D_8010AD3C->riding = &D_80109E54;
            }

            rect.x = 0x18;
            rect.y = 0x48;
            rect.w = 0xE;
            rect.h = 0x1F;
            break;
        case 10:
            rect.x = 0x90;
            rect.w = 0xF;
            rect.h = 0xF;
            rect.y = 0;
            D_8010AD3C->unk58 = 0x80;
            break;
        case 11:
            rect.y = 0x38;
            rect.w = 0x17;
            rect.h = 0x2F;
            rect.x = 0;
            D_8010AD3C->unk58 = 0x20;
            break;
        case 4:
            WmApplyModelLightingById(4, 0);
            /* fallthrough */
        default:
            rect.x = 0x18;
            rect.y = 0x38;
            rect.w = 0xF;
            rect.h = 0xF;
            D_8010AD3C->unk58 = 0x20;
        }
        WmCreateShadowPacket(D_8010AD3C->prims, &rect);
        WmRestoreEntityPosAndDirFromSavemap(D_8010AD3C);
    }
}

static void WmSetActiveEntityDirectionAndRot(s16 arg0) {
    if (D_8010AD3C != NULL) {
        D_8010AD3C->direction = arg0;
        D_8010AD3C->facing = (s16)arg0;
        D_8010AD3C->unk3E = 0;
    }
}

static void func_800A94A8(u16 arg0) {
    if (D_8010AD40 != NULL) {
        D_8010AD40->direction = arg0;
        D_8010AD40->facing = (s16)arg0;
        D_8010AD40->unk3E = 0;
    }
}

static void WmSetActiveEntityDirection(s16 arg0) {
    if (D_8010AD3C != NULL) {
        D_8010AD3C->direction = arg0;
        D_8010AD3C->facing = (s16)arg0;
    }
}

static void func_800A94F4(s16 arg0) {
    if (D_8010AD3C != NULL) {
        D_8010AD3C->direction = arg0;
        D_8010AD3C->unk3C = arg0;
        D_8010AD3C->facing = (s16)arg0;
        D_8010AD3C->unk3E = 0;
    }
}

void WmMoveActorByDistance(WorldActor* actor, s16 direction) {
    s16 distance;
    s16 distanceBelow;
    s16 distanceAbove;
    u32 blend;

    if (actor == NULL) {
        return;
    }
    if (direction < 0) {
        direction += 0x1000;
    }
    distance = ABS(actor->unk3C - direction);
    distanceBelow = ABS(actor->unk3C - direction + 0x1000);
    distanceAbove = ABS(actor->unk3C - direction - 0x1000);
    if (distance > distanceBelow) {
        if (distanceAbove < distanceBelow) {
            direction += 0x1000;
        } else {
            direction -= 0x1000;
        }
    } else if (distanceAbove < distance) {
        direction += 0x1000;
    }
    if (D_8011650C == 1) {
        blend = (u32)(actor->unk3C * 7 + direction) >> 3;
    } else {
        blend = (u32)(actor->unk3C * 3 + direction) >> 2;
    }
    actor->unk3C = blend;
    if (actor->unk3C < 0) {
        actor->unk3C += 0x1000;
    } else if (actor->unk3C >= 0x1000) {
        actor->unk3C -= 0x1000;
    }
}

static void WmMoveActiveEntityByDistance(s16 arg0) { WmMoveActorByDistance(D_8010AD3C, arg0); }

static void func_800A96A4(s16 arg0) { WmMoveActorByDistance(D_8010AD40, arg0); }

static void BlendActorFacing(s16 arg0) {
    WorldActor* actor;
    u32 blend;

    if (D_8010AD3C == NULL) {
        return;
    }
    actor = D_8010AD3C;
    if (D_8011650C == 1) {
        if (actor->flags1 & 1) {
            blend = (u32)(((s16)actor->unk3E * 15) + arg0) >> 4;
        } else {
            blend = (u32)(((s16)actor->unk3E * 3) + arg0) >> 2;
        }
    } else if (actor->flags1 & 1) {
        blend = (u32)(((s16)actor->unk3E * 7) + arg0) >> 3;
    } else {
        blend = (u32)((s16)actor->unk3E + arg0) >> 1;
    }
    actor->unk3E = blend;
}

s16 WmGetActiveEntityTotalRot(void) { return D_8010AD3C == NULL ? 0 : D_8010AD3C->unk3C + D_8010AD3C->unk3E; }

static s16 WmGetPcEntityTotalRot(void) { return D_8010AD40 == NULL ? 0 : D_8010AD40->unk3C + D_8010AD40->unk3E; }

static void WmAddToActiveEntityY(s32 arg0) {
    if (D_8010AD3C != NULL) {
        D_8010AD3C->pos.vy += arg0;
    }
}

static s32 func_800A984C(void) { return D_8010AD3C == NULL ? 0 : D_8010AD3C->flags1 & 1; }

static s32 func_800A9878(void) { return D_8010AD40 == NULL ? 0 : D_8010AD40->flags1 & 1; }

void func_800A98A4(s32 arg0) {
    u8 var_v0;
    WorldActor* var_v1;

    var_v1 = D_8010AD40;

    if (var_v1 != NULL) {
        if (arg0 != 0) {
            var_v0 = var_v1->flags1 | 0x80;
        } else {
            var_v0 = var_v1->flags1 & 0x7F;
        }
        var_v1->flags1 = var_v0;
    }
}

s32 WmIsPcEntityPosNeedRecalculation(void) { return D_8010AD40 == NULL ? 0 : D_8010AD40->flags1 >> 7; }

static s32 WmGetPcEntityOriginalY(void) { return D_8010AD40 == NULL ? 0 : D_8010AD40->unk42; }

static s32 WmSetActiveEntityWithModelId(s32 arg0) {
    WorldActor* var_v1;

    for (var_v1 = D_8010AD38; var_v1 != NULL && var_v1->actorType != arg0; var_v1 = var_v1->next)
        ;
    if (var_v1 != NULL) {
        D_8010AD3C = var_v1;
    }
    return var_v1 != NULL;
}

static void WmSetCollidingActorAsActiveEntity(void) {
    if (D_8010AD40 != NULL && D_8010AD40->collide != NULL) {
        D_8010AD3C = D_8010AD40->collide;
    }
}

s32 WmIsActiveEntitySeparateFromPcEntity(void) {
    return D_8010AD40 != NULL && D_8010AD3C != NULL && D_8010AD40 != D_8010AD3C && !(D_8010AD3C->flags1 & 0x10);
}

static void WmSetPcEntityModelId(s8 actorType) {
    if (D_8010AD40) {
        D_8010AD40->actorType = actorType;
    }
}

static void WmSetPcEntityTerrainData(s16 walkmesh) {
    if (D_8010AD40) {
        D_8010AD40->walkmesh = walkmesh;
    }
}

static s32 WmGetPcEntityTerrainId(void) { return D_8010AD40 == NULL ? 0 : D_8010AD40->walkmesh & 0x1F; }

static s32 WmGetPcEntityWalkmeshRegion(void) { return D_8010AD40 == NULL ? 0 : (D_8010AD40->walkmesh >> 9) & 0x1F; }

static u32 WmGetPcEntityWalkmeshFlag(void) { return D_8010AD40 == NULL ? 0 : (u16)D_8010AD40->walkmesh >> 0xF; }

static s32 WmGetPcEntityWalkmeshKind(void) { return D_8010AD40 == NULL ? 0 : (D_8010AD40->walkmesh >> 5) & 7; }

static s32 WmGetModelYOffset(s32 walkmesh, s32 actorType) {
    s32 modelId = actorType & 0xFF;
    s32 terrainId = walkmesh & 0x1F;
    s32 target;

    switch (modelId) {
    case 8:
        return -15;
    case 13:
        return -240;
    case 19:
        if ((terrainId >= 3 && terrainId <= 6) || terrainId == 26) {
            if (D_8010AD40->flags1 & 1) {
                if (D_8010AD64 >= 0) {
                    return D_8010AD64;
                }
                D_8010AD64 += 20;
                if (D_8010AD64 > 0) {
                    D_8010AD64 = 0;
                }
                return D_8010AD64;
            }
            target = (terrainId == 4 || terrainId == 6) ? -50 : -250;
            if (target < D_8010AD64) {
                D_8010AD64 -= 10;
            } else if (D_8010AD64 < target - 20) {
                D_8010AD64 = target;
            }
            return D_8010AD64;
        }
        D_8010AD64 = 0;
        break;
    case 25:
        return 0;
    }
    if (terrainId != 1 && terrainId != 25) {
        if (terrainId == 4 || terrainId == 7) {
            return -64;
        }
        return 0;
    }
    return -192;
}

static void WmSetActorPos(WorldActor* arg0, VECTOR* arg1) {
    u8 var_v0;

    if (arg1 != NULL && arg0 != NULL) {
        WmLoopCoordsAroundWorld(arg1);
        if (arg0->flags1 & 0x80) {
            arg0->pos.vx = arg1->vx;
            arg0->pos.vz = arg1->vz;
        } else {
            arg0->pos = *arg1;
            arg0->pos.vy += WmGetModelYOffset(arg0->walkmesh, arg0->actorType);
        }
        arg0->unk42 = arg1->vy;
        arg0->flags1 =
            arg0->pos.vx != arg0->altPos.vx || arg0->pos.vz != arg0->altPos.vz ? arg0->flags1 | 1 : arg0->flags1 & 0xFE;
    }
}

static void WmSetActiveEntityPos(VECTOR* arg0) { WmSetActorPos(D_8010AD3C, arg0); }

static void WmSetPcEntityPos(VECTOR* arg0) { WmSetActorPos(D_8010AD40, arg0); }

static void WmSetPcEntityPosAndAltPos(VECTOR* arg0) {
    WmSetActorPos(D_8010AD40, arg0);
    if (D_8010AD40 != NULL) {
        D_8010AD40->altPos = D_8010AD40->pos;
    }
}

void func_800A9E14(VECTOR* pos) {
    s32 terrainId;
    s32 below;
    s32 delta;
    s32 movedY;
    s32 oldY;
    s32 currentY;
    s32 previousY;
    u8 flags;

    terrainId = WmGetPcEntityTerrainId();
    WmSetActorPos(D_8010AD40, pos);
    if (terrainId == 1 || terrainId == 25) {
        D_8010AD60 = 30;
    } else if (terrainId == 2 || terrainId == 12) {
        D_8010AD60 = 0;
    }
    flags = D_8010AD40->flags1;
    if (!(flags & 0x80) && D_8010AD60 != 0) {
        D_8010AD60 -= flags & 1;
        if (D_8010AD5C != 0) {
            // The step stops once the actor has reached or passed the stored height.
            below = D_8010AD40->pos.vy > D_8010AD40->altPos.vy;
            if (D_8010AD5C > 0 ? (below ^ 1) & 1 : below) {
                D_8010AD5C = 0;
                D_8010AD40->pos.vy = D_8010AD40->altPos.vy;
            } else if (D_8010AD40->flags1 & 1) {
                movedY = D_8010AD40->pos.vy;
                oldY = D_8010AD40->altPos.vy;
                if (oldY < movedY) {
                    if (D_8010AD5C < movedY - oldY) {
                        D_8010AD40->pos.vy = oldY + D_8010AD5C;
                        D_8010AD5C *= 2;
                    } else {
                        D_8010AD5C = 0;
                    }
                } else if (movedY - oldY < D_8010AD5C) {
                    D_8010AD40->pos.vy = oldY + D_8010AD5C;
                    D_8010AD5C *= 2;
                } else {
                    D_8010AD5C = 0;
                }
            } else {
                D_8010AD40->pos.vy = D_8010AD40->altPos.vy;
            }
        } else {
            currentY = D_8010AD40->pos.vy;
            previousY = D_8010AD40->altPos.vy;
            delta = currentY - previousY;
            if (delta < -50) {
                D_8010AD40->pos.vy = previousY;
                D_8010AD5C = -1;
            } else if (delta > 50) {
                D_8010AD40->pos.vy = previousY;
                D_8010AD5C = 1;
            }
        }
    } else {
        D_8010AD5C = 0;
        D_8010AD60 = 0;
    }
}

static void WmSetPcEntityY(s32 arg0) {
    if (D_8010AD40) {
        D_8010AD40->pos.vy = arg0;
    }
}

static void WmSetPcEntityYAndMarkMoved(s32 arg0) {
    if (D_8010AD40 != NULL) {
        D_8010AD40->pos.vy = arg0;
        D_8010AD40->flags1 = D_8010AD40->flags1 | 4;
    }
}

static void func_800AA078(s16 arg0) {
    if (D_8010AD40) {
        D_8010AD40->unk4E = arg0;
    }
}

static void WmGetPosFromActiveEntity(VECTOR* arg0) {
    if (arg0 != NULL && D_8010AD3C != NULL) {
        *arg0 = D_8010AD3C->pos;
    }
}

static void WmGetPosFromPcEntity(VECTOR* arg0) {
    if (arg0 != NULL && D_8010AD40 != NULL) {
        *arg0 = D_8010AD40->pos;
    }
}

static void WmGetPos2FromActiveEntity(VECTOR* arg0) {
    if (arg0 != NULL && D_8010AD3C != NULL) {
        *arg0 = D_8010AD3C->altPos;
    }
}

static void WmGetPos2FromPcEntity(VECTOR* arg0) {
    if (arg0 != NULL && D_8010AD40 != NULL) {
        *arg0 = D_8010AD40->altPos;
    }
}

static void func_800AA1B8(void) {
    if (D_8010AD3C != NULL) {
        if (D_8010AD3C->flags1 & 4) {
            D_8010AD3C->pos.vx = D_8010AD3C->altPos.vx;
            D_8010AD3C->pos.vz = D_8010AD3C->altPos.vz;
        } else {
            D_8010AD3C->pos.vx = D_8010AD3C->altPos.vx;
            D_8010AD3C->pos.vy = D_8010AD3C->altPos.vy;
            D_8010AD3C->pos.vz = D_8010AD3C->altPos.vz;
            D_8010AD3C->pos.pad = D_8010AD3C->altPos.pad;
        }
        D_8010AD3C->flags1 = D_8010AD3C->flags1 & 0xFE;
    }
}

static void func_800AA238(void) {
    if (D_8010AD40 != NULL) {
        if (D_8010AD40->flags1 & 4) {
            D_8010AD40->pos.vx = D_8010AD40->altPos.vx;
            D_8010AD40->pos.vz = D_8010AD40->altPos.vz;
        } else {
            D_8010AD40->pos.vx = D_8010AD40->altPos.vx;
            D_8010AD40->pos.vy = D_8010AD40->altPos.vy;
            D_8010AD40->pos.vz = D_8010AD40->altPos.vz;
            D_8010AD40->pos.pad = D_8010AD40->altPos.pad;
        }
        D_8010AD40->flags1 &= 0xFE;
    }
}

static void func_800AA2B8(void) {
    if (D_8010AD40 != NULL) {
        D_8010AD40->flags1 &= 0xFD;
    }
}

static void WmSetActiveEntityAnimId(s8 arg0) {
    if (D_8010AD3C) {
        D_8010AD3C->animId = arg0;
    }
}

s32 func_800AA304(WorldActor* actor, WorldActor* other) {
    s32 dx;
    s32 dz;
    s32 absX;
    s32 absZ;
    s32 oldAbsX;
    s32 oldAbsZ;
    s32 collision;
    s32 distance;
    u8 type;

    collision = 0;
    if (actor != NULL && other != NULL && actor != other && !(actor->flags1 & 0x80) && !(other->flags1 & 0x80) &&
        actor->actorType < 26) {
        type = other->actorType;
        if (type < 26U && (u32)(other->actorType - 21) >= 2 && type != 23) {
            dx = other->pos.vx - actor->pos.vx;
            if (dx > 0x24000) {
                dx -= 0x48000;
            } else if (dx < -0x24000) {
                dx += 0x48000;
            }
            dz = other->pos.vz - actor->pos.vz;
            if (dz > 0x1C000) {
                dz -= 0x38000;
            } else if (dz < -0x1C000) {
                dz += 0x38000;
            }
            absX = dx < 0 ? -dx : dx;
            if (absX < 0x400) {
                absZ = dz < 0 ? -dz : dz;
                if (absZ < 0x400) {
                    dx = (dx + 0x400) >> 8;
                    dz = (dz + 0x400) >> 8;
                    distance = absX + absZ;
                    if ((u32)dx < 8 && (u32)dz < 8) {
                        collision = 0;
                        if (((D_800C6678[actor->actorType][dz] >> dx) & 1) ||
                            ((D_800C6678[other->actorType][7 - dz] >> (7 - dx)) & 1)) {
                            collision = 1;
                        }
                        if (collision != 0) {
                            dx = other->pos.vx - actor->altPos.vx;
                            if (dx > 0x24000) {
                                dx -= 0x48000;
                            } else if (dx < -0x24000) {
                                dx += 0x48000;
                            }
                            dz = other->pos.vz - actor->altPos.vz;
                            if (dz > 0x1C000) {
                                dz -= 0x38000;
                            } else if (dz < -0x1C000) {
                                dz += 0x38000;
                            }
                            oldAbsX = dx < 0 ? -dx : dx;
                            oldAbsZ = dz < 0 ? -dz : dz;
                            if (distance >= oldAbsX + oldAbsZ) {
                                collision = 2;
                            }
                        }
                    }
                }
            }
        }
    }
    return collision;
}

static WorldActor* FindCollidingActor(WorldActor* arg0) {
    WorldActor* hit;
    s32 rc;

    rc = 0;
    hit = NULL;
    if (D_8010AD3C != NULL) {
        if (D_8010AD3C->actorType != 0xD || WmGetWmId() != 0) {
            hit = D_8010AD38;
            while (hit != NULL) {
                rc = func_800AA304(D_8010AD3C, hit);
                if (rc != 0) {
                    break;
                }
                hit = hit->next;
            }
            if (hit != NULL) {
                D_8010AD3C->collide = hit;
            }
        }
    }
    return rc < 2 ? hit : NULL;
}

static WorldActor* func_800AA640(void) {
    WorldActor* actor;

    actor = FindCollidingActor(D_8010AD3C);
    if (actor) {
        func_800AA1B8();
    }
    return actor;
}

static WorldActor* WmGetActiveEntityCollidingActor(void) { return D_8010AD3C != NULL ? D_8010AD3C->collide : NULL; }

static void func_800AA6A4(void) {
    if (D_8010AD40 != NULL) {
        D_8010AD40->flags1 |= 2;
    }
}

static void func_800AA6D0(WorldChunkHeader* arg0) {
    SVECTOR sp20;
    s16 sp28;
    s16 sp2A;
    WorldActor* var_s0;

    for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
        if (var_s0 != D_8010AD40) {
            WmExtractLoopCoordsTopBottomParts(&var_s0->pos, &sp20, &sp28, &sp2A);
            if ((sp28 == arg0->x) && (sp2A == arg0->z)) {
                func_800A19FC(arg0, &sp20, var_s0->storedTris, &var_s0->unk42, 0, &var_s0->walkmesh, var_s0->actorType);
                if (!(var_s0->flags1 & 0x80)) {
                    var_s0->pos.vy = var_s0->unk42 + WmGetModelYOffset(var_s0->walkmesh, var_s0->actorType);
                }
                var_s0->flags1 |= 2;
            }
        }
    }

    UpdateZolomGroundHeight(arg0);
    func_800B1C80(arg0);
}

static void WmMoveActiveEntity(s32 arg0, s32 arg1) {
    if ((D_8010AD3C != NULL) && ((arg0 != 0) || (arg1 != 0))) {
        D_8010AD3C->pos.vx += arg0;
        D_8010AD3C->pos.vz += arg1;
        if (D_8010AD3C->pos.vx < 0) {
            D_8010AD3C->pos.vx = D_8010AD3C->pos.vx + 0x48000;
        }
        if (D_8010AD3C->pos.vx > 0x47FFF) {
            D_8010AD3C->pos.vx = D_8010AD3C->pos.vx - 0x48000;
        }
        if (D_8010AD3C->pos.vz < 0) {
            D_8010AD3C->pos.vz = D_8010AD3C->pos.vz + 0x38000;
        }
        if (D_8010AD3C->pos.vz > 0x37FFF) {
            D_8010AD3C->pos.vz = D_8010AD3C->pos.vz - 0x38000;
        }
        D_8010AD3C->flags1 |= 1;
    }
}

static void func_800AA8D8(s16 arg0, s16 arg1, s16 arg2) {
    D_8010AD44 = arg0;
    D_8010AD48 = arg1;
    D_8010AD4C = arg2;
}

static const SVECTOR D_800A0260;

s32 WmGetHorizonCurveDrop(s32 x, s32 z) {
    SVECTOR pos;
    s32 otz;
    s32 sxy;
    s16 sx;

    pos = D_800A0260;
    WmSetTranslationVectorInScreenSpace(&pos);
    pos.vx = x;
    pos.vy = 0;
    pos.vz = z;
    gte_ldv0(&pos);
    gte_rtps();
    gte_stszotz(&otz);
    gte_stsxy2(&sxy);
    sx = sxy;
    otz -= func_800A32F4();
    otz = otz > 0 ? ((otz * otz) >> 12) + ((sx * sx) >> 10) : 0;
    return otz >> 2;
}

static s32 WmGetBuggyMoveAnimationId(u8* arg0) {
    s32 prev;
    s32 event;

    prev = D_80109D70;
    event = WmGetPcEntityTerrainId();
    switch (D_80109D70) {
    case 1:
        if (event == 0xB) {
            D_80109D70 = 2;
        }
        break;
    case 2:
        if (*arg0 >= 6) {
            D_80109D70 = 3;
        }
        break;
    case 3:
        if (event != 4 && event != 0xB) {
            D_80109D70 = 4;
        }
        break;
    case 4:
        if (*arg0 >= 6) {
            D_80109D70 = 1;
        }
        break;
    default:
        D_80109D70 = 1;
        break;
    }
    if (D_80109D70 != prev) {
        *arg0 = 0;
    }
    return D_80109D70;
}

#define WM_MODEL_ANIMS(model) ((FieldModelAnimation*)((model)->modelData + (model)->animationOffset))

// Updates the model of one actor for this frame: picks the animation from the distance moved, places the model
// (and the model it rides) relative to the camera centre, advances the frame and keeps the shadow offset in the
// pads of the actor's POLY_FT4. `d` holds the z distance first and the model height later.
void func_800AAB18(WorldActor* actor) {
    VECTOR center;
    SVECTOR rot;
    VECTOR normal;
    FieldModelEntry* model;
    FieldModelEntry* riderModel;
    POLY_FT4* prim;
    s32 dist;
    s32 dx;
    s32 dz;
    s32 d;
    s32 drop;
    s16 animId;
    u8 frame;

    if (actor->flags1 & 8) {
        actor->flags1 &= ~2;
    }
    if (!actor || !D_8010AD40 || !(actor->flags1 & 2)) {
        return;
    }
    model = WmGetModelDataByModelId(actor->actorType);
    if (!model) {
        actor->flags1 &= ~2;
        return;
    }
    riderModel = NULL;
    if (actor->riding) {
        riderModel = WmGetModelDataByModelId(actor->riding->actorType);
        if (!riderModel) {
            actor->riding->flags1 &= ~2;
            return;
        }
    }
    dist = 0;
    if (actor->animId) {
        animId = actor->animId < 0 ? 0 : actor->animId;
    } else {
        dx = actor->pos.vx - actor->altPos.vx;
        if (dx <= 0) {
            dx = actor->altPos.vx - actor->pos.vx;
        }
        if (dx > 0x23FFF) {
            dx = 0x48000 - dx;
        }
        d = actor->pos.vz - actor->altPos.vz;
        if (d <= 0) {
            d = actor->altPos.vz - actor->pos.vz;
        }
        if (d > 0x1BFFF) {
            d = 0x38000 - d;
        }
        dist = dx * dx + d * d;
        animId = dist >= 100;
        if (actor->actorType == 6) {
            actor->unk58 = (actor == D_8010AD40) << 5;
            animId = dist ? WmGetBuggyMoveAnimationId(&actor->unk53) : 0;
        } else if (WmIsModelIdInMask(0x2000, actor->actorType)) {
            if (dist > 0) {
                actor->unk58 = 0x20;
            } else {
                actor->unk58 = 0;
            }
        }
    }
    model->kawaiType = -1;
    if (animId >= model->animationCount) {
        animId = model->animationCount - 1;
    }
    if (actor->unk53 >= WM_MODEL_ANIMS(model)[animId].frameCount) {
        actor->unk53 = actor->flags1 & 0x20 ? WM_MODEL_ANIMS(model)[animId].frameCount - 1 : 0;
    }
    dz = 0;
    dx = 0;
    rot.vx = rot.vy = rot.vz = 0;
    drop = 0;
    if ((actor->flags1 & 0x80) && actor == D_8010AD40) {
        model->rotationX = D_8010AD44 - 0x40;
        model->rotationY = 0;
        model->rotationZ = 0;
        model->translationX = 0;
        model->translationY = (actor->pos.vy - D_80116508) / 4;
        model->translationZ = 0;
        rot.vy = D_8010AD48 + actor->unk3C + actor->unk3E;
        rot.vz = D_8010AD4C;
    } else {
        func_800A6B8C(&center);
        dx = actor->pos.vx - center.vx;
        if (dx < -0x24000) {
            dx += 0x48000;
        } else if (dx > 0x23FFF) {
            dx -= 0x48000;
        }
        model->translationX = dx / 4;
        dz = actor->pos.vz - center.vz;
        if (dz < -0x1C000) {
            dz += 0x38000;
        } else if (dz > 0x1BFFF) {
            dz -= 0x38000;
        }
        model->translationZ = dz / 4;
        if (actor != D_8010AD40) {
            drop = WmGetHorizonCurveDrop(dx, dz);
        }
        d = actor->pos.vy - D_80116508 + actor->yOffset;
        model->translationY = (d - drop) / 4;
        *(u8*)&model->rotationX = 0xC0;
        model->rotationY = (actor->unk3C + (s16)actor->unk3E) >> 4;
        model->rotationZ = 0;
    }
    if (riderModel) {
        riderModel->translationX = model->translationX;
        riderModel->translationY = model->translationY;
        riderModel->translationZ = model->translationZ;
        riderModel->rotationX = model->rotationX;
        riderModel->rotationY = model->rotationY;
        riderModel->rotationZ = model->rotationZ;
    }
    if (actor->actorType == 6) {
        frame = actor->unk53;
        if (D_8010AD40->actorType == actor->actorType && (D_8010AD40->flags1 & 1)) {
            func_800A8898(&normal);
            D_8010AD54 = (D_8010AD54 * 3 - ((s16 (*)(s32, s32))WmGetRotFromVector)(normal.vz, -normal.vy)) >> 2;
            D_8010AD58 = (D_8010AD58 * 3 - ((s16 (*)(s32, s32))WmGetRotFromVector)(normal.vx, -normal.vy)) >> 2;
        }
        rot.vx = D_8010AD54;
        rot.vz = D_8010AD58;
        WmUpdateModelByAnimationFrame(model, actor, animId, frame, &rot);
    } else {
        WmUpdateModelByAnimationFrame(model, actor, animId, actor->unk53, &rot);
    }
    if (riderModel) {
        if (actor->actorType == 3) {
            if (actor->riding) {
                WmUpdateModelByAnimationFrame(riderModel, NULL, 0, actor->riding->unk53, &rot);
            }
        } else {
            WmUpdateModelByAnimationFrame(riderModel, NULL, animId ? 3 : 2, actor->unk53, &rot);
        }
    }
    func_800B45DC(actor, actor->flags1 & 1);
    if (actor->unk58 >> 4) {
        actor->unk53 += (actor->unk59 += D_8011650C) / (actor->unk58 >> 4);
        actor->unk59 %= actor->unk58 >> 4;
    }
    if (actor->actorType == 3) {
        if (actor->flags1 & 0x80) {
            actor->unk58 = 0x20;
        } else if (actor->unk58) {
            actor->unk58++;
        }
        if (dist >= 200 && actor->riding) {
            if (++actor->riding->unk53 >= WM_MODEL_ANIMS(riderModel)->frameCount) {
                actor->riding->unk53 = 0;
            }
        }
    } else if (actor->actorType == 5) {
        if (actor == D_8010AD40) {
            actor->unk58 = 0x20;
        } else if (actor->unk58) {
            actor->unk58++;
        }
    }
    prim = &actor->prims[WmGetCurrRenderBufferId()];
    rot.vx = rot.vz = 0;
    if (actor->actorType == 3) {
        rot.vx = -10;
        rot.vz = 80;
    } else if (actor->actorType == 11) {
        rot.vz = -360;
    }
    WmRotateVectorByYAngle(&rot, actor->unk3C + actor->unk3E + func_800A1DC0() * 4);
    prim->pad1 = dx + rot.vx;
    actor->unk48 = actor->unk42 - drop;
    prim->pad2 = dz + rot.vz;
}

static void func_800AB36C(SVECTOR* arg0) {
    if (arg0 != NULL) {
        arg0->vy = 0;
        arg0->vx = (u16)D_8010AD54;
        arg0->vz = (u16)D_8010AD58;
    }
}

void func_800AB398(WorldActor* arg0) {
    if (!arg0) {
        return;
    }
    if (!D_8010AD40) {
        return;
    }
    if (!(arg0->flags1 & 2)) {
        return;
    }
    if ((WmIsModelIdInMask(7, arg0->actorType) != 0 && (arg0->animId < 2 || arg0->animId > 5) ||
         func_800A92F8(arg0->actorType) != 0) &&
        (arg0 != D_8010AD40 || D_8010AD5C == 0) && ((0x311B6F05 >> (arg0->walkmesh & 0x1F)) & 1)) {
        func_800B5C7C(arg0);
    } else if (arg0->actorType == 3 || arg0->actorType == 0xB) {
        func_800B5C7C(arg0);
    }
}

void func_800AB48C(WorldActor* arg0) {
    if ((arg0->collide != NULL) && ((arg0->flags1 & 1) || (arg0->collide->flags1 & 1))) {
        arg0->collide = NULL;
    }
    arg0->altPos = arg0->pos;
}

static void WmPrepareEntities(void) {
    WorldActor* var_s0;

    for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
        func_800AB48C(var_s0);
    }
    for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
        var_s0->flags1 &= 0xF8;
    }
}

static void func_800AB570(void) {
    WorldActor* var_s0;

    for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
        func_800AAB18(var_s0);
    }
    for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
        func_800AB398(var_s0);
    }
}

void WmScriptInitVariables(WorldScriptData* data) {
    s32 i;

    D_8010AD68 = data;
    D_8010AD6C = data->scr;
    D_8010AD90 = D_8010AD70;
    D_8010AD94[0] = Savemap.memory_bank_1;
    D_8010AD94[1] = D_8010AD94[2] = D_8010AD94[3] = D_8010ADA4;
    D_8010ADE4 = NULL;
    D_8010ADF0 = 0;
    D_8010ADEC = 0;
    D_8010ADE8 = 0;
    for (i = 0; i < 64; i++) {
        D_8010ADA4[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        D_8010ADF4[i].vx = D_8010ADF4[i].vy = D_8010ADF4[i].vz = 0;
    }
    D_8010AE24[0] = D_8010AE24[1] = 0;
    D_8010AE2C[0] = D_8010AE2C[1] = 0;
    D_8010AE34.vx = D_8010AE34.vy = D_8010AE34.vz = 0;
}

// pushes execution of given script to player's execution stack
static void WmScriptRunFunction(s32 arg0, s32 arg1) {
    WorldScriptBSTEntry* var_a0;
    WorldScriptFrame* temp_a1;
    s32 var_s2;
    s32 var_v1;

    var_s2 = 0;
    if (D_8010AD3C != NULL && (D_8010AD3C->scriptPriority < arg1 || (D_8010AD3C->scriptPriority == arg1 && arg1 == 3) ||
                               D_8010AD3C->scriptIdx == 0)) {
        if (D_8010AD3C->scriptCallDepth >= 4) {
            func_800A0B40(0x41);
        }
        if (D_8010AD3C->scriptIdx != 0) {
            temp_a1 = &D_8010AD3C->scriptStack[D_8010AD3C->scriptCallDepth++];
            temp_a1->scriptIdx = D_8010AD3C->scriptIdx;
            temp_a1->waitFrames = D_8010AD3C->waitFrames;
            var_s2 = 1;
            temp_a1->scriptPriority = D_8010AD3C->scriptPriority;
        }

        for (var_v1 = 0x40, var_a0 = &D_8010AD68->bst[0x80]; var_v1 != 0; var_v1 >>= 1) {
            if (var_a0->unk0 == arg0) {
                break;
            }
            if (var_a0->unk0 < arg0) {
                var_a0 += var_v1;
            } else {
                var_a0 -= var_v1;
            }
        }

        if (var_a0->unk0 == arg0) {
            D_8010AD3C->scriptIdx = var_a0->unk2;
            D_8010AD3C->scriptPriority = arg1;
        } else {
            D_8010AD3C->scriptIdx = 0;
            D_8010AD3C->scriptPriority = 0;
        }
        if (var_s2 != 0 && D_8010AD3C->scriptIdx == 0) {
            temp_a1 = &D_8010AD3C->scriptStack[--D_8010AD3C->scriptCallDepth];
            D_8010AD3C->scriptIdx = temp_a1->scriptIdx;
            D_8010AD3C->waitFrames = temp_a1->waitFrames;
            D_8010AD3C->scriptPriority = temp_a1->scriptPriority;
        }
    }
}

void WmScriptDisableForPcEntity(s32 arg0) {
    if (D_8010AD40 != NULL) {
        if (arg0 != 0) {
            D_8010AD40->flags1 = D_8010AD40->flags1 | 0x10;
        } else {
            D_8010AD40->flags1 = D_8010AD40->flags1 & 0xEF;
        }
    }
}

static void func_800AB92C(s32 arg0) {
    s32 var_a1;
    s32 var_a0;

    if (D_8010AD3C != NULL) {
        var_a1 = arg0 - 2;
        if (!(D_8010AD3C->flags1 & 0x10)) {
            var_a0 = arg0 & 0xFF;
            if (var_a1 < 0) {
                var_a1 = 0;
            }
            if (var_a1 > 3) {
                var_a1 = 3;
            }
            WmScriptRunFunction(var_a0, var_a1);
        }
    }
}

static void func_800AB988(s32 arg0, s32 arg1) {
    s32 var_a1;
    s32 tmp0;
    s32 tmp1;
    s32 tmp2;

    WmSetActiveEntityWithModelId(arg0);
    if (D_8010AD3C != NULL) {
        var_a1 = arg1 - 2;
        if (!(D_8010AD3C->flags1 & 0x10)) {
            tmp0 = (arg0 << 8) & 0x3F00;
            tmp1 = (arg1 & 0xFF) | 0x4000;
            tmp2 = tmp0 | tmp1;
            if (var_a1 < 0) {
                var_a1 = 0;
            }
            if (var_a1 > 3) {
                var_a1 = 3;
            }
            WmScriptRunFunction(tmp2, var_a1);
        }
    }
}

void func_800ABA18(s32 arg0) {
    s32 var_a1;
    s32 var_a0;

    D_8010AD3C = &D_80109D74;
    if (arg0 == 1) {
        D_8010ADEC = arg0;
    }
    var_a1 = arg0 - 2;
    var_a0 = arg0 & 0xFF;
    if (var_a1 < 0) {
        var_a1 = 0;
    }
    if (var_a1 >= 4) {
        var_a1 = 3;
    }
    WmScriptRunFunction(var_a0, var_a1);
}

static void func_800ABA78(s16 arg0, s16 arg1) {
    s16 sp10;
    s16 sp12;
    s32 tmp0;
    s32 tmp1;

    D_8010AD3C = &D_80109D74;
    WmExtractLoopCoordsTopBottomParts(&D_8010AD40->pos, NULL, &sp10, &sp12);
    tmp0 = ((((sp12 * 0x24) + sp10) * 0x10) & 0x3FF0);
    tmp1 = (((arg0 + (arg1 * 5)) & 0xF) | 0x8000);
    WmScriptRunFunction(tmp0 | tmp1, 3);
}

static const SVECTOR D_800A0260 = {0, 0, 0, 0};

static s32 WmScriptPopStack(void) {
    s32 var_s0;
    u8* temp_s0;

    var_s0 = 0;
    if (&D_8010AD70[0] >= D_8010AD90--) {
        func_800A0B40(0x3E);
    }

    if ((D_8010AD90->unk4 & 3) < 3) {
        switch (D_8010AD90->unk4 & ~3) {
        case 0x110:
            var_s0 = D_8010AD90->unk0;
            break;
        case 0x114:
            var_s0 = D_8010AD94[D_8010AD90->unk4 & 3][D_8010AD90->unk0 >> 3] >> (D_8010AD90->unk0 & 7) & 1;
            break;
        case 0x118:
            var_s0 = D_8010AD94[D_8010AD90->unk4 & 3][D_8010AD90->unk0];
            break;
        case 0x11C:
            temp_s0 = &D_8010AD94[D_8010AD90->unk4 & 3][D_8010AD90->unk0];
            if ((s32)temp_s0 & 1) {
                func_800A0B40(0x3F);
            }
            var_s0 = *(s16*)temp_s0;
        }
    } else {
        switch (D_8010AD90->unk0) {
        case 0: // Active actor X-chunk
            var_s0 = D_8010AD3C->pos.vx >> 0xD;
            break;
        case 1: // Active actor Y-chunk
            var_s0 = D_8010AD3C->pos.vz >> 0xD;
            break;
        case 2: // Active actor X coord within chunk
            var_s0 = D_8010AD3C->pos.vx & 0x1FFF;
            break;
        case 3: // Active actor Y coord within chunk
            var_s0 = D_8010AD3C->pos.vz & 0x1FFF;
            break;
        case 4: // Active actor direction (0-255)
            var_s0 = (D_8010AD3C->direction >> 4) & 0xFF;
            break;
        case 5: // Scenario parameter when entering WM from a field (see opcode
                // 0x318)
            var_s0 = func_800B785C();
            break;
        case 6: // Field ID of "wm" field that jumped to the WM
            var_s0 = func_800B786C();
            break;
        case 7: // Map options (eg. minimap & camera settings)
            var_s0 = WmGetCamViewAndMode();
            break;
        case 8: // Model ID of the player actor
            var_s0 = WmGetModelIdFromPcEntity();
            break;
        case 15: // Active Actor Model ID
            var_s0 = D_8010AD3C->actorType;
            break;
        case 9: // Current wild chocobo rating
            var_s0 = func_800B7B2C();
            break;
        case 10: // Player is currently riding a chocobo?
            var_s0 = func_800B7B3C();
            break;
        case 11: // Battle result - whether player escaped last battle (1: place
                 // party on the stables side, 0: place party on the cave side)
            var_s0 = func_800B0800();
            break;
        case 12: // Prompt window result
            var_s0 = WmDialogGetAskResult();
            break;
        case 13: // Script index of current mesh triangle of active actor
            var_s0 = (D_8010AD3C->walkmesh >> 5) & 7;
            break;
        case 14: // Player party member model ID (0=Cloud, 1=Tifa, 2=Cid)
            var_s0 = WmGetPcCharModelIdFromParty();
            break;
        case 16: // Random byte
            var_s0 = func_800ADFC0();
            break;
        case 17:
            var_s0 = D_8010AE24[0];
            break;
        case 18:
            var_s0 = D_8010AE24[1];
            break;
        case 19:
            var_s0 = D_8010AE2C[0];
            break;
        case 20:
            var_s0 = D_8010AE2C[1];
        }
    }
    return var_s0;
}

// executed during script opcode 0xE0 (write bank)
static void WmScriptWriteBank(s32 arg0) {
    Unk8010AD70* temp_v1;
    s32 temp_a0;
    s32 var_v0;
    u8* temp_s0;

    if (&D_8010AD70[0] >= D_8010AD90--) {
        func_800A0B40(0x3E);
    }

    temp_s0 = D_8010AD94[D_8010AD90->unk4 & 3];
    switch (D_8010AD90->unk4 & ~3) {
    case 0x114:
        temp_s0 = &temp_s0[D_8010AD90->unk0 >> 3];
        temp_a0 = 1 << (D_8010AD90->unk0 & 7);
        *temp_s0 &= ~temp_a0;
        var_v0 = *temp_s0;
        if (arg0 != 0) {
            var_v0 |= temp_a0;
        }
        *temp_s0 = var_v0;
        break;
    case 0x118:
        temp_s0[D_8010AD90->unk0] = (u8)arg0;
        break;
    case 0x11C:
        temp_s0 = &temp_s0[D_8010AD90->unk0];
        if ((s32)temp_s0 & 1) {
            func_800A0B40(0x3F);
        }
        *(u16*)temp_s0 = arg0;
        break;
    default:
        func_800A0B40(0x40);
        break;
    }
    D_8010AD90->unk0 = arg0;
    D_8010AD90->unk4 = 0x110;
    D_8010AD90++;
}

/*
 * script opcodes are documented at
 * http://wiki.ffrtt.ru/index.php/FF7/WorldMap_Module/Script/Opcodes
 */

// script opcode 0x0XX, arithmetic and writing to memory
void WmScriptOpcode000Handle(u16 arg0) {
    VECTOR sp10;
    Unk8010AD70* temp_s0_17;
    WorldActor* temp_s0_16;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    switch (arg0) {
    case 0x15: // pop A push -A
        D_8010AD90->unk0 = -WmScriptPopStack();
        break;
    case 0x17: // pop A, push ~A
        D_8010AD90->unk0 = WmScriptPopStack() == 0;
        break;
    case 0x30: // pop A, B, push B * A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() * temp_s0;
        break;
    case 0x40: // pop A, B, push B + A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() + temp_s0;
        break;
    case 0x41: // pop A, B, push B - A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() - temp_s0;
        break;
    case 0x60: // pop A, B, push B < A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() < temp_s0;
        break;
    case 0x61: // pop A, B, push B > A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = temp_s0 < WmScriptPopStack();
        break;
    case 0x62: // pop A, B, push B <= A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = temp_s0 >= WmScriptPopStack();
        break;
    case 0x63: // pop A, B, push B >= A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() >= temp_s0;
        break;
    case 0x70: // pop A, B, push B == A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() == temp_s0;
        break;
    case 0x71: // pop A, B, push B != A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() != temp_s0;
        break;
    case 0x50: // pop A, B, push B << A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() << temp_s0;
        break;
    case 0x51: // pop A, B, push B >> A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() >> temp_s0;
        break;
    case 0x80: // pop A, B, push B & A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() & temp_s0;
        break;
    case 0xA0: // pop A, B, push B | A
        temp_s0 = WmScriptPopStack();
        D_8010AD90->unk0 = WmScriptPopStack() | temp_s0;
        break;
    case 0xB0: // pop A, B, push B && A
        temp_s0 = WmScriptPopStack();
        var_v0 = WmScriptPopStack();
        D_8010AD90->unk0 = var_v0 && temp_s0;
        break;
    case 0xC0: // pop A, B, push B || A
        temp_s0 = WmScriptPopStack();
        var_v0 = WmScriptPopStack();
        D_8010AD90->unk0 = var_v0 || temp_s0;
        break;
    case 0xE0: // pop A, write bank
        WmScriptWriteBank(WmScriptPopStack());
        break;
    case 0x18: // "push distance from active entity to point"
        func_800AF1A8(WmScriptPopStack(), -1);
        WmGetPosFromActiveEntity(&sp10);
        D_8010AD90->unk0 = WmGetDistanceToActivePoint(&sp10) >> 5;
        break;
    case 0x19: // "push distance from active entity to entity by model id"
        temp_s0_16 = D_8010AD3C;
        D_8010AD90->unk0 = 0;
        if (WmSetActiveEntityWithModelId(WmScriptPopStack()) != 0) {
            D_8010AD90->unk0 = WmGetDistanceBetweenPoints(&D_8010AD3C->pos, &temp_s0_16->pos) >> 4;
        }
        D_8010AD3C = temp_s0_16;
        break;
    case 0x1A: // unused and undocumented
        temp_v0 = WmScriptPopStack();
        temp_s0_17 = D_8010AD90;
        sp10 = D_8010AD3C->pos;
        sp10.vy = 0;
        if (temp_v0 >= 0 && temp_v0 < 3) {
            // not going to bother with the struct at 8010ADF4 yet, as it may be
            // unused
            temp_s0_17->unk0 = WmGetDistanceBetweenPoints(&sp10, &D_8010ADF4[temp_v0]) >> 4;
        } else {
            temp_s0_17->unk0 = 0;
        }
        break;
    case 0x1B: // "push direction from active entity to point"
        func_800AF1A8(WmScriptPopStack(), -1);
        WmGetPosFromActiveEntity(&sp10);
        D_8010AD90->unk0 = (func_800AF9A0(&sp10) << 0x10) >> 0x14;
        break;
    }
    D_8010AD90->unk4 = 0x110;
    D_8010AD90++;
}

// script opcode 0x1XX, push value to stack
void WmScriptOpcode100Handle(u16 arg0) {
    if (arg0 == 0x100) { // reset stack. unused?
        D_8010AD90 = D_8010AD70;
        return;
    }
    if (D_8010AD90 == NULL || D_8010ADE4 == NULL) {
        func_800A0B40(0x3D);
    }
    D_8010AD90->unk4 = arg0;
    (D_8010AD90++)->unk0 = D_8010AD6C[D_8010ADE4->scriptIdx++];
}

// script opcode 0x2XX, flow control
s32 WmScriptOpcode200Handle(u16 arg0) {
    WorldActor* var_s0;
    WorldScriptFrame* temp_v0_4;
    s32 var_v0;
    s16 temp_s0;

    var_v0 = 0;
    switch (arg0) {
    case 0x200: // jump
        temp_s0 = D_8010AD6C[D_8010ADE4->scriptIdx++];
        D_8010ADE4->scriptIdx = temp_s0;
        break;
    case 0x201: // pop A, jump if ~A
        temp_s0 = D_8010AD6C[D_8010ADE4->scriptIdx++];
        if (WmScriptPopStack() == 0) {
            D_8010ADE4->scriptIdx = temp_s0;
        }
        break;
    case 0x203: // return
        if (D_8010ADE4->scriptCallDepth != 0) {
            temp_v0_4 = &D_8010ADE4->scriptStack[--D_8010ADE4->scriptCallDepth];
            D_8010ADE4->scriptIdx = temp_v0_4->scriptIdx;
            D_8010ADE4->waitFrames = temp_v0_4->waitFrames;
            D_8010ADE4->scriptPriority = temp_v0_4->scriptPriority;
            break;
        }
        D_8010ADE4->scriptIdx = D_8010ADE4->scriptPriority = 0;
        if (D_8010ADEC != 0) {
            if (D_8010ADE4 == &D_80109D74) {
                for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
                    func_800AB988(var_s0->actorType, 1);
                }
            }
        } else {
            if (D_8010ADE4 == &D_80109D74) {
                func_800ABA18(2);
            } else {
                func_800AB988(D_8010ADE4->actorType, 2);
            }
        }
        var_v0 = 1;
        break;
    default: // run function number (opcode - 0x204)
        D_8010ADE4->scriptCallModel = WmScriptPopStack();
        if (D_8010ADE4->scriptCallModel < 0x40) {
            func_800AB988(D_8010ADE4->scriptCallModel, arg0 - 0x204);
        } else {
            D_8010ADE4->scriptCallModel = D_8010AD3C->actorType;
            func_800AB92C(arg0 - 0x204);
        }
        var_v0 = 1;
    }
    return var_v0;
}

static s16 WmGetRotFromEntityToEntity(VECTOR* arg0, VECTOR* arg1);
static void WmSetActivePointMeshCoords(u32 arg0, u32 arg1);
static void WmSetActivePointCoordsInMesh(s32 arg0, s32 arg1);
static void func_800AF304(s32 arg0);
static void func_800AF2E4(s32 arg0);
static void func_800B64D8(u32 arg0);
static void func_800B075C(void);
static void func_800B77F4(s32 arg0);
static void func_800BBC4C(void);
static void func_800B2F94(s32 arg0);
static void func_800BC1BC(s32 arg0);
static void func_800B57C0(s32 arg0);
static void func_800AF0A0(s32 arg0);
static void WmDialogSetPosAndSizeForId0(SVECTOR* arg0);
static s32 WmDialogSetWindowWithId0ToClose(void);
static s32 WmDialogIsWindowWithId0Showing(void);
static s32 func_800B2FA4(void);
static s32 func_800B2FD0(void);
#ifdef PLATFORM_PSYZ
// The PS1 build calls these with no prototype in scope: the arguments are not
// narrowed to u8 or s16 at the call.
static void WmSetActivePointColour(u8 arg0, u8 arg1, u8 arg2);
static void WmSetActivePointSkyColour(u8 arg0, u8 arg1, u8 arg2);
static void func_800AF364(u8 arg0, u8 arg1, u8 arg2);
static void func_800B579C(s32 arg0, u8 arg1, u8 arg2, u8 arg3);
static void WmDialogSetModeAndPermanencyForId0(s16 arg0, s16 arg1);
static void WmDialogSetMessageToShowForId0(u8 arg0);
static void WmDialogSetAskToShowForId0(s32 arg0, s16 arg1, s16 arg2);
#endif

// script opcode 0x3XX, system ops / misc
s32 WmScriptOpcode300Handle(u16 opcode) {
    SVECTOR vec;
    SVECTOR rect;
    VECTOR pos;
    WorldActor* actor;
    s32 val;
    s32 arg1;
    s32 arg2;
    s32 speed;
    s32 low;
    s32 high;

    if (D_8010AD3C == NULL) {
        func_800A0B40(0x43);
    }
    switch (opcode) {
    case 0x300: // create entity by model id
        val = WmScriptPopStack();
        if (!WmSetActiveEntityWithModelId(val)) {
            WmInsertInEntityStructList();
            WmInitActiveEntityStruct(val);
            func_800AB988(val, 0);
        }
        break;
    case 0x343:
        WmScriptPushToStoreStack(D_8010AD3C->actorType);
        actor = D_8010AD3C;
        WmUnlinkEntityFromAll(actor);
        val = WmScriptPopStack();
        if (!WmSetActiveEntityWithModelId(val)) {
            WmInsertInEntityStructList();
            WmInitActiveEntityStruct(val);
        }
        D_8010AD3C->riding = actor;
        D_8010AD3C->flags1 |= 2;
        break;
    case 0x302:
        WmSetActiveEntityAsPcEntity();
        func_800A31C0(D_8010AD40->direction);
        break;
    case 0x330:
        WmSetActiveEntityWithModelId(WmScriptPopStack());
        break;
    case 0x346:
        D_8010AD3C->actorType = WmScriptPopStack();
        break;
    case 0x307:
#ifdef PLATFORM_PSYZ
        NativeTraceWorldScriptControl(D_8010ADE4->actorType, D_8010ADE4->scriptIdx);
#endif
        func_800A2108(WmScriptPopStack(), 3);
        break;
    case 0x336:
        D_8010AD3C->horizontalSpeed = WmScriptPopStack();
        D_8010AD3C->flags1 |= 0x40;
        break;
    case 0x303:
        D_8010AD3C->horizontalSpeed = WmScriptPopStack();
        D_8010AD3C->flags1 &= ~0x40;
        break;
    case 0x304:
        D_8010AD3C->facing = D_8010AD3C->direction = (WmScriptPopStack() * 16) & 0xFF0;
        if (D_8010AD3C == D_8010AD40) {
            func_800A31C0(D_8010AD3C->direction);
        }
        break;
    case 0x328:
        D_8010AD3C->facing = (WmScriptPopStack() * 16) & 0xFFF;
        break;
    case 0x333:
        actor = D_8010AD3C;
        val = WmScriptPopStack() * 16;
        if (D_8010AD3C != NULL && WmSetActiveEntityWithModelId(WmScriptPopStack())) {
            actor->direction = WmGetRotFromEntityToEntity(&actor->pos, &D_8010AD3C->pos) + val;
        }
        D_8010AD3C = actor;
        break;
    case 0x344:
        val = WmScriptPopStack();
        if ((u32)val < 3) {
            D_8010ADF4[val] = D_8010AD3C->pos;
            D_8010ADF4[val].vy = 0;
        }
        break;
    case 0x345:
        val = WmScriptPopStack();
        if ((u32)val < 3) {
            D_8010AD3C->facing = D_8010AD3C->direction = WmGetRotFromEntityToEntity(&D_8010AD3C->pos, &D_8010ADF4[val]);
        }
        break;
    case 0x308:
        arg1 = WmScriptPopStack();
        arg2 = WmScriptPopStack();
        low = D_8010AD3C->pos.vz & 0x1FFF;
        D_8010AD3C->pos.vx = (arg2 << 13) | (D_8010AD3C->pos.vx & 0x1FFF);
        D_8010AD3C->pos.vz = (arg1 << 13) | low;
        if (D_8010AD3C->pos.vx != D_8010AD3C->altPos.vx || D_8010AD3C->pos.vz != D_8010AD3C->altPos.vz) {
            D_8010AD3C->flags1 |= 1;
        }
        break;
    case 0x309:
        arg1 = WmScriptPopStack();
        arg2 = WmScriptPopStack();
        high = D_8010AD3C->pos.vz & ~0x1FFF;
        D_8010AD3C->pos.vx = (arg2 & 0x1FFF) | (D_8010AD3C->pos.vx & ~0x1FFF);
        D_8010AD3C->pos.vz = (arg1 & 0x1FFF) | high;
        if (D_8010AD3C->pos.vx != D_8010AD3C->altPos.vx || D_8010AD3C->pos.vz != D_8010AD3C->altPos.vz) {
            D_8010AD3C->flags1 |= 1;
        }
        break;
    case 0x347:
        actor = D_8010AD3C;
        if (actor != NULL && WmSetActiveEntityWithModelId(WmScriptPopStack())) {
            actor->pos = D_8010AD3C->pos;
            actor->altPos = D_8010AD3C->altPos;
            actor->flags1 |= 1;
        }
        D_8010AD3C = actor;
        break;
    case 0x30E:
        if (WmScriptPopStack()) {
            D_8010AD3C->flags1 &= ~0x20;
        } else {
            D_8010AD3C->flags1 |= 0x20;
        }
        D_8010AD3C->animId = WmScriptPopStack();
        D_8010AD3C->unk53 = 0;
        break;
    case 0x353:
        WmSetPcEntityPosAndAltPos(&D_8010AE34);
        break;
    case 0x30A:
        D_8010AD3C->verticalSpeed = WmScriptPopStack();
        break;
    case 0x30B:
        D_8010AD3C->yOffset = WmScriptPopStack();
        break;
    case 0x33A:
        D_8010AD3C->unk5F = WmScriptPopStack();
        D_8010AD3C->flags1 |= 0x80;
        break;
    case 0x34F:
        D_8010AD3C->pos.vy = WmScriptPopStack();
        D_8010AD3C->flags1 |= 0x80;
        break;
    case 0x30D:
        func_800AA1B8();
        break;
    case 0x30C:
        if (WmIsActiveEntitySeparateFromPcEntity()) {
            func_800BBD20(1);
        }
        break;
    case 0x31A:
        WmUnlinkActiveEntityFromAll();
        break;
    case 0x338:
        D_8010AD3C->flags1 &= ~8;
        break;
    case 0x339:
        D_8010AD3C->flags1 |= 8;
        break;
    case 0x348:
        arg1 = WmScriptPopStack();
        WmSetFadeIn(WmScriptPopStack(), arg1);
        break;
    case 0x33B:
        arg1 = WmScriptPopStack();
        WmSetFadeOut(WmScriptPopStack(), arg1);
        break;
    case 0x310:
        arg1 = WmScriptPopStack();
        func_800AF1A8(WmScriptPopStack(), arg1);
        break;
    case 0x311:
        arg1 = WmScriptPopStack();
        WmSetActivePointMeshCoords(WmScriptPopStack(), arg1);
        break;
    case 0x312:
        arg1 = WmScriptPopStack();
        WmSetActivePointCoordsInMesh(WmScriptPopStack(), arg1);
        break;
    case 0x313:
        arg2 = WmScriptPopStack();
        arg1 = WmScriptPopStack();
        WmSetActivePointColour(WmScriptPopStack(), arg1, arg2);
        break;
    case 0x314:
        func_800AF304(WmScriptPopStack());
        func_800AF2E4(WmScriptPopStack());
        break;
    case 0x315:
        arg2 = WmScriptPopStack();
        arg1 = WmScriptPopStack();
        WmSetActivePointSkyColour(WmScriptPopStack(), arg1, arg2);
        break;
    case 0x316:
        arg2 = WmScriptPopStack();
        arg1 = WmScriptPopStack();
        func_800AF364(WmScriptPopStack(), arg1, arg2);
        break;
    case 0x31C:
        func_800A1D54(WmScriptPopStack());
        break;
    case 0x31E:
        WmSetDesiredCamRot(WmScriptPopStack() * 16);
        break;
    case 0x32F:
        WmSetCamRot(WmScriptPopStack() * 16);
        break;
    case 0x31F:
        func_800A4494(WmScriptPopStack());
        break;
    case 0x329:
        func_800A44A4(WmScriptPopStack());
        break;
    case 0x32A:
        func_800A44B4(WmScriptPopStack());
        break;
    case 0x352:
        WmSetShaking(WmScriptPopStack());
        break;
    case 0x31D:
        func_800B64D8(WmScriptPopStack());
        break;
    case 0x320:
        func_800B075C();
        break;
    case 0x317:
        func_800B63E0(1);
        PlayMusicTrack(4);
        func_800A3F4C(WmScriptPopStack());
        break;
    case 0x355:
        func_800B77F4(WmScriptPopStack());
        break;
    case 0x32B:
        func_800B7C6C(WmScriptPopStack());
        break;
    case 0x318:
        arg1 = WmScriptPopStack();
        func_800A3EC8((WmScriptPopStack() << 8) | arg1);
        break;
    case 0x33D:
        WmRequestFieldLoad(WmScriptPopStack());
        break;
    case 0x319:
        WmSetCamViewAndMode(WmScriptPopStack());
        break;
    case 0x305:
        D_8010ADE4->waitFrames = WmScriptPopStack();
        break;
    case 0x331:
        func_800BBC4C();
        break;
    case 0x33C:
        WmSubmarineFloatToPlanet();
        break;
    case 0x335:
        func_800A8D58();
        break;
    case 0x354:
        if (WmScriptPopStack()) {
            D_8010AD3C->flags1 &= ~0x10;
        } else {
            D_8010AD3C->flags1 |= 0x10;
        }
        break;
    case 0x332:
        D_8010AD3C->flags1 |= 0x10;
        func_800B2F94(3);
        break;
    case 0x337:
        func_800BC1BC(WmScriptPopStack());
        break;
    case 0x34B:
        val = WmScriptPopStack();
        func_800A45E4(val);
        WmApplyModelLightingById(0x13, val);
        break;
    case 0x34C:
        WmApplyModelLightingById(0xD, WmScriptPopStack() + 5);
        break;
    case 0x321:
        if (D_8010AD3C != NULL) {
            func_800AF1A8(WmScriptPopStack(), -1);
            WmGetPosFromActiveEntity(&pos);
            D_8010AD3C->facing = D_8010AD3C->direction = D_8010AD3C->unk3C = func_800AF9A0(&pos);
            D_8010AD3C->unk3E = 0;
        }
        break;
    case 0x349:
        WmSetWorldProgress(WmScriptPopStack());
        break;
    case 0x34A:
        func_800B5314(D_8010AD3C, WmScriptPopStack());
        break;
    case 0x34D:
        arg2 = WmScriptPopStack();
        arg1 = WmScriptPopStack();
        val = WmScriptPopStack();
        if (D_8010AD3C != NULL) {
            func_800B579C(val, D_8010AD3C->actorType, arg1, arg2);
        }
        break;
    case 0x34E:
        func_800B57C0(WmScriptPopStack());
        break;
    case 0x350:
        func_800AF0A0(WmScriptPopStack());
        break;
    case 0x33E:
        func_800B63E0(1);
        val = WmScriptPopStack();
        PlayMusicTrack(val);
        if (val) {
            func_800B63E0(0);
        }
        break;
    case 0x351:
        WmSetMusicVolume(WmScriptPopStack());
        break;
    case 0x324:
        rect.pad = WmScriptPopStack();
        rect.vz = WmScriptPopStack();
        rect.vy = WmScriptPopStack();
        rect.vx = WmScriptPopStack();
        WmDialogSetPosAndSizeForId0(&rect);
        break;
    case 0x32C:
        arg1 = WmScriptPopStack();
        WmDialogSetModeAndPermanencyForId0(WmScriptPopStack(), arg1);
        break;
    case 0x325:
        WmDialogSetMessageToShowForId0((s16)WmScriptPopStack());
        break;
    case 0x326:
        arg2 = WmScriptPopStack();
        arg1 = WmScriptPopStack();
        WmDialogSetAskToShowForId0((s16)WmScriptPopStack(), (s16)arg1, (s16)arg2);
        break;
    case 0x327:
        if (WmDialogGetAskResult() < 0 && D_8010ADEC == 0) {
            D_8010AD3C->scriptIdx--;
            return 1;
        }
        break;
    case 0x32D:
        if (D_8010ADEC == 0) {
            val = WmDialogSetWindowWithId0ToClose();
            D_8010AD3C->scriptIdx -= val;
            return val;
        }
        break;
    case 0x32E:
        if (D_8010ADEC == 0) {
            val = WmDialogIsWindowWithId0Showing();
            D_8010AD3C->scriptIdx -= val;
            return val;
        }
        break;
    case 0x334:
        if (D_8010ADEC == 0) {
            actor = D_8010AD3C;
            WmSetActiveEntityWithModelId(D_8010ADE4->scriptCallModel);
            val = D_8010AD3C->scriptPriority != 0;
            D_8010AD3C = actor;
            actor->scriptIdx -= val;
            return val;
        }
        break;
    case 0x33F:
        func_800A82DC();
        break;
    case 0x341:
        if (D_8010ADEC == 0) {
            val = func_800B2FA4() == 0;
            D_8010ADE4->scriptIdx -= val;
            return val;
        }
        break;
    case 0x340:
        func_800B271C(WmScriptPopStack());
        break;
    case 0x342:
        if (D_8010ADEC == 0) {
            val = func_800B2FD0();
            D_8010ADE4->scriptIdx -= val;
            return val;
        }
        break;
    case 0x306: // wait
        if (D_8010ADE8 != 0) {
            D_8010ADE4->scriptIdx--;
            return 1;
        }
        if (--D_8010ADE4->waitFrames != 0) {
            D_8010ADE4->scriptIdx--;
        } else {
            D_8010ADE8 = 1;
        }
        vec.vx = vec.vy = 0;
        speed = D_8010AD3C->horizontalSpeed;
        if (D_8010AD3C->flags1 & 0x40) {
            speed *= 16;
        }
        vec.vz = speed;
        WmRotateVectorByYAngle(&vec, D_8010AD3C->facing);
        WmMoveActiveEntity(vec.vx, vec.vz);
        D_8010AD3C->yOffset -= D_8010AD3C->verticalSpeed;
        D_8010AD3C->pos.vy += D_8010AD3C->unk5F;
        return D_8010ADE4->waitFrames != 0;
    }
    return 0;
}

void WmScriptRunOne(WorldActor* arg0) {
    s32 var_a1;
    s32 var_s0;
    u16 temp_a0;
    u16 temp_v0;

    D_8010ADE8 = 0;
    if (D_8010ADE4->scriptIdx != 0) {
        var_s0 = 0;
        do {
            temp_a0 = D_8010AD6C[D_8010ADE4->scriptIdx++];
            if (temp_a0 < 0x100) {
                WmScriptOpcode000Handle(temp_a0);
            } else if (temp_a0 < 0x200) {
                WmScriptOpcode100Handle(temp_a0);
            } else if (temp_a0 < 0x300) {
                var_s0 = WmScriptOpcode200Handle(temp_a0);
            } else {
                var_s0 = WmScriptOpcode300Handle(temp_a0);
            }
        } while (var_s0 == 0);
    }
    WmMoveActiveEntityByDistance(arg0->direction);
    if (arg0->collide != NULL && D_8010ADEC == 0 && func_800A21A4() != 0) {
        func_800AB988(arg0->collide->actorType, (InputReadPads() & PAD_CIRCLE) ? 4 : 3);
    }
}

static void WmScriptRunAll(void) {
    WorldActor* var_s0;

    WmScriptRunOne(D_8010AD3C = D_8010ADE4 = &D_80109D74);
    for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
        WmScriptRunOne(D_8010ADE4 = D_8010AD3C = var_s0);
    }
}

static void UpdateSurfaceEffect(void) {
    s32 kind;

    if (D_8010ADEC != 0 || (D_8010AD40->flags1 & 8)) {
        return;
    }
    if (WmIsPcEntityModelInMask(0x2000) != 0) {
        if ((D_8010AD40->pos.vy - D_8010AD40->unk42) >= 0x1F4) {
            return;
        }
    } else if (D_8010AD40->flags1 & 0x80) {
        return;
    }
    kind = WmGetPcEntityWalkmeshKind();
    if (kind >= 3) {
        if (D_8010ADF0 != kind) {
            D_8010ADF0 = kind;
            func_800ABA78(kind - 3, 0);
        }
        if (kind == 7 && WmIsPcEntityModelInMask(0x2000) == 0) {
            func_800AA238();
        }
    } else {
        D_8010ADF0 = 0;
    }
}

static s32 WmScriptIsAnyScriptRuns(void) {
    WorldActor* a;
    s32 flag;

    flag = D_80109D74.scriptIdx != 0;
    a = D_8010AD38;
    while (a != NULL && flag == 0) {
        flag |= a->scriptIdx != 0;
        a = a->next;
    }
    return flag;
}

void SaveActorState(WorldActor* actor) {
    u8 type;
    u8 slot;
    s32* out;

    type = actor->actorType;
    slot = D_800C6748[type];
    if (slot < 6) {
        out = (s32*)((slot * 8) + D_8010AD50);
        out[0] = (actor->altPos.vx & 0x7FFFF) | ((type << 19) & 0xF80000) | ((actor->direction << 20) & 0xFF000000);
        out[1] = (actor->altPos.vz & 0x3FFFF) | (actor->altPos.vy << 18);
    }
}

static void func_800ADA08(void) {
    WorldActor* var_s0;

    for (var_s0 = D_8010AD38; var_s0 != NULL; var_s0 = var_s0->next) {
        if (!(var_s0->flags1 & 8)) {
            SaveActorState(var_s0);
        }
    }
}

static void WmRestoreEntityPosAndDirFromSavemap(WorldActor* arg0) {
    s32* p;
    s32* end;
    s32 t;
    s16 f;
    s32 type;

    p = (s32*)D_8010AD50;
    end = (s32*)(D_8010AD50 + 0x30);
    if (p >= end) {
        return;
    }
    type = arg0->actorType;
    while (p < end) {
        if (((*p >> 19) & 0x1F) == type) {
            break;
        }
        p += 2;
    }
    if (p < (s32*)(D_8010AD50 + 0x30) && arg0 != NULL) {
        t = p[0] & 0x7FFFF;
        arg0->altPos.vx = t;
        arg0->pos.vx = t;
        t = p[1] >> 18;
        arg0->altPos.vy = t;
        arg0->pos.vy = t;
        t = p[1] & 0x3FFFF;
        arg0->altPos.vz = t;
        arg0->pos.vz = t;
        f = (p[0] >> 20) & 0xFF0;
        arg0->unk3E = 0;
        arg0->direction = f;
        arg0->unk3C = f;
        arg0->facing = f;
    }
}

static void WmBuildPartyChangeLists(u32 oldMask, u32 newMask) {
    u32 bits;
    u32 n;
    s32 i;
    s32 mask;

    bits = oldMask & ~newMask;
    n = 0;
    mask = 0x40;
    D_8010AE24[0] = D_8010AE24[1] = 0;
    D_8010AE2C[0] = D_8010AE2C[1] = 0;
    if (bits & mask) {
        D_8010AE2C[0] = 0x26;
        n = 1;
        bits &= ~0x40;
    }
    i = 0;
    while (n < 2) {
        if (bits == 0) {
            break;
        }
        if (bits & 1) {
            D_8010AE2C[n] = i + 0x20;
            n++;
        }
        bits >>= 1;
        i++;
    }

    bits = ~oldMask & newMask;
    n = 0;
    if (bits & mask) {
        D_8010AE24[0] = 0x26;
        n = 1;
        bits &= ~mask;
    }
    i = 0;
    while (n < 2) {
        if (bits == 0) {
            break;
        }
        if (bits & 1) {
            D_8010AE24[n] = i + 0x20;
            n++;
        }
        bits >>= 1;
        i++;
    }
}

static void func_800ADC3C(VECTOR* arg0) { D_8010AE34 = *arg0; }

void func_800ADC70(void) { D_8010AE54 = 0; }

static s32 WmAddMutexPriority(s16 arg0) {
    if ((D_8010AE54 >> arg0) & 1) {
        if (!((-1 << (arg0 + 1)) & D_8010AE54)) {
            return 1;
        }
    }
    if (D_8010AE54 < (1 << arg0)) {
        if (D_8010AE54 == 1) {
            WmAbortMapLoading();
        } else if (D_8010AE54 & 4) {
            WmAbortModelLoading();
        }
        D_8010AE54 |= 1 << arg0;
        return 1;
    }
    return 0;
}

void WmRemoveMutexPriority(s16 arg0) {
    u32 var_v1;

    if (((-1 << (arg0 + 1)) & D_8010AE54) || !((D_8010AE54 >> arg0) & 1)) {
        func_800A0B40(0x50);
    }

    D_8010AE54 = ~(1 << arg0) & D_8010AE54;
    if (arg0 != 0) {
        for (var_v1 = 1 << (arg0 - 1); var_v1 && !(var_v1 & D_8010AE54); var_v1 >>= 1)
            ;
        if (var_v1 == 1) {
            func_800A8048();
        }
    }
}

// Shuffle World Map RNG Buffer
static void WmRandomTwiddle(void) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        D_8010AE5C[i] ^= D_8010AE5C[0x1E9 + i];
    }
    for (i = 0x20; i < 0x209; i++) {
        D_8010AE5C[i] ^= D_8010AE5C[i - 0x20];
    }
}

// seed RNG
static void WmRandomInit(s32 arg0) {
    s32 var_a1;
    s32 var_a2;
    u32 var_a3;
    u32 arr[521];

    var_a3 = 0;
    for (var_a2 = 0; var_a2 < 0x11; var_a2++) {
        for (var_a1 = 0x1F; var_a1 >= 0; var_a1--) {
            arg0 = (arg0 * 0x5D588B65) + 1;
            var_a3 = (var_a3 >> 1) | (arg0 & 0x80000000);
        }
        arr[var_a2] = var_a3;
    }
    arr[0x10] = (arr[0x10] << 0x17) ^ (arr[0] >> 9) ^ arr[0xF];
    for (var_a2 = 0x11; var_a2 <= 0x208; var_a2++) {
        arr[var_a2] = (arr[var_a2 - 0x11] << 0x17) ^ (arr[var_a2 - 0x10] >> 0x9) ^ arr[var_a2 - 0x1];
    }
    for (var_a2 = 0; var_a2 <= 0x208; var_a2++) {
        D_8010AE5C[var_a2] = arr[var_a2];
    }
    WmRandomTwiddle();
    WmRandomTwiddle();
    WmRandomTwiddle();
    D_8010AE58 = 0x208;
}

// World Map RNG rand(), returns u8
s32 func_800ADFC0(void) {
    D_8010AE58++;
    if (D_8010AE58 > 0x208) {
        WmRandomTwiddle();
        D_8010AE58 = 0;
    }
    return D_8010AE5C[D_8010AE58];
}

static s32 WmGetDistanceBetweenPoints(VECTOR* arg0, VECTOR* arg1) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a3;
    s32 var_v1;

    temp_v1 = arg0->vx;
    temp_v0 = arg1->vx;
    var_a2 = temp_v1 - temp_v0;
    if (var_a2 <= 0) {
        var_a2 = temp_v0 - temp_v1;
    }

    if (var_a2 >= 0x24000) {
        var_a2 = 0x48000 - var_a2;
    }

    temp_v1_2 = arg0->vy;
    temp_v0_2 = arg1->vy;
    var_a3 = temp_v1_2 - temp_v0_2;
    if (var_a3 <= 0) {
        var_a3 = temp_v0_2 - temp_v1_2;
    }

    temp_a0 = arg0->vz;
    temp_a1 = arg1->vz;
    var_v1 = temp_a0 - temp_a1;
    if (var_v1 <= 0) {
        var_v1 = temp_a1 - temp_a0;
    }

    if (var_v1 >= 0x1C000) {
        var_v1 = 0x38000 - var_v1;
    }

    return var_a2 + var_a3 + var_v1;
}

void WmRotateVectorByYAngle(SVECTOR* vec, s16 angle) {
    MATRIX m;
    SVECTOR rot;
    VECTOR trans;

    if (vec != NULL) {
        trans.vx = trans.vy = trans.vz = 0;
        rot.vx = rot.vz = 0;
        rot.vy = angle;
        RotMatrix(&rot, &m);
        SetRotMatrix(&m);
        TransMatrix(&m, &trans);
        SetTransMatrix(&m);
        gte_ldv0(vec);
        gte_rt();
        gte_stlvnl(&trans);
        vec->vx = trans.vx;
        vec->vy = trans.vy;
        vec->vz = trans.vz;
    }
}

s16 WmGetRotFromVector(s32 x, s32 z, s32 arg2) {
    s32 rot;
    s32 nx;
    s32 nz;

    rot = 0;
    if (x != 0 || z != 0) {
        if (z >= 0) {
            if (x >= 0) {
                if (x >= z) {
                    rot = 1024 - D_800BE1E8[(z << 8) / x];
                } else {
                    rot = D_800BE1E8[(x << 8) / z];
                }
            } else {
                nx = -x;
                if (z >= nx) {
                    rot = -D_800BE1E8[(nx << 8) / z];
                } else {
                    rot = D_800BE1E8[(z << 8) / nx] - 1024;
                }
            }
        } else if (x < 0) {
            nx = -x;
            nz = -z;
            if (nx >= nz) {
                rot = -D_800BE1E8[(nz << 8) / nx] - 1024;
            } else {
                rot = D_800BE1E8[(nx << 8) / nz] - 2048;
            }
        } else {
            nz = -z;
            if (nz >= x) {
                rot = 2048 - D_800BE1E8[(x << 8) / nz];
            } else {
                rot = D_800BE1E8[(nz << 8) / x] + 1024;
            }
        }
    }
    return rot;
}

static s16 WmGetRotFromEntityToEntity(VECTOR* arg0, VECTOR* arg1) {
    return WmGetRotFromVector(arg1->vx - arg0->vx, arg1->vz - arg0->vz, arg1->vx);
}

static void WmCreateSkyboxOverlayRenderBuffers(void) {
    CVECTOR* a;
    CVECTOR* b;
    POLY_G4* p;
    s32 i;

    i = 0;
    a = &D_800C6768;
    b = &D_800C676C;
    do {
        p = &D_800C6770[i];
        p->r0 = p->r1 = a->r;
        p->g0 = p->g1 = a->g;
        p->b0 = p->b1 = a->b;
        p->r2 = p->r3 = b->r;
        p->g2 = p->g3 = b->g;
        p->b2 = p->b3 = b->b;
        setlen(p, 8);
        setcode(p, 0x38);
        SetDrawMode((DR_MODE*)((i * sizeof(DR_MODE)) + (u_long)D_8010B068), 0, 1, 0, NULL);
        i++;
    } while (i < 2);
    D_8010B080 = 0;
}

static void* WmGetSkyboxOverlayCurrRenderBuffer(void) { return &D_800C6770[WmGetCurrRenderBufferId()]; }

static void* WmGetSkyboxOverlayCurrTextureSettingBuffer(void) {
    return (WmGetCurrRenderBufferId() * sizeof(DR_MODE)) + D_8010B068;
}

static s32 func_800AE628(void) { return D_8010B080; }

void WmUpdateSkyboxOverlayVertexes(s16 angle) {
    SVECTOR v;
    SVECTOR rot;
    VECTOR out;
    MATRIX m;
    s32 y;
    POLY_G4* prim;

    prim = &D_800C6770[WmGetCurrRenderBufferId()];
    v.vx = 0;
    v.vz = -0x4000;
    v.vy = -D_80116508;
    WmRotateVectorByYAngle(&v, -angle);
    WmSetTranslationVectorInScreenSpace(&v);
    v.vx = v.vy = v.vz = 0;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy2(&y);
    rot.vx = rot.vy = 0;
    y = (u16)(y >> 16) + 0x1A;
    D_8010B080 = y;
    rot.vz = func_800A1DC0();
    RotMatrix(&rot, &m);
    SetRotMatrix(&m);
    out.vx = 160;
    out.vz = 0;
    out.vy = y;
    TransMatrix(&m, &out);
    SetTransMatrix(&m);
    v.vz = 0;
    v.vx = -180;
    v.vy = -y - 24;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    prim->x0 = out.vx;
    prim->y0 = out.vy;
    v.vx = 180;
    v.vy = -y - 24;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    prim->x1 = out.vx;
    prim->y1 = out.vy;
    v.vx = -180;
    v.vy = 0;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    prim->x2 = out.vx;
    prim->y2 = out.vy;
    v.vx = 180;
    v.vy = 0;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    prim->x3 = out.vx;
    prim->y3 = out.vy;
}

void WmInitOverlayTexturePrims(void) {
    POLY_FT4* p;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (p = &D_8010B084[i][0]; p < &D_8010B084[i + 1][0]; p++) {
            setPolyFT4(p);
            p->v1 = 192;
            p->r0 = p->g0 = p->b0 = 64;
            p->v0 = 192;
            p->v3 = 255;
            p->v2 = 255;
            p->clut = 0x7B0F;
            setSemiTrans(p, 1);
            p->tpage = getTPage(0, 1, 0x240, 0x100);
        }
        setPolyFT4(&D_800C67B8[i]);
        setSemiTrans(&D_800C67B8[i], 1);
        D_800C67B8[i].tpage = getTPage(0, 1, 0x2C0, 0x100);
    }
    D_8010B174 = 0;
}

extern s32 D_8010AE44;
extern s32 D_8010AE48;

// Scrolls the sky band with the camera angle and draws it as three textured quads above the horizon,
// with the moon quad when D_8010B174 is set and the moon is on screen.
void func_800AEA48(s16 angle) {
    SVECTOR v[12];
    SVECTOR rot;
    VECTOR out[12];
    MATRIX m;
    POLY_FT4* p;
    POLY_FT4* moon;
    OT_TYPE* ot;
    s32 buffer;
    s32 zoom;
    s32 horizon;
    s32 lift;
    s32 step;
    s32 moonX;
    s32 i;
    s16 a;

    a = angle;
    buffer = WmGetCurrRenderBufferId();
    p = D_8010B084[buffer];
    ot = func_800A16E0();
    if (ot == NULL) {
        return;
    }
    zoom = func_800A32F4();
    if (zoom == 0) {
        zoom = 1;
    }
    horizon = func_800AE628();
    lift = (zoom >> 8) + 44;
    horizon -= lift;
    if (angle - D_8010AE48 > 0x800) {
        a = angle - 0x1000;
    } else if (D_8010AE48 - angle > 0x800) {
        a = angle + 0x1000;
    }
    step = (a - D_8010AE48) * zoom / 10000;
    D_8010AE44 -= step;
    if (D_8010AE44 < 0) {
        D_8010AE44 += 0x100;
    } else if (D_8010AE44 >= 0x100) {
        D_8010AE44 -= 0x100;
    }
    D_8010AE48 = (D_8010AE48 + step * 10000 / zoom) & 0xFFF;
    v[0].vx = v[1].vx = -160;
    v[6].vx = v[7].vx = 160;
    v[1].vy = v[3].vy = v[5].vy = v[7].vy = horizon;
    v[0].vy = v[2].vy = v[4].vy = v[6].vy = horizon - 64;
    moonX = ((-a << 20) >> 20) * (zoom - 500) / 10000;
    v[8].vy = v[10].vy = horizon - 112;
    v[9].vy = v[11].vy = horizon - 48;
    rot.vx = rot.vy = 0;
    v[2].vx = v[3].vx = D_8010AE44 - 352;
    v[4].vx = v[5].vx = D_8010AE44 - 96;
    v[8].vx = v[9].vx = moonX - 72;
    v[10].vx = v[11].vx = moonX + 72;
    rot.vz = func_800A1DC0();
    RotMatrix(&rot, &m);
    SetRotMatrix(&m);
    m.t[0] = 160;
    m.t[1] = 40;
    SetTransMatrix(&m);
    for (i = 0; i < 12; i++) {
        gte_ldv0(&v[i]);
        gte_rt();
        gte_stlvnl(&out[i]);
    }
    if (D_8010AE44 < 192) {
        p->x0 = out[0].vx;
        p->x2 = out[1].vx;
        p->x1 = out[4].vx;
        p->x3 = out[5].vx;
        p->y0 = out[0].vy;
        p->y2 = out[1].vy;
        p->y1 = out[4].vy;
        p->y3 = out[5].vy;
        p->u0 = p->u2 = 192 - D_8010AE44;
        p->u1 = p->u3 = 255;
        addPrim(ot, p);
    } else {
        p->x0 = out[0].vx;
        p->x2 = out[1].vx;
        p->x1 = out[2].vx;
        p->x3 = out[3].vx;
        p->y0 = out[0].vy;
        p->y2 = out[1].vy;
        p->y1 = out[2].vy;
        p->y3 = out[3].vy;
        p->u0 = p->u2 = 191 - D_8010AE44;
        p->u1 = p->u3 = 255;
        addPrim(ot, p);
        p++;
        p->x0 = out[2].vx;
        p->x2 = out[3].vx;
        p->x1 = out[4].vx;
        p->x3 = out[5].vx;
        p->y0 = out[2].vy;
        p->y2 = out[3].vy;
        p->y1 = out[4].vy;
        p->y3 = out[5].vy;
        p->u0 = p->u2 = 0;
        p->u1 = p->u3 = 255;
        addPrim(ot, p);
    }
    p++;
    p->x0 = out[4].vx;
    p->x2 = out[5].vx;
    p->x1 = out[6].vx;
    p->x3 = out[7].vx;
    p->y0 = out[4].vy;
    p->y2 = out[5].vy;
    p->y1 = out[6].vy;
    p->y3 = out[7].vy;
    p->u0 = p->u2 = 0;
    p->u1 = p->u3 = 255 - D_8010AE44;
    addPrim(ot, p);
    if (D_8010B174 != 0 && out[10].vx > 0 && out[8].vx < 320) {
        moon = &D_800C67B8[buffer];
        moon->x0 = out[8].vx;
        moon->y0 = out[8].vy;
        moon->x2 = out[9].vx;
        moon->y2 = out[9].vy;
        moon->x1 = out[10].vx;
        moon->y1 = out[10].vy;
        moon->x3 = out[11].vx;
        moon->y3 = out[11].vy;
        addPrim(ot, moon);
    }
}

static void func_800AF0A0(s32 arg0) { D_8010B174 = arg0; }

static void WmSetGteColourSettings(void);
static void func_800AF0B0(void) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        D_8010B178[i].unk13 = 0;
        D_8010B178[i].unk04 = 0;
    }

    D_8010B3B8 = NULL;
    WmSetGteColourSettings();
}

static void WmSetGteColourSettings(void) {
    MATRIX* m;
    s32 mode;

    mode = 2;
    if (WmGetWmId() == mode) {
        m = &D_800C6828;
    } else {
        m = &D_800C6808;
    }
    SetLightMatrix(m);
    if (WmGetWmId() == mode) {
        SetBackColor(0x20, 0x20, 0x30);
    } else {
        SetBackColor(0x40, 0x40, 0x40);
    }
    SetColorMatrix(&D_800C6848);
    SetFarColor(0, 0, 0);
}

void func_800AF1A8(u32 arg0, s32 arg1) {
    Unk8010B178* temp_v1;

    if (arg0 < 0x10) {
        temp_v1 = &D_8010B178[arg0];
        D_8010B3B8 = (Unk8010B3B8*)temp_v1;
        if (arg1 != -1) {
            temp_v1->unk13 = arg1;
        }
    }
}

static void WmSetActivePointMeshCoords(u32 arg0, u32 arg1) {
    if ((D_8010B3B8 != NULL) && (arg0 < 0x24) && (arg1 < 0x1C)) {
        D_8010B3B8->unk0.vx &= 0x1FFF;
        D_8010B3B8->unk0.vz &= 0x1FFF;
        D_8010B3B8->unk0.vx |= arg0 << 13;
        D_8010B3B8->unk0.vz |= arg1 << 13;
    }
}

static void WmSetActivePointCoordsInMesh(s32 arg0, s32 arg1) {
    if (D_8010B3B8 != NULL) {
        D_8010B3B8->unk0.vx &= -0x2000;
        D_8010B3B8->unk0.vz &= -0x2000;
        D_8010B3B8->unk0.vx |= arg0 & 0x1FFF;
        D_8010B3B8->unk0.vz |= arg1 & 0x1FFF;
    }
}

static void WmSetActivePointColour(u8 arg0, u8 arg1, u8 arg2) {
    if (D_8010B3B8 != NULL) {
        D_8010B3B8->unk10 = arg0;
        D_8010B3B8->unk11 = arg1;
        D_8010B3B8->unk12 = arg2;
    }
}

static void func_800AF2E4(s32 arg0) {
    if (D_8010B3B8) {
        D_8010B3B8->unk1C = arg0;
    }
}

static void func_800AF304(s32 arg0) {
    if (D_8010B3B8) {
        D_8010B3B8->unk20 = arg0;
    }
}

static void WmSetActivePointSkyColour(u8 arg0, u8 arg1, u8 arg2) {
    if (D_8010B3B8 != NULL) {
        D_8010B3B8->unk14 = arg0;
        D_8010B3B8->unk15 = arg1;
        D_8010B3B8->unk16 = arg2;
    }
}

static void func_800AF364(u8 arg0, u8 arg1, u8 arg2) {
    if (D_8010B3B8 != NULL) {
        D_8010B3B8->unk18 = arg0;
        D_8010B3B8->unk19 = arg1;
        D_8010B3B8->unk1A = arg2;
    }
}

// Blends the colour matrix and the sky gradient toward the colours of each active light point near pos.
// The sky overlay is dithered while a point is in range and pos is outside every inner radius.
void WmUpdateLightingFromPoints(VECTOR* pos) {
    MATRIX color;
    Unk8010B3B8* point;
    POLY_G4* sky;
    s32 buffer;
    s32 i;
    s32 dist;
    s32 radius;
    s32 inner;
    s32 lit;
    s32 inside;
    u32 c;

    lit = 0;
    inside = 0;
    buffer = WmGetCurrRenderBufferId();
    sky = &D_800C6770[buffer];
    for (i = 0; i < 16; i++) {
        point = (Unk8010B3B8*)&D_8010B178[i];
        if (point->unk13 == 0) {
            continue;
        }
        dist = WmGetDistanceBetweenPoints(pos, &point->unk0) - (point->unk20 << 10);
        if (dist < 0) {
            dist = 0;
            inside = 1;
        }
        radius = point->unk1C << 10;
        if (dist >= radius) {
            continue;
        }
        inner = radius - dist;
        color.m[0][0] = dist * D_800C6848.m[0][0] / radius + inner * point->unk10 * 7 / radius;
        color.m[1][0] = dist * D_800C6848.m[1][0] / radius + inner * point->unk11 * 7 / radius;
        color.m[2][0] = dist * D_800C6848.m[2][0] / radius + inner * point->unk12 * 7 / radius;
        SetColorMatrix(&color);
        lit = 1;
        c = (dist * D_800C6768.r + inner * point->unk14) / radius;
        if (c > 255) {
            c = 255;
        }
        sky->r0 = sky->r1 = c;
        c = (dist * D_800C6768.g + inner * point->unk15) / radius;
        if (c > 255) {
            c = 255;
        }
        sky->g0 = sky->g1 = c;
        c = (dist * D_800C6768.b + inner * point->unk16) / radius;
        if (c > 255) {
            c = 255;
        }
        sky->b0 = sky->b1 = c;
        c = (dist * D_800C676C.r + inner * point->unk18) / radius;
        if (c > 255) {
            c = 255;
        }
        sky->r2 = sky->r3 = c;
        c = (dist * D_800C676C.g + inner * point->unk19) / radius;
        if (c > 255) {
            c = 255;
        }
        sky->g2 = sky->g3 = c;
        c = (dist * D_800C676C.b + inner * point->unk1A) / radius;
        if (c > 255) {
            c = 255;
        }
        sky->b2 = sky->b3 = c;
    }
    if (!lit) {
        SetColorMatrix(&D_800C6848);
        WmCreateSkyboxOverlayRenderBuffers();
    }
    SetDrawMode((DR_MODE*)((buffer * sizeof(DR_MODE)) + (u_long)D_8010B068), 0, lit && !inside, 0, NULL);
}

static s32 WmGetDistanceToActivePoint(VECTOR* v) {
    return D_8010B3B8 ? WmGetDistanceBetweenPoints(v, &D_8010B3B8->unk0) : 0;
}

static s16 func_800AF9A0(VECTOR* arg0) {
    return D_8010B3B8 == NULL ? 0 : WmGetRotFromEntityToEntity(arg0, (VECTOR*)D_8010B3B8);
}

extern SPRT D_8010B3BC[2][3];

void WmFadeInit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        // The first layer is a TILE in a slot of the size of a SPRT.
        D_8010B3BC[i][0].x0 = D_8010B3BC[i][0].y0 = 0;
        ((TILE*)&D_8010B3BC[i][0])->w = 320;
        ((TILE*)&D_8010B3BC[i][0])->h = 240;
        setTile(&D_8010B3BC[i][0]);
        setSemiTrans(&D_8010B3BC[i][0], 1);
        SetDrawMode(&D_8010B434[i][0], 0, 1, getTPage(0, 2, 0, 0), NULL);
        setSprt(&D_8010B3BC[i][1]);
        setSemiTrans(&D_8010B3BC[i][1], 1);
        D_8010B3BC[i][1].x0 = D_8010B3BC[i][1].y0 = 0;
        D_8010B3BC[i][1].u0 = D_8010B3BC[i][1].v0 = 0;
        D_8010B3BC[i][1].clut = getClut(224, 480);
        D_8010B3BC[i][1].w = 320;
        D_8010B3BC[i][1].h = 240;
        setSprt(&D_8010B3BC[i][2]);
        setSemiTrans(&D_8010B3BC[i][2], 1);
        D_8010B3BC[i][2].x0 = D_8010B3BC[i][2].y0 = 0;
        D_8010B3BC[i][2].u0 = D_8010B3BC[i][2].v0 = 0;
        D_8010B3BC[i][2].clut = getClut(240, 480);
        D_8010B3BC[i][2].w = 320;
        D_8010B3BC[i][2].h = 240;
        SetDrawMode(&D_8010B434[i][1], 0, 1, getTPage(0, 1, 384, 256), NULL);
        SetDrawMode(&D_8010B434[i][2], 0, 1, getTPage(0, 1, 448, 256), NULL);
    }
    D_8010B488[0] = 0xFF;
    D_8010B494[0] = 0xFF;
    D_8010B47C[0] = D_8010B47C[1] = D_8010B47C[2] = 0;
    D_8010B4A0[0] = D_8010B4A0[1] = D_8010B4A0[2] = 0;
    D_8010B488[1] = D_8010B488[2] = 0;
    D_8010B494[1] = D_8010B494[2] = 0x80;
}

static void WmFadeOutSnow(s32 arg0);

void WmFadeRender(void) {
    s32 buffer;
    s32 i;

    buffer = WmGetCurrRenderBufferId();
    for (i = 0; i < 3; i++) {
        D_8010B3BC[buffer][i].r0 = D_8010B3BC[buffer][i].g0 = D_8010B3BC[buffer][i].b0 = D_8010B488[i];
        if (D_8010B47C[i] != 0) {
            // The speed of the first layer grows with its level.
            D_8010B488[i] += i == 0 ? (((D_8010B488[0] + 0x80) * D_8010B47C[0]) >> 8) : D_8010B47C[i];
            if (D_8010B488[i] <= 0) {
                D_8010B488[i] = 0;
                D_8010B47C[i] = 0;
            } else if (D_8010B488[i] >= D_8010B494[i]) {
                D_8010B488[i] = D_8010B494[i];
                D_8010B47C[i] = 0;
            }
        }
        if (D_8010B488[i] != 0) {
            addPrim(D_800BD130, &D_8010B3BC[buffer][i]);
            addPrim(D_800BD130, &D_8010B434[buffer][i]);
        }
        if (D_8010B4A0[i] != 0 && --D_8010B4A0[i] == 0) {
            WmFadeOutSnow(i);
        }
    }
    D_8010B3BC[buffer][1].u0 = rsin((VSync(-1) << 4) & 0xFF0) >> 3;
    D_8010B3BC[buffer][1].v0 = D_8010B4A0[1] << 3;
    D_8010B3BC[buffer][2].u0 = rcos((VSync(-1) << 4) & 0xFF0) >> 4;
    D_8010B3BC[buffer][2].v0 = D_8010B4A0[2] << 2;
}

static void WmSetFadeIn(s32 arg0, s32 arg1) {
    s32 i;
    s32 tpage;

    if (D_8010B488[0] > 0) {
        D_8010B47C[0] = -arg0;
        for (i = 0; i < 2; i++) {
            if (GetGraphType() == 1 || GetGraphType() == 2) {
                tpage = 0xA6;
                if (arg1 == 1) {
                    tpage = 0x126;
                }
            } else {
                tpage = 0x36;
                if (arg1 == 1) {
                    tpage = 0x56;
                }
            }
            SetDrawMode(&D_8010B434[i][0], 0, 1, tpage, NULL);
        }
    } else {
        D_8010B47C[0] = 0;
    }
}

static void WmSetFadeOut(s32 arg0, s32 arg1) {
    s32 i;
    s32 tpage;

    if (D_8010B488[0] < D_8010B494[0]) {
        D_8010B47C[0] = arg0;
        for (i = 0; i < 2; i++) {
            if (GetGraphType() == 1 || GetGraphType() == 2) {
                tpage = 0xA6;
                if (arg1 == 1) {
                    tpage = 0x126;
                }
            } else {
                tpage = 0x36;
                if (arg1 == 1) {
                    tpage = 0x56;
                }
            }
            SetDrawMode(&D_8010B434[i][0], 0, 1, tpage, NULL);
        }
    } else {
        D_8010B47C[0] = 0;
    }
}

static void WmFadeInSnow(s32 arg0) { D_8010B47C[arg0] = (D_8010B488[arg0] < D_8010B494[arg0]) << 4; }

static void WmFadeOutSnow(s32 arg0) { D_8010B47C[arg0] = (D_8010B488[arg0] > 0) ? -0x10 : 0; }

static void WmFadeStartSnow(s32 arg0) {
    WmFadeInSnow(arg0);
    D_8010B4A0[arg0] = 0x64;
}

s32 WmFadeIsStopped(void) { return !D_8010B47C[0]; }

extern s32 D_8010BCAC[256];
extern u16 D_8010C0AC[256];
extern s32 D_800C6868[];
extern u32 D_800C68A8[];
extern SVECTOR D_8010B4AC[256]; // the colour table; it ends where D_8010BCAC starts

void func_800B0250(void) {
    RECT rect;
    u16* source;
    SVECTOR* color;
    s32 i;
    SVECTOR* end;

    rect.y = 480;
    rect.w = 256;
    rect.x = 0;
    rect.h = 1;
    StoreImage(&rect, (u_long*)D_8010C0AC);
    source = D_8010C0AC;
    DrawSync(0);
    end = (SVECTOR*)D_8010BCAC;
    for (color = end - 256; color < end; color++) {
        color->vx = (*source << 10) & 0x7C00;
        color->vy = (*source << 5) & 0x7C00;
        color->vz = *source++ & 0x7C00;
    }
    for (i = 0, source = (u16*)D_8010BCAC; i < 256; i++, source += 2) {
        *(s32*)source = func_800ADFC0() * 4;
    }
}

void func_800B0334(s32 row) {
    VECTOR transformed;
    MATRIX matrix;
    RECT rect;
    s32 flags;
    u16* destination;
    s32* noise;
    SVECTOR* color;
    SVECTOR* end;
    s32 offset;
    s16 scale;

    rect.y = row + 480;
    rect.w = 256;
    rect.x = 0;
    rect.h = 1;
    scale = D_800C68A8[row] << 5;
    matrix.m[0][1] = matrix.m[0][2] = matrix.m[1][0] = matrix.m[1][2] = matrix.m[2][0] = matrix.m[2][1] = 0;
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    matrix.t[2] = D_800C6868[row] << 5;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    destination = D_8010C0AC;
    noise = D_8010BCAC;
    end = &D_8010B4AC[256];
    for (color = end - 256; color < end; color++) {
        RotTrans(color, &transformed, &flags);
        offset = *noise++;
        transformed.vx = offset + transformed.vx;
        transformed.vy = offset + transformed.vy;
        transformed.vz = offset + transformed.vz;
        *destination++ = ((transformed.vx >> 10) & 0x1F) | ((transformed.vy >> 5) & 0x3E0) | (transformed.vz & 0x7C00);
    }
    LoadImage(&rect, (u_long*)D_8010C0AC);
}

void func_800B04AC(void) {
    s32 buffer;
    s32 i;
    s32 tpage;
    u8 u;
    POLY_FT4* prim;

    for (buffer = 0; buffer < 2; buffer++) {
        for (i = 0; i < 12; i++) {
            prim = &D_8010C430[buffer][i];
            prim->r0 = prim->g0 = prim->b0 = 0x80;
            setPolyFT4(prim);
            if (i < 4) {
                prim->clut = ((0x1E8 - i) << 6) | 4;
            } else if (i >= 8) {
                prim->clut = ((0x1EC - i) << 6) | 4;
            } else {
                prim->clut = 0x7904;
            }
            if (GetGraphType() == 1 || GetGraphType() == 2) {
                tpage = 0xF;
            } else {
                tpage = 0xF;
            }
            prim->tpage = tpage;
            if (i < 4) {
                prim->u2 = (7 - i) * 16;
            } else if (i >= 8) {
                prim->u2 = (11 - i) * 16;
            } else {
                prim->u2 = 0x30;
            }
            u = prim->u2;
            prim->u0 = prim->u2 = u;
            prim->v0 = prim->v1 = 0xE0;
            prim->u1 = prim->u3 = prim->u0 + 15;
            prim->v2 = prim->v3 = prim->v0 + 15;
        }
    }
    D_8010C7F4 = D_8010C7F8 = 0;
    D_8010C800 = D_8010C804 = D_8010C808 = 0;
    for (i = 5; i >= 0; i--) {
        D_8010C80C[i].tri = NULL;
    }
}

// zolom init position
static void func_800B0670(void) {
    VECTOR sp10;
    WorldZolomSegment* var_a0;

    WmGetPosFromPcEntity(&sp10);
    if (sp10.vz <= 0x23A97) {
        for (var_a0 = D_8010C2AC; var_a0 < &D_8010C2AC[0x30]; var_a0++) {
            var_a0->x = 0x2008;
            var_a0->z = 0x6338;
            var_a0->z2 = 0;
            var_a0->x2 = 0;
        }
    } else {
        for (var_a0 = D_8010C2AC; var_a0 < &D_8010C2AC[0x30]; var_a0++) {
            var_a0->x = 0x1D4C;
            var_a0->z = 0x11F8;
            var_a0->z2 = 0;
            var_a0->x2 = 0;
        }
    }
    D_8010C7F0 = 0x400;
    D_8010C42C = D_8010C2AC;
}

static void func_800B075C(void) {
    if (D_8010C804 == 0) {
        func_800B0670();
        D_8010C804 = 1;
    }
}

static s32 func_800B0794(void) {
    VECTOR sp10;
    WmGetPosFromPcEntity(&sp10);
    return D_8010C804 != 0 && (sp10.vx - 0x30000) < 0x10000U && (sp10.vz - 0x1C000) < 0x10000U;
}

static s32 func_800B0800(void) { return D_8010C808; }

// Moves the head of the Midgar Zolom one step. In the marsh it turns toward the player, by more when far away.
void func_800B0810(void) {
    SVECTOR dir;
    VECTOR pos;
    WorldZolomSegment* next;
    s16 turn;
    s16 dist;

    dir.vx = dir.vy = 0;
    dir.vz = 100;
    WmRotateVectorByYAngle(&dir, D_8010C7F0);
    next = D_8010C42C + 1;
    if (next >= &D_8010C2AC[0x30]) {
        next = D_8010C2AC;
    }
    next->x = D_8010C42C->x + dir.vx;
    next->z = D_8010C42C->z + dir.vz;
    next->x2 = D_8010C7F0;
    if ((WmIsPcEntityModelInMask(7) || func_800A9240()) && WmGetPcEntityTerrainId() == 7) {
        WmGetPosFromPcEntity(&pos);
        pos.vx -= 0x34000;
        pos.vz -= 0x20000;
        dist = ABS(next->x - pos.vx) + ABS(next->z - pos.vz);
        turn = dist > 300 ? 300000 / dist : 0;
        dir.vx = dir.vy = 0;
        dir.vz = 100;
        WmRotateVectorByYAngle(&dir, turn + D_8010C7F0);
        if ((s16)(ABS(D_8010C42C->x + dir.vx - pos.vx) + ABS(D_8010C42C->z + dir.vz - pos.vz)) < dist) {
            next->x = D_8010C42C->x + dir.vx;
            next->z = D_8010C42C->z + dir.vz;
            next->x2 = turn + D_8010C7F0;
        }
        dir.vx = dir.vy = 0;
        dir.vz = 100;
        WmRotateVectorByYAngle(&dir, D_8010C7F0 - turn);
        if ((s16)(ABS(D_8010C42C->x + dir.vx - pos.vx) + ABS(D_8010C42C->z + dir.vz - pos.vz)) < dist) {
            next->x = D_8010C42C->x + dir.vx;
            next->z = D_8010C42C->z + dir.vz;
            next->x2 = D_8010C7F0 - turn;
        }
        D_8010C7F0 = next->x2;
    } else if (D_8010C7F4-- <= 0) {
        D_8010C7F4 = (func_800ADFC0() + 0x40) >> 2;
        D_8010C7F8 = (func_800ADFC0() - 0x80) >> 2;
    }
    D_8010C42C = next;
    D_8010C7F0 += D_8010C7F8;
    if (D_8010C7F0 < 0) {
        D_8010C7F0 += 0x1000;
    } else if (D_8010C7F0 >= 0x1000) {
        D_8010C7F0 -= 0x1000;
    }
}

void WmDrawZolomSegments(void) {
    s32 buffer;
    VECTOR pos;
    WorldZolomSegment* seg;
    POLY_FT4* prim;
    s32 base;
    s32 d;

    buffer = WmGetCurrRenderBufferId();
    func_800A6B8C(&pos);
    seg = D_8010C42C - 1;
    if (seg < D_8010C2AC) {
        seg = &D_8010C2AC[0x2F];
    }
    for (prim = D_8010C430[buffer]; prim < &D_8010C430[buffer][12]; prim++) {
        seg += 4;
        if (seg >= &D_8010C2AC[0x30]) {
            seg -= 0x30;
        }
        if (IsChunkLoaded((seg->x >> 13) + 26, (seg->z >> 13) | 16) != 0) {
            base = pos.vx - 0x34000;
            d = seg->x - base;
            if (d >= -30000 && d <= 30000) {
                prim->pad1 = d;
                base = pos.vz - 0x20000;
                d = seg->z - base;
                if (d >= -30000 && d <= 30000) {
                    prim->pad2 = d;
                    WmDrawGroundQuad(300, 300, seg->z2 - WmGetHorizonCurveDrop(prim->pad1, prim->pad2) * 4,
                                     seg->x2 + 0x800, prim, 0);
                }
            }
        }
    }
}

void UpdateZolomGroundHeight(WorldChunkHeader* arg0) {
    VECTOR pos;
    SVECTOR dir;
    s16 chunkX;
    s16 chunkZ;
    s32 hit;

    if (func_800B0794() == 0) {
        return;
    }
    pos.vx = D_8010C42C->x + 0x34000;
    pos.vz = D_8010C42C->z + 0x20000;
    WmExtractLoopCoordsTopBottomParts(&pos, &dir, &chunkX, &chunkZ);
    if (chunkX == arg0->x && chunkZ == arg0->z) {
        hit = func_800A19FC(arg0, &dir, D_8010C80C, &D_8010C42C->z2, 0, NULL, 0x64);
        D_8010C800 = hit;
        if (hit == 0) {
            D_8010C42C->z2 = 0;
        }
    }
}

void WmUpdateZolom(void) {
    VECTOR pos;
    s32 dist;
    s32 total;
    s32 d;
    s32 terrain;
    s32 model;

    WmGetPosFromPcEntity(&pos);
    if (func_800B0794() != 0) {
        if (D_8010C800 == 0) {
            D_8010C42C->x = (D_8010C42C->x * 63 + 10000) >> 6;
            D_8010C42C->z = (D_8010C42C->z * 63 + 15000) >> 6;
            D_8010C7F0 = D_8010C42C->x2 + 0x800;
        }
        D_8010C800 = 0;
        d = pos.vx - D_8010C42C->x;
        dist = d - 0x34000;
        if (dist <= 0) {
            dist = 0x34000 - d;
        }
        d = pos.vz - D_8010C42C->z;
        if (d - 0x20000 > 0) {
            total = dist - 0x20000;
            total += d;
        } else {
            total = dist + 0x20000;
            total -= d;
        }
        if (total >= 201 || (WmIsPcEntityModelInMask(7) == 0 && func_800A9240() == 0)) {
            func_800B0810();
        } else {
            func_800ABA18(7);
            D_8010C804 = 0;
        }
        WmDrawZolomSegments();
    }
    terrain = WmGetPcEntityTerrainId() & 0x1F;
    model = WmGetModelIdFromPcEntity();
    if (model != D_8010AE50) {
        terrain = D_8010AE4C;
    }
    D_8010AE50 = model;
    if (terrain == 7 && D_8010AE4C == 0) {
        D_8010C808 = pos.vx > 0x36000;
    }
    D_8010AE4C = terrain;
}

static void func_800B104C(void) {
    D_8010CA20 = 0;
    D_8010CA1C = 0;
    D_8010CA78 = 0;
    D_8010CA74 = 0;
    D_800BD144 = 0;
    D_8010CAF0 = 0;
    D_8010CA8C = 0;
    D_8010CAC0[2] = 0;
    D_8010CAC0[1] = 0;
    D_8010CAC0[0] = 0;
    D_8010CAF4 = 0;
}

static void RegisterChunk(WorldChunkHeader* arg0) {
    WorldChunkHeader** slot;
    WorldTriangle* t;

    if (arg0 == NULL) {
        return;
    }
    slot = D_8010CA24;
    while (slot < D_8010CA74) {
        if (*slot == arg0) {
            break;
        }
        slot++;
    }
    if (slot < D_8010CA74) {
        return;
    }
    if (D_8010CA74 >= &D_8010CA24[20]) {
        func_800A0B40(0x47);
    }
    slot = D_8010CA74;
    D_8010CA74 = slot + 1;
    *slot = arg0;
    for (t = arg0->tris; t < arg0->tris + arg0->numTris; t++) {
        *((u8*)&t->textureAndLocationAndFlags + 1) &= ~0x40;
    }
}

// Follows the edge a-b of the current triangle. Returns 0 when the chunk has a neighbour triangle on that edge and
// pushes it, 1 when the way is blocked, 2 when the edge lies on a chunk border (the crossing goes to D_8010CA78
// and the globals above it), and 3 when the triangle stack is full.
extern s16 D_8010CA7C;     // chunk column of the crossing
extern s16 D_8010CA80;     // chunk row of the crossing
extern SVECTOR D_8010CA84; // point on the far side of the chunk border

s32 func_800B11C4(u8 a, u8 b) {
    WorldTriangle* tri;
    WorldTriangleRef* ref;
    SVECTOR* va;
    SVECTOR* vb;
    s32 edge;
    s32 result;
    s16 ax;
    s16 az;
    s16 bx;
    s16 bz;

    edge = 0;
    for (tri = D_8010CA1C->chunk->tris; tri < D_8010CA1C->chunk->tris + D_8010CA1C->chunk->numTris && !edge; tri++) {
        if (tri != D_8010CA1C->tri) {
            if ((a == tri->vert[0] && b == tri->vert[1]) || (a == tri->vert[1] && b == tri->vert[0])) {
                edge = 1;
            } else if ((a == tri->vert[1] && b == tri->vert[2]) || (a == tri->vert[2] && b == tri->vert[1])) {
                edge = 2;
            } else if ((a == tri->vert[2] && b == tri->vert[0]) || (a == tri->vert[0] && b == tri->vert[2])) {
                edge = 4;
            }
        }
    }
    if (edge) {
        tri--;
        if (!(*((u8*)&tri->textureAndLocationAndFlags + 1) & 0x40) && (tri->walkabilityAndScript & 0xE0) != 0xE0 &&
            ((0x321B6F83 >> (tri->walkabilityAndScript & 0x1F)) & 1)) {
            *((u8*)&tri->textureAndLocationAndFlags + 1) |= 0x40;
            ref = D_8010CA1C;
            D_8010CA1C = ref + 1;
            if (D_8010CA1C < &D_8010C83C[40]) {
                result = 0;
                ref[1].chunk = ref->chunk;
                ref[1].tri = tri;
                ref[1].unk8 = edge;
            } else {
                result = 3;
            }
        } else {
            result = 1;
        }
    } else if (D_8010CA1C < &D_8010C83C[39]) {
        va = &D_8010CA1C->chunk->verts[a];
        vb = &D_8010CA1C->chunk->verts[b];
        ax = va->vx;
        az = va->vz;
        bx = vb->vx;
        bz = vb->vz;
        D_8010CA7C = D_8010CA1C->chunk->x;
        D_8010CA80 = D_8010CA1C->chunk->z;
        D_8010CA84.vy = 0;
        result = 2;
        if (ax < 10 && bx < 10) {
            D_8010CA7C--;
            if (D_8010CA7C < 0) {
                D_8010CA7C = 35;
            }
            D_8010CA84.vx = 0x1FF6;
            D_8010CA84.vz = (az + bz) >> 1;
            D_8010CA78 = 1;
        } else if (az < 10 && bz < 10) {
            D_8010CA80--;
            if (D_8010CA80 < 0) {
                D_8010CA80 = 27;
            }
            D_8010CA84.vx = (ax + bx) >> 1;
            D_8010CA84.vz = 0x1FF6;
            D_8010CA78 = 2;
        } else if (ax >= 0x1FF7 && bx >= 0x1FF7) {
            D_8010CA7C++;
            if (D_8010CA7C >= 36) {
                D_8010CA7C = 0;
            }
            D_8010CA84.vx = 10;
            D_8010CA84.vz = (az + bz) >> 1;
            D_8010CA78 = 3;
        } else if (az >= 0x1FF7 && bz >= 0x1FF7) {
            D_8010CA80++;
            if (D_8010CA80 >= 28) {
                D_8010CA80 = 0;
            }
            D_8010CA84.vx = (ax + bx) >> 1;
            D_8010CA84.vz = 10;
            D_8010CA78 = 4;
        } else {
            result = 1;
        }
    } else {
        result = 3;
    }
    return result;
}

// Compares the distances from a point to the midpoints of two triangle edges, a-b and b-c.
// With D_8010CAF8 set the point is fixed and the result says a-b is nearer. Otherwise the point is
// the player and the result says b-c is nearer.
s32 func_800B1650(u8 a, u8 b, u8 c) {
    VECTOR pos;
    SVECTOR* verts;
    s32 distAB;
    s32 distBC;
    s32 xDistAB;
    s32 xDistBC;

    verts = D_8010CA1C->chunk->verts;
    if (D_8010CAF8 != 0) {
        pos.vx = 0x3A681;
        pos.vz = 0x2195F;
        distBC = ABS(pos.vx - ((verts[b].vx + verts[c].vx) >> 1) - (D_8010CA1C->chunk->x << 13));
        distAB = ABS(pos.vx - ((verts[a].vx + verts[b].vx) >> 1) - (D_8010CA1C->chunk->x << 13));
        distAB += ABS(pos.vz - ((verts[a].vz + verts[b].vz) >> 1) - (D_8010CA1C->chunk->z << 13));
        return distAB < distBC + ABS(pos.vz - ((verts[b].vz + verts[c].vz) >> 1) - (D_8010CA1C->chunk->z << 13));
    }
    WmGetPosFromPcEntity(&pos);
    xDistBC = ABS(pos.vx - ((verts[b].vx + verts[c].vx) >> 1) - (D_8010CA1C->chunk->x << 13));
    xDistAB = ABS(pos.vx - ((verts[a].vx + verts[b].vx) >> 1) - (D_8010CA1C->chunk->x << 13));
    return xDistAB + ABS(pos.vz - ((verts[a].vz + verts[b].vz) >> 1) - (D_8010CA1C->chunk->z << 13)) >
           xDistBC + ABS(pos.vz - ((verts[b].vz + verts[c].vz) >> 1) - (D_8010CA1C->chunk->z << 13));
}

static s32 WmGetTriangleEdgeFacingCamera(WorldTriangleRef* ref);

// One step of the walk over the triangle list: unk8 holds the edges of the current triangle that were tried.
void func_800B190C(void) {
    WorldTriangle* tri;
    s32 result;
    s32 edge;

    result = 1;
    if (D_8010CA1C != NULL && D_8010CA78 == 0 && (D_800BD144 == 0 || D_8010CAF8 != 0)) {
        tri = D_8010CA1C->tri;
        D_800BD144 = (s32)tri;
        switch (D_8010CA1C->unk8 & 7) {
        case 0:
            edge = WmGetTriangleEdgeFacingCamera(D_8010CA1C);
            D_8010CA1C->unk8 |= edge;
            switch (edge) {
            case 1:
                result = func_800B11C4(tri->vert[0], tri->vert[1]);
                break;
            case 2:
                result = func_800B11C4(tri->vert[1], tri->vert[2]);
                break;
            case 4:
                result = func_800B11C4(tri->vert[2], tri->vert[0]);
                break;
            }
            break;
        case 6:
            D_8010CA1C->unk8 = 7;
            result = func_800B11C4(tri->vert[0], tri->vert[1]);
            break;
        case 5:
            D_8010CA1C->unk8 = 7;
            result = func_800B11C4(tri->vert[1], tri->vert[2]);
            break;
        case 3:
            D_8010CA1C->unk8 = 7;
            result = func_800B11C4(tri->vert[2], tri->vert[0]);
            break;
        case 4:
            if (func_800B1650(tri->vert[0], tri->vert[1], tri->vert[2])) {
                D_8010CA1C->unk8 = 5;
                result = func_800B11C4(tri->vert[0], tri->vert[1]);
            } else {
                D_8010CA1C->unk8 = 6;
                result = func_800B11C4(tri->vert[1], tri->vert[2]);
            }
            break;
        case 1:
            if (func_800B1650(tri->vert[1], tri->vert[2], tri->vert[0])) {
                D_8010CA1C->unk8 = 3;
                result = func_800B11C4(tri->vert[1], tri->vert[2]);
            } else {
                D_8010CA1C->unk8 = 5;
                result = func_800B11C4(tri->vert[2], tri->vert[0]);
            }
            break;
        case 2:
            if (func_800B1650(tri->vert[2], tri->vert[0], tri->vert[1])) {
                D_8010CA1C->unk8 = 6;
                result = func_800B11C4(tri->vert[2], tri->vert[0]);
            } else {
                D_8010CA1C->unk8 = 3;
                result = func_800B11C4(tri->vert[0], tri->vert[1]);
            }
            break;
        case 7:
            D_8010CA1C--;
            if (D_8010CA1C < D_8010C83C) {
                result = 4;
            }
            break;
        }
    } else if (D_8010CA78 < 0) {
        D_8010CA78 = 0;
        D_8010CA1C--;
        if (D_8010CA1C < D_8010C83C) {
            result = 4;
        }
    } else {
        D_8010CA78 = 0;
        if (D_8010CA1C != NULL) {
            result = 3;
        }
    }
    if (result == 3 || result == 4) {
        D_8010CA20 = D_8010CA1C;
        D_8010CA1C = NULL;
        if (D_8010CA20 >= &D_8010C83C[40]) {
            D_8010CA20--;
        }
        D_8010CA8C = result == 3 ? 2 : 3;
    }
}

// Ends a chunk-border crossing once the chunk on the far side is loaded: pushes the triangle under the crossing
// point, with the edge of it that lies on the border, or sets D_8010CA78 to -1 when no walkable triangle is there.
void func_800B1C80(WorldChunkHeader* chunk) {
    WorldTriangle* tri;
    s16 height;
    s32 edge;

    if (D_8010CA78 == 0 || chunk == NULL) {
        return;
    }
    if (D_8010CA7C != chunk->x || D_8010CA80 != chunk->z) {
        return;
    }
    RegisterChunk(chunk);
    if (func_800A19FC(chunk, &D_8010CA84, NULL, &height, &tri, NULL, 0) &&
        !(*((u8*)&tri->textureAndLocationAndFlags + 1) & 0x40) && (tri->walkabilityAndScript & 0xE0) != 0xE0 &&
        ((0x321B6F83 >> (tri->walkabilityAndScript & 0x1F)) & 1)) {
        D_8010CA1C++;
        if (D_8010CA1C < &D_8010C83C[40]) {
            edge = 0;
            switch (D_8010CA78) {
            case 1:
                if (chunk->verts[tri->vert[0]].vx >= 0x1FF7 && chunk->verts[tri->vert[1]].vx >= 0x1FF7) {
                    edge = 1;
                } else if (chunk->verts[tri->vert[1]].vx >= 0x1FF7 && chunk->verts[tri->vert[2]].vx >= 0x1FF7) {
                    edge = 2;
                } else if (chunk->verts[tri->vert[2]].vx >= 0x1FF7 && chunk->verts[tri->vert[0]].vx >= 0x1FF7) {
                    edge = 4;
                }
                break;
            case 2:
                if (chunk->verts[tri->vert[0]].vz >= 0x1FF7 && chunk->verts[tri->vert[1]].vz >= 0x1FF7) {
                    edge = 1;
                } else if (chunk->verts[tri->vert[1]].vz >= 0x1FF7 && chunk->verts[tri->vert[2]].vz >= 0x1FF7) {
                    edge = 2;
                } else if (chunk->verts[tri->vert[2]].vz >= 0x1FF7 && chunk->verts[tri->vert[0]].vz >= 0x1FF7) {
                    edge = 4;
                }
                break;
            case 3:
                if (chunk->verts[tri->vert[0]].vx < 10 && chunk->verts[tri->vert[1]].vx < 10) {
                    edge = 1;
                } else if (chunk->verts[tri->vert[1]].vx < 10 && chunk->verts[tri->vert[2]].vx < 10) {
                    edge = 2;
                } else if (chunk->verts[tri->vert[2]].vx < 10 && chunk->verts[tri->vert[0]].vx < 10) {
                    edge = 4;
                }
                break;
            case 4:
                if (chunk->verts[tri->vert[0]].vz < 10 && chunk->verts[tri->vert[1]].vz < 10) {
                    edge = 1;
                } else if (chunk->verts[tri->vert[1]].vz < 10 && chunk->verts[tri->vert[2]].vz < 10) {
                    edge = 2;
                } else if (chunk->verts[tri->vert[2]].vz < 10 && chunk->verts[tri->vert[0]].vz < 10) {
                    edge = 4;
                }
                break;
            }
            if (edge == 0) {
                func_800A0B40(0x48);
            }
            D_8010CA1C->chunk = chunk;
            D_8010CA1C->tri = tri;
            D_8010CA1C->unk8 = edge;
            D_8010CA78 = 0;
        } else {
            func_800A0B40(0x49);
        }
    } else {
        D_8010CA78 = -1;
    }
}

static void SetCurrentTriangle(WorldChunkHeader* arg0, WorldTriangle* arg1) {
    VECTOR pos;
    s32 inside;
    s32 zoff;

    if (D_8010CA8C != 0 && D_8010CA8C != 2 && D_8010CA8C != 3) {
        return;
    }
    D_8010CA1C = D_8010C83C;
    D_8010C83C[0].chunk = arg0;
    D_8010C83C[0].tri = arg1;
    D_8010C83C[0].unk8 = 0;
    D_8010CA20 = 0;
    D_8010CA78 = 0;
    D_8010CA74 = D_8010CA24;
    RegisterChunk(arg0);
    if (arg1 != NULL) {
        *((u8*)&arg1->textureAndLocationAndFlags + 1) |= 0x40;
    }
    D_800BD144 = 0;
    D_8010CA8C = 1;
    WmGetPosFromPcEntity(&pos);
    inside = 0;
    if (pos.vx >= 0x36000 && pos.vx <= 0x3FFFF) {
        zoff = pos.vz - 0x1C000;
        inside = (u32)zoff <= 0x9FFF;
    }
    D_8010CAF8 = inside;
}

static void func_800B22E4(void) { func_800B190C(); }

static s32 WmGetTriangleEdgeFacingCamera(WorldTriangleRef* ref) {
    VECTOR center;
    VECTOR edge;
    VECTOR entity;
    WorldTriangle* tri;
    SVECTOR* verts;
    s32 rot;
    s32 best;
    s32 result;
    s32 diff;

    verts = ref->chunk->verts;
    tri = ref->tri;
    result = 1;
    WmGetRealCamRot();
    center.vx = (verts[tri->vert[0]].vx + verts[tri->vert[1]].vx + verts[tri->vert[2]].vx) / 3;
    center.vz = (verts[tri->vert[0]].vz + verts[tri->vert[1]].vz + verts[tri->vert[2]].vz) / 3;
    if (D_8010CAF8 != 0) {
        entity.vx = (ref->chunk->x << 13) + center.vx;
        entity.vz = (ref->chunk->z << 13) + center.vz;
        edge.vx = 0x3A681;
        edge.vz = 0x2195F;
        rot = WmGetRotFromEntityToEntity(&entity, &edge);
    } else {
        rot = WmGetRealCamRot();
    }
    edge.vx = (verts[tri->vert[0]].vx + verts[tri->vert[1]].vx) >> 1;
    edge.vz = (verts[tri->vert[0]].vz + verts[tri->vert[1]].vz) >> 1;
    best = (WmGetRotFromEntityToEntity(&center, &edge) - rot) & 0xFFF;
    if (best >= 0x800) {
        best = 0x1000 - best;
    }
    edge.vx = (verts[tri->vert[1]].vx + verts[tri->vert[2]].vx) >> 1;
    edge.vz = (verts[tri->vert[1]].vz + verts[tri->vert[2]].vz) >> 1;
    diff = (WmGetRotFromEntityToEntity(&center, &edge) - rot) & 0xFFF;
    if (diff >= 0x800) {
        diff = 0x1000 - diff;
    }
    if (diff < best) {
        best = diff;
        result = 2;
    }
    edge.vx = (verts[tri->vert[2]].vx + verts[tri->vert[0]].vx) >> 1;
    edge.vz = (verts[tri->vert[2]].vz + verts[tri->vert[0]].vz) >> 1;
    diff = (WmGetRotFromEntityToEntity(&center, &edge) - rot) & 0xFFF;
    if (diff >= 0x800) {
        diff = 0x1000 - diff;
    }
    if (diff < best) {
        result = 4;
    }
    return result;
}

static void GetTriangleCenter(WorldTriangleRef* arg0, VECTOR* arg1) {
    WorldTriangle* tri;
    WorldChunkHeader* chunk;
    SVECTOR* verts;

    if (arg1 == NULL) {
        return;
    }
    tri = arg0->tri;
    chunk = arg0->chunk;
    verts = chunk->verts;
    arg1->vx = ((verts[tri->vert[0]].vx + verts[tri->vert[1]].vx + verts[tri->vert[2]].vx) / 3) + (chunk->x << 13);
    arg1->vy = 0;
    arg1->vz =
        ((verts[tri->vert[0]].vz + verts[tri->vert[1]].vz + verts[tri->vert[2]].vz) / 3) + (arg0->chunk->z << 13);
}

void func_800B271C(s32 mode) {
    VECTOR center;
    s32 modelId;
    s32 slot;

    if (D_8010CA8C != 2) {
        return;
    }
    modelId = WmGetModelIdFromActiveEntity();
    slot = modelId == 41 ? 1 : (modelId == 42) * 2;
    switch (mode) {
    case 1:
        D_8010CAC0[slot] = D_8010CA20;
        D_8010CACC[slot] = 5;
        GetTriangleCenter(D_8010CAC0[slot], &center);
        WmSetActiveEntityPos(&center);
        break;
    case 2:
        D_8010CAC0[slot] = &D_8010C83C[2] < D_8010CA20 ? &D_8010C83C[2] : D_8010CA20;
        D_8010CACC[slot] = 7;
        GetTriangleCenter(D_8010CAC0[slot], &center);
        WmSetActiveEntityPos(&center);
        break;
    case 3:
        D_8010CAC0[slot] = &D_8010C83C[0] < D_8010CA20 ? &D_8010C83C[0] : D_8010CA20;
        WmSetActiveEntityWithModelId(4);
        GetTriangleCenter(D_8010CAC0[slot], &center);
        WmSetActiveEntityPos(&center);
        D_8010CACC[slot] = 7;
        break;
    }
    D_8010CAF0 = mode;
}

static void func_800B28CC(s32 arg0) {
    s32 param;

    if (D_8010CAF0 != 3) {
        if (arg0 != 1) {
            param = 0x26;
            if (arg0 == 2) {
                param = 0x2A;
            }
        } else {
            param = 0x29;
        }
    } else {
        param = 4;
    }
    WmSetActiveEntityWithModelId(param);
    switch (D_8010CAF0) {
    case 3:
        WmUnlinkActiveEntityFromAll();
        D_8010CAF0 = 0;
        break;
    case 1:
        if (WmIsActiveEntityRiding() != 0) {
            WmSetActiveEntityAsPcEntity();
            func_800BBD0C();
        } else {
            func_800AB988(WmGetModelIdFromActiveEntity(), 5);
        }
        break;
    case 2:
        func_800A9018();
        WmUnlinkActiveEntityFromAll();
        break;
    }
}

extern VECTOR D_8010CA90[3];
extern s32 D_8010CAD8[3];
extern s32 D_8010CAE4[3];

// Moves the three path followers (models 0x26, 0x29 and 0x2A, one per slot) along the triangle path
// in D_8010C83C, one triangle at a time, in the direction that bit 1 of their state gives.
void func_800B29CC(void) {
    SVECTOR move;
    VECTOR pos;
    VECTOR center;
    s32 i;
    s32 modelId;
    s32 flags;
    s32 dist;

    for (i = 0; i < 3; i++) {
        if (D_8010CACC[i] == 0) {
            continue;
        }
        if (D_8010CAF0 != 3) {
            if (i != 1) {
                modelId = 0x26;
                if (i == 2) {
                    modelId = 0x2A;
                }
            } else {
                modelId = 0x29;
            }
        } else {
            modelId = 4;
        }
        WmSetActiveEntityWithModelId(modelId);
        WmGetPosFromActiveEntity(&pos);
        flags = D_8010CACC[i];
        if (flags & 4) {
            if (pos.vx == 0 && pos.vz == 0) {
                GetTriangleCenter(D_8010CAC0[i], &pos);
                WmSetActiveEntityPos(&pos);
            } else {
                D_8010CACC[i] += 4;
            }
            continue;
        }
        if (!(flags & 8)) {
            continue;
        }
        if (flags & 1) {
            D_8010CACC[i] = flags & ~1;
            D_8010CAC0[i] += (flags & 2) - 1;
            GetTriangleCenter(D_8010CAC0[i], &D_8010CA90[i]);
            if (D_8010C83C < D_8010CAC0[i] && D_8010CAC0[i] < D_8010CA20) {
                GetTriangleCenter(D_8010CAC0[i] + (D_8010CACC[i] & 2) - 1, &center);
                D_8010CA90[i].vx = (center.vx + D_8010CA90[i].vx) >> 1;
                D_8010CA90[i].vz = (center.vz + D_8010CA90[i].vz) >> 1;
            }
            D_8010CAD8[i] = WmGetRotFromEntityToEntity(&pos, &D_8010CA90[i]);
            D_8010CAE4[i] = 0x7FFF;
        }
        move.vx = move.vy = 0;
        move.vz = 120;
        WmSetActiveEntityDirectionAndRot(D_8010CAD8[i]);
        WmRotateVectorByYAngle(&move, D_8010CAD8[i]);
        WmMoveActiveEntity(move.vx, move.vz);
        dist = ABS(pos.vx - D_8010CA90[i].vx) + ABS(pos.vz - D_8010CA90[i].vz);
        if (D_8010CAE4[i] < dist) {
            // Bit 1 set: step again unless the follower reached the end of the path. Clear: step back
            // unless it reached its first triangle (the first one past the start for slots 1 and 2).
            // NOLINTBEGIN(readability-avoid-nested-conditional-operator): only the nested ternary matches
            D_8010CACC[i] = (D_8010CACC[i] & 2) ? (D_8010CAC0[i] < D_8010CA20 ? D_8010CACC[i] | 1 : 0)
                                                : (&D_8010C83C[i] + (i > 0) < D_8010CAC0[i] ? D_8010CACC[i] | 1 : 0);
            // NOLINTEND(readability-avoid-nested-conditional-operator)
        }
        D_8010CAE4[i] = dist;
        if (D_8010CAF8 != 0 && ABS(pos.vx - 0x3A681) + ABS(pos.vz - 0x2195F) < 2000) {
            D_8010CACC[i] = 0;
        }
        if (D_8010CACC[i] == 0) {
            func_800B28CC(i);
            if (D_8010CAF0 == 2 && (i == 2 || (i == 1 && WmSetActiveEntityWithModelId(0x2A) == 0))) {
                func_800A1D54(0);
                func_800A2108(1, 5);
            }
        }
    }
}

static void UpdateWorldMode(void) {
    func_800B22E4();
    if (D_8010CAF4 != 0) {
        if (D_8010CA8C == 3) {
            D_8010CAF4 = 0;
            D_8010CA8C = 0;
            func_800A2108(1, 5);
        } else if (D_8010CA8C == 2) {
            func_800A1D54(1);
            func_800A45C4(6000);
            func_800A45D4(1500);
            func_800ABA18(8);
            D_8010CAF4 = 0;
        }
    }
    if (D_8010CAF0 == 3 && (D_8010CA8C == 2 || D_8010CA8C == 3) && D_8010CACC[0] == 0 && D_8010CACC[1] == 0) {
        func_800B271C(3);
    }
    func_800B29CC();
}

static void func_800B2F94(s32 arg0) { D_8010CAF0 = arg0; }

static s32 func_800B2FA4(void) { return D_8010CA8C != 2 ? -(D_8010CA8C == 3) : 1; }

static s32 func_800B2FD0(void) { return D_8010CACC[0] != 0 || D_8010CACC[1] != 0 || D_8010CACC[2] != 0; }

static void func_800B3018(void) {
    D_8010CAF4 = 1;
    if (D_8010CA8C != 1) {
        D_8010CA8C = 0;
    }
}

static void WmSnowReset(s16 arg0) {
    D_8010CAFC = arg0;
    D_8010CB10 = 0;
    D_8010CB0C = 0;
    D_8010CB08 = 0;
    D_8010CB04 = 0;
    D_8010CB00 = 0;
}

static s32 WmSnowUpdate(s32 arg0, s32 arg1) {
    VECTOR pos;
    s16 vec[3];
    s32 camRot;
    s16 angle;
    s32 step;

    camRot = WmGetRealCamRot();
    angle = camRot;
    if (D_8010CB04 == D_8010CB08) {
        D_8010CB10 = WmGetActiveEntityTotalRot() + camRot;
        WmFadeStartSnow(1);
        WmFadeStartSnow(2);
    } else if (D_8010CB04 < D_8010CB08) {
        WmSetActiveEntityDirection(D_8010CB10 - camRot);
    }
    step = 0;
    if (arg0 != 0 || D_8010CB04 < D_8010CB08) {
        step = 1;
    }
    D_8010CB04 -= step;
    if (D_8010CB04 <= 0) {
        D_8010CB04 = D_8010CB0C = func_800ADFC0() + 128;
        D_8010CB08 = (func_800ADFC0() >> 3) + 64;
        D_8010CB00 = ((func_800ADFC0() & 2) - 1) * 16;
    }
    if (D_8010CB04 >= D_8010CB08) {
        if (arg1 != 0) {
            if (WmSetActiveEntityWithModelId(D_8010CAFC + 21) == 0) {
                WmInsertInEntityStructList();
                WmInitActiveEntityStruct(D_8010CAFC + 21);
            }
            angle = -angle;
            vec[1] = 0;
            vec[0] = 0;
            vec[2] = 300;
            D_8010CAFC = (D_8010CAFC + 1) % 3;
            WmRotateVectorByYAngle(vec, angle);
            WmGetPosFromPcEntity(&pos);
            pos.vx = vec[0] + pos.vx;
            pos.vz = vec[2] + pos.vz;
            WmSetActiveEntityPos(&pos);
            func_800A94F4(angle);
            WmSetPcEntityAsActiveEntity();
        }
        if (D_8010CB04 >= D_8010CB08) {
            return 0;
        }
    }
    return D_8010CB00;
}

static s16 func_800B32F0(void) { return D_8010CAFC; }

static void func_800B3300(u32 arg0) {
    D_800C68E8[0].timer = arg0 & 0xFF;
    D_800C68E8[1].timer = (arg0 >> 8) & 0xFF;
    D_800C68E8[2].timer = (arg0 >> 0x10) & 0xFF;
    D_8010CB14 = arg0 >> 0x18;
    D_8010CB1C = 0;
    D_8010CB18 = 0;
}

static s32 func_800B3350(void) {
    return D_800C68E8[0].timer | (D_800C68E8[1].timer << 8) | (D_800C68E8[2].timer << 0x10) | (D_8010CB14 << 0x18);
}

// NOLINTBEGIN(readability-avoid-nested-conditional-operator): only the nested ternary matches
WorldSoundArea* func_800B338C(s16 arg0, s16 arg1) {
    return (arg0 == 5 && arg1 == 18)   ? D_800C68E8
           : (arg0 == 4 && arg1 == 17) ? &D_800C68E8[1]
           : (arg0 == 4 && arg1 == 14) ? &D_800C68E8[2]
                                       : NULL;
}
// NOLINTEND(readability-avoid-nested-conditional-operator)

// Shakes the terrain vertices of one sound area on the scratchpad and sets the push on the player (D_8010CB18,
// D_8010CB1C). The call of WmGetRotFromVector passes two arguments: the original had no third one here.
void func_800B3418(s16 x, s16 z) {
    SVECTOR rot;
    SVECTOR vec;
    VECTOR out;
    VECTOR out2;
    MATRIX m;
    WorldSoundArea* area;
    s8* p;
    s32 idx;
    s32 angle;
    s32 amount;

    area = func_800B338C(x, z);
    if (area != NULL && area->timer != 0) {
        rot.vx = 0;
        angle = (D_8010CB14 << 6) & 0xFFF;
        rot.vy = area->unk4;
        D_8010CB14++;
        rot.vz = (area->timer * rsin(angle)) >> 17;
        RotMatrix(&rot, &m);
        SetRotMatrix(&m);
        out.vz = 0;
        out.vx = 0;
        out.vy = 20000;
        TransMatrix(&m, &out);
        SetTransMatrix(&m);
        for (p = area->unk8; p < &area->unk8[12]; p++) {
            idx = *p;
            if (idx < 0) {
                break;
            }
            vec.vx = 0;
            vec.vy = ((SVECTOR*)0x1F800000)[idx].vy - 20000;
            vec.vz = 0;
            gte_ldv0(&vec);
            gte_rt();
            gte_stlvnl(&out);
            ((SVECTOR*)0x1F800000)[idx].vx += out.vx;
            ((SVECTOR*)0x1F800000)[idx].vy = out.vy;
            ((SVECTOR*)0x1F800000)[idx].vz += out.vz;
        }
        WmGetPosFromPcEntity(&out);
        WmExtractLoopCoordsTopBottomParts(&out, &vec, NULL, NULL);
        if (func_800A7E7C()) {
            SVECTOR dir = {0, 0, 0x28, 0};

            WmRotateVectorByYAngle(&dir, ((s16 (*)(s32, s32))WmGetRotFromVector)(area->x - vec.vx, area->z - vec.vz));
            D_8010CB18 = dir.vx;
            D_8010CB1C = dir.vz;
        } else {
            amount = 0xDAC - ABS(vec.vx - area->x) - ABS(vec.vz - area->z) >= 0
                         ? (area->timer * (0xDAC - ABS(vec.vx - area->x) - ABS(vec.vz - area->z))) >> 12
                         : 0;
            rot.vx = 0;
            rot.vy = area->unk4;
            rot.vz = (amount * rcos(angle)) >> 16;
            RotMatrix(&rot, &m);
            SetRotMatrix(&m);
            vec.vx = 0;
            vec.vy = out.vy - 20000;
            vec.vz = 0;
            gte_ldv0(&vec);
            gte_rt();
            gte_stlvnl(&out2);
            D_8010CB18 = out2.vx >> 4;
            D_8010CB1C = out2.vz >> 4;
        }
    } else {
        D_8010CB18 = D_8010CB1C = 0;
    }
}

static void func_800B37E0(s32* arg0, s32* arg1) {
    if (arg0 != NULL) {
        *arg0 += D_8010CB18;
    }
    if (arg1 != NULL) {
        *arg1 += D_8010CB1C;
    }
}

void WmUpdateAmbientSoundTimers(void) {
    VECTOR pos;
    s16 x;
    s16 z;
    WorldSoundArea* area;
    WorldSoundArea* it;

    if (WmGetPcEntityTerrainId() == 14 && (InputReadPads() & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT))) {
        WmGetPosFromPcEntity(&pos);
        WmExtractLoopCoordsTopBottomParts(&pos, NULL, &x, &z);
        area = func_800B338C(x, z);
        if (area != NULL && area->timer < 100) {
            area->timer += 10;
        }
        ToggleAmbientSound(203);
    }
    for (it = D_800C68E8; it < &D_800C68E8[3]; it++) {
        if ((it->timer -= it->timer > 0) == 1) {
            ToggleAmbientSound(-203);
        }
    }
}

static void InitEffectPool(void) {
    s32 off;
    s32 next;
    s32 i;

    next = (s32)&D_8010D930;
    off = 30 * sizeof(WorldSprite);
    do {
        *(s32*)&D_8010CB24[off] = next;
        off -= sizeof(WorldSprite);
        next -= sizeof(WorldSprite);
    } while (off >= 0);

    i = 4;
    D_8010D930 = 0;
    D_8010D9A4 = D_8010CB24;
    D_8010D9B0 = 0;
    D_8010D9AC = 0;
    D_8010D9A8 = 0;
    D_8010D9B4 = 0;
    do {
        ((u8*)D_8010D9B8)[i + 2] = 0; // WorldEffectSlot.interval
        i -= 4;
    } while (i >= 0);
}

typedef struct {
    u8 type;
    u8 rotate;
    u8 unk2;
    u8 unk3;
} WorldSpriteInit;
extern WorldSpriteInit D_800C6924[];

// Takes a sprite from the free list and starts it at the scratchpad position: the velocity and the
// spawn offset on the scratchpad are rotated about Y by their own angles.
void func_800B39B4(s16 offsetAngle, s16 velocityAngle, s16 effect, s16 gravity) {
    MATRIX matrix;
    SVECTOR rot;
    VECTOR result;
    VECTOR* pos;
    WorldSprite* sprite;
    s32 i;

    sprite = (WorldSprite*)D_8010D9A4;
    if (sprite == NULL) {
        return;
    }
    D_8010D9A4 = (u8*)sprite->next;
    sprite->next = D_8010D9A8;
    D_8010D9A8 = sprite;
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    SetTransMatrix(&matrix);
    rot.vx = rot.vz = 0;
    rot.vy = velocityAngle;
    RotMatrix(&rot, &matrix);
    SetRotMatrix(&matrix);
    gte_ldv0((SVECTOR*)0x1F800010);
    gte_rtv0tr();
    gte_stlvnl(&result);
    sprite->velocityX = result.vx;
    sprite->velocityY = result.vy;
    sprite->velocityZ = result.vz;
    pos = (VECTOR*)0x1F800000;
    *(VECTOR*)&sprite->x = *pos;
    rot.vy = offsetAngle;
    RotMatrix(&rot, &matrix);
    SetRotMatrix(&matrix);
    gte_ldv0((SVECTOR*)0x1F800018);
    gte_rtv0tr();
    gte_stlvnl(&result);
    sprite->x = pos->vx + result.vx;
    sprite->y = pos->vy + result.vy;
    sprite->z = pos->vz + result.vz;
    sprite->rotY = *(u16*)0x1F800020 ^ 0x800;
    sprite->gravity = gravity;
    sprite->type = D_800C6924[effect].type;
    sprite->rotate = D_800C6924[effect].rotate;
    sprite->unk1D = D_800C6A10[sprite->type].duration & 0x7F;
    sprite->unk10 = 0;
    for (i = 0; i < 2; i++) {
        SetPolyFT4(&sprite->prims[i]);
        sprite->prims[i].r0 = sprite->prims[i].g0 = sprite->prims[i].b0 = sprite->unk20 =
            ((D_800C6A10[sprite->type].flags & 0x1C) != 8) << 7;
    }
}

// Draws one sprite frame as a quad that faces the camera: upright, or flat on the ground when rotate is set.
void func_800B3C40(POLY_FT4* poly, WorldSpriteFrame* frame, SVECTOR* pos, s16 rotate) {
    SVECTOR corner;
    SVECTOR v[4];
    VECTOR trans;
    VECTOR out;
    MATRIX m;
    s32 sz0;
    s32 sz1;
    s32 sz2;
    s32 minz;
    s32 minz2;

    trans.vx = trans.vy = trans.vz = 0;
    TransMatrix(&m, &trans);
    SetTransMatrix(&m);
    corner.vx = -frame->width << 3;
    if (rotate) {
        corner.vy = 0;
        corner.vz = -frame->height << 3;
    } else {
        corner.vy = -frame->height << 3;
        corner.vz = 0;
    }
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[0].vx = out.vx;
    v[0].vy = out.vy;
    v[0].vz = out.vz;
    corner.vx += frame->width << 4;
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[1].vx = out.vx;
    v[1].vy = out.vy;
    v[1].vz = out.vz;
    if (rotate) {
        corner.vz += frame->height << 4;
    } else {
        corner.vy += frame->height << 4;
    }
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[3].vx = out.vx;
    v[3].vy = out.vy;
    v[3].vz = out.vz;
    corner.vx -= frame->width << 4;
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[2].vx = out.vx;
    v[2].vy = out.vy;
    v[2].vz = out.vz;
    poly->u0 = poly->u2 = frame->u0;
    poly->u1 = poly->u3 = frame->u1;
    poly->v0 = poly->v1 = frame->v0;
    poly->v2 = poly->v3 = frame->v1;
    poly->clut = frame->clut;
    poly->tpage = getTPage(0, frame->flags, 640, 256);
    setSemiTrans(poly, 1);
    WmApplyViewMatrix();
    gte_ldv0(pos);
    gte_rt();
    gte_stlvnl(&out);
    TransMatrix(&m, &out);
    SetTransMatrix(&m);
    gte_ldv3(&v[0], &v[1], &v[2]);
    gte_rtpt();
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
    gte_stsz3(&sz0, &sz1, &sz2);
    minz = sz0;
    if (sz1 < minz) {
        minz = sz1;
    }
    if (sz2 < minz) {
        minz = sz2;
    }
    sz0 = minz;
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy2(&poly->x3);
    gte_stsz(&sz1);
    minz2 = sz0;
    if (sz1 < sz0) {
        minz2 = sz1;
    }
    sz0 = minz2 >> 4;
    if (sz0 >= 0 && sz0 < 0x1000) {
        addPrim(&D_800BD130[sz0], poly);
    }
}

void WmDrawBillboardSprites(void) {
    s32 dz;
    WorldSprite* node;
    s32 dy;
    s32 dx;
    VECTOR pos;
    SVECTOR v;
    SVECTOR rot;
    MATRIX rotMat;
    MATRIX camMat;
    MATRIX worldMat;

    rot.vx = 0;
    rot.vy = -WmGetRealCamRot();
    rot.vz = 0;
    RotMatrixYXZ(&rot, &worldMat);
    rot.vx = -func_800A2078();
    RotMatrixYXZ(&rot, &camMat);
    func_800A6B8C(&pos);
    for (node = D_8010D9A8; node != NULL; node = node->next) {
        dx = node->x - pos.vx;
        dy = node->y - D_80116508;
        dz = node->z - pos.vz;
        if (dx > -30000 && dx < 30000 && dz > -30000 && dz < 30000) {
            v.vx = dx;
            v.vy = dy - WmGetHorizonCurveDrop(dx, dz);
            v.vz = dz;
            if (node->rotate != 0) {
                rot.vz = 0;
                rot.vx = 0;
                rot.vy = node->rotY;
                RotMatrix(&rot, &rotMat);
                SetRotMatrix(&rotMat);
            } else {
                SetRotMatrix(&camMat);
            }
            func_800B3C40(&node->prims[WmGetCurrRenderBufferId()], &D_800C6A10[node->type], &v, node->rotate);
        }
    }
}

// Moves every active sprite one frame, runs the fade of its animation frame, and frees it when the animation ends.
void func_800B4244(void) {
    WorldSprite* sprite;
    WorldSprite* prev;
    POLY_FT4* prim;
    WorldSpriteFrame* anim;
    s32 frame;
    s32 next;
    u8 level;

    prev = NULL;
    sprite = D_8010D9A8;
    while (sprite != NULL) {
        prim = &sprite->prims[WmGetCurrRenderBufferId()];
        sprite->x += sprite->velocityX;
        sprite->y += sprite->velocityY;
        sprite->z += sprite->velocityZ;
        sprite->velocityY -= sprite->gravity;
        anim = &D_800C6A10[sprite->type];
        if (anim->flags == 2) {
            prim->r0 = prim->g0 = prim->b0 = --sprite->unk20;
        } else {
            switch (anim->flags & 0x1C) {
            case 4:
                sprite->unk20 -= 12;
                if (sprite->unk20 < 0) {
                    sprite->unk20 = 0;
                }
                prim->r0 = prim->g0 = prim->b0 = sprite->unk20;
                anim->width = anim->height = anim->height + 0x10;
                break;
            case 8:
                if (sprite->unk10 == 0) {
                    level = sprite->unk20 += 8;
                    prim->r0 = prim->g0 = prim->b0 = level;
                    if (level >= 0x80) {
                        sprite->unk10 = 1;
                    }
                } else {
                    sprite->unk20 -= 8;
                    if (sprite->unk20 < 0) {
                        sprite->unk20 = 0;
                    }
                    prim->r0 = prim->g0 = prim->b0 = sprite->unk20;
                }
                break;
            case 12:
                if (sprite->unk10 == 0) {
                    sprite->unk10 = 1;
                    sprite->velocityY = 200;
                    sprite->gravity = 30;
                }
                break;
            case 16:
                sprite->unk20 -= 16;
                if (sprite->unk20 < 0) {
                    sprite->unk20 = 0;
                }
                prim->r0 = prim->g0 = prim->b0 = sprite->unk20;
                break;
            case 20:
                sprite->unk20 -= 8;
                if (sprite->unk20 < 0) {
                    sprite->unk20 = 0;
                }
                prim->r0 = prim->g0 = prim->b0 = sprite->unk20;
                break;
            case 24:
                frame = anim->height;
                if (anim->width >= 0x20) {
                    next = frame;
                } else if (anim->width & 0xF) {
                    next = frame + 3;
                } else {
                    next = frame - 5;
                }
                anim->width = anim->height = next;
                break;
            }
        }
        if (--sprite->unk1D == 0) {
            sprite->unk1D = D_800C6A10[++sprite->type].duration;
            if (sprite->unk1D & 0x80) {
                if ((anim->flags & 0x1C) == 0x18) {
                    while (!((sprite->unk1D = D_800C6A10[--sprite->type].duration) & 0x80)) {
                    }
                    sprite->unk1D &= 0x7F;
                } else {
                    if (prev != NULL) {
                        prev->next = sprite->next;
                    } else {
                        D_8010D9A8 = sprite->next;
                    }
                    sprite->next = (WorldSprite*)D_8010D9AC;
                    D_8010D9AC = (s32)sprite;
                    if (D_8010D9B0 == 0) {
                        D_8010D9B0 = (s32)sprite;
                    }
                    if (prev != NULL) {
                        sprite = prev->next;
                    } else {
                        sprite = D_8010D9A8;
                    }
                    continue;
                }
            }
        }
        prev = sprite;
        sprite = sprite->next;
    }
    D_8010D9B4++;
}

// Scratchpad input of func_800B39B4: spawn position, velocity, spawn offset and Y rotation.
#define EFFECT_POS ((VECTOR*)0x1F800000)
#define EFFECT_VELOCITY ((SVECTOR*)0x1F800010)
#define EFFECT_OFFSET ((SVECTOR*)0x1F800018)
#define EFFECT_ROT_Y (*(s16*)0x1F800020)

// Distance between two coordinates.
#define WM_DIFF(a, b) ((a) - (b) > 0 ? (a) - (b) : (b) - (a))

// Spawns the effects of one actor for this frame, chosen by its model, its terrain (walkmesh) and its frame.
void func_800B45DC(WorldActor* actor, s32 moving) {
    VECTOR out;
    SVECTOR angles;
    MATRIX m;
    s32 rot;
    s32 walk;
    s32 mod3;
    s32 mod6;
    s32 shift;
    s32 angle;
    s32 effect;

    rot = actor->unk3C + (s16)actor->unk3E;
    walk = actor->walkmesh & 0x1F;
    EFFECT_ROT_Y = rot;
    *EFFECT_POS = actor->altPos;
    EFFECT_VELOCITY->vx = EFFECT_VELOCITY->vy = EFFECT_VELOCITY->vz = 0;
    EFFECT_OFFSET->vx = EFFECT_OFFSET->vy = EFFECT_OFFSET->vz = 0;
    if (actor->actorType == 3) {
        if (moving && func_800B716C() && func_800A369C() >= 0) {
            if (WM_DIFF(actor->pos.vx, actor->altPos.vx) + WM_DIFF(actor->pos.vz, actor->altPos.vz) > 100) {
                mod3 = (u32)D_8010D9B4 % 3;
                mod6 = (u32)D_8010D9B4 % 6;
                shift = func_800A1DC0();
                *EFFECT_POS = actor->pos;
                EFFECT_OFFSET->vx = 300;
                angle = rot + shift * 4;
                EFFECT_OFFSET->vy = 400 - (shift < 0 ? 0 : shift);
                EFFECT_OFFSET->vz = -90;
                func_800B39B4(angle, 0, shift * 4 >= 200 ? mod3 + 39 : mod3 + 36, 0);
                func_800B39B4(angle, 0, mod6 + 50, 0);
                EFFECT_OFFSET->vx = -300;
                EFFECT_OFFSET->vy = 400 + (shift > 0 ? 0 : shift);
                func_800B39B4(angle, 0, shift * 4 > -200 ? mod3 + 39 : mod3 + 36, 0);
                func_800B39B4(angle, 0, mod6 + 50, 0);
                EFFECT_OFFSET->vy = 300;
                EFFECT_OFFSET->vx = 0;
                EFFECT_OFFSET->vz = -300;
                func_800B39B4(angle, 0, mod3 + 42, 0);
                func_800B39B4(angle, 0, mod6 + 50, 0);
            }
        }
        if (walk >= 3 && walk <= 7 && actor->pos.vy < actor->unk42 + 1000 && actor->unk53 % 3 == 0) {
            EFFECT_OFFSET->vx = EFFECT_OFFSET->vy = EFFECT_OFFSET->vz = 0;
            EFFECT_VELOCITY->vx = (actor->pos.vx - actor->altPos.vx) >> 1;
            EFFECT_VELOCITY->vy = 50;
            EFFECT_VELOCITY->vz = (actor->pos.vz - actor->altPos.vz) >> 1;
            if (ABS(EFFECT_VELOCITY->vx) + ABS(EFFECT_VELOCITY->vz) > 25) {
                EFFECT_POS->vx -= EFFECT_VELOCITY->vx * 4;
                EFFECT_POS->vy = actor->unk42;
                EFFECT_POS->vz -= EFFECT_VELOCITY->vz * 4;
                func_800B39B4(0, 0x700, 0, 0);
                func_800B39B4(0, 0x900, 1, 0);
            }
        }
    } else if (moving && func_800A92F8(actor->actorType) && (actor->unk53 == 2 || actor->unk53 == 14) &&
               ((0x01110701 >> walk) & 1)) {
        EFFECT_VELOCITY->vx = actor->pos.vx - actor->altPos.vx;
        EFFECT_VELOCITY->vy = 100;
        EFFECT_VELOCITY->vz = actor->pos.vz - actor->altPos.vz;
        EFFECT_POS->vx -= EFFECT_VELOCITY->vx;
        EFFECT_POS->vy += 100;
        EFFECT_POS->vz -= EFFECT_VELOCITY->vz;
        func_800B39B4(0, 0x800, walk == 10 ? 5 : 6, 50);
    } else if (walk == 10 && WmGetWmId() != 3 && moving) {
        if (WmIsModelIdInMask(7, actor->actorType) && (actor->unk53 == 1 || actor->unk53 == 8)) {
            EFFECT_OFFSET->vz = 40;
            func_800B39B4(rot + (actor->unk53 >> 3 ? 0x400 : 0xC00), 0, actor->unk53 >> 3 ? 2 : 3, 0);
        } else if (func_800A92F8(actor->actorType) && (actor->unk53 == 1 || actor->unk53 == 13)) {
            EFFECT_OFFSET->vz = 120;
            func_800B39B4(rot + (actor->unk53 >> 3 ? 0xC00 : 0x400), 0, 4, 0);
        }
    } else if (WmIsModelIdInMask(7, actor->actorType) && ((walk & 0xF) == 8 || walk == 28) &&
               (actor->unk53 == 1 || actor->unk53 == 8)) {
        EFFECT_VELOCITY->vx = 0;
        EFFECT_VELOCITY->vy = 20;
        EFFECT_VELOCITY->vz = 0;
        func_800B39B4(0, 0, 8, 0);
    } else if (WmIsModelIdInMask(0x20, actor->actorType) && !WmIsPcEntityPosNeedRecalculation()) {
        if (moving && actor->unk53 % 3 == 0) {
            EFFECT_OFFSET->vx = 400;
            func_800B39B4(rot, 0, 9, 0);
            EFFECT_OFFSET->vx = -500;
            func_800B39B4(rot, 0, 9, 0);
        }
    } else if (moving && (WmIsModelIdInMask(7, actor->actorType) || func_800A92F8(actor->actorType)) &&
               (walk == 1 || walk == 25) && actor->unk53 % 3 == 0) {
        EFFECT_POS->vy += 300;
        func_800B39B4(rot, 0, 10, 0);
    } else if (WmIsModelIdInMask(7, actor->actorType) && walk == 7) {
        if (moving && (actor->unk53 == 1 || actor->unk53 == 8)) {
            EFFECT_VELOCITY->vx = actor->pos.vx - actor->altPos.vx;
            EFFECT_VELOCITY->vz = actor->pos.vz - actor->altPos.vz;
            func_800B39B4(0, 0x800, 12, 0);
        }
    } else if (moving && func_800A92F8(actor->actorType) && walk >= 3 && walk <= 7 &&
               (actor->unk53 == 1 || actor->unk53 == 13)) {
        EFFECT_OFFSET->vz = -100;
        func_800B39B4(rot, 0, 13, 0);
    } else if (moving && actor->actorType == 6) {
        if ((walk == 1 || walk == 25) && actor->unk53 % 3 == 0) {
            EFFECT_POS->vy += 300;
            func_800B39B4(0, 0, 14, 0);
        } else if (actor->unk53 % 3 == 0) {
            effect = walk == 4 ? 15 : 16;
            EFFECT_VELOCITY->vy = 20;
            EFFECT_OFFSET->vy = 100;
            EFFECT_OFFSET->vz = -300;
            EFFECT_OFFSET->vx = 150;
            m.t[0] = m.t[1] = m.t[2] = 0;
            SetTransMatrix(&m);
            m.m[0][0] = m.m[1][1] = m.m[2][2] = 0x1000;
            m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
            func_800AB36C(&angles);
            RotMatrixY(rot, &m);
            RotMatrixX(angles.vx, &m);
            RotMatrixZ(angles.vz, &m);
            SetRotMatrix(&m);
            gte_ldv0(EFFECT_OFFSET);
            gte_rt();
            gte_stlvnl(&out);
            EFFECT_OFFSET->vx = out.vx;
            EFFECT_OFFSET->vy = out.vy;
            EFFECT_OFFSET->vz = out.vz;
            func_800B39B4(0, 0, effect, 10);
            SetRotMatrix(&m);
            EFFECT_OFFSET->vx = -150;
            EFFECT_OFFSET->vy = 100;
            EFFECT_OFFSET->vz = -300;
            gte_ldv0(EFFECT_OFFSET);
            gte_rt();
            gte_stlvnl(&out);
            EFFECT_OFFSET->vx = out.vx;
            EFFECT_OFFSET->vy = out.vy;
            EFFECT_OFFSET->vz = out.vz;
            func_800B39B4(0, 0, effect, 10);
        }
    } else if (moving && actor->actorType == 13) {
        if (WmGetWmId() == 2 && !(actor->unk53 & 7)) {
            EFFECT_OFFSET->vy = 200;
            EFFECT_OFFSET->vz = -400;
            EFFECT_VELOCITY->vy = 50;
            func_800B39B4(rot, rot, 17, 0);
        } else if (WmGetWmId() == 0) {
            EFFECT_OFFSET->vy = 240;
            EFFECT_OFFSET->vz = -500;
            func_800B39B4(rot, 0, (D_8010D9B4 & 3) + 45, 0);
        }
    } else if (moving && actor->actorType == 30 && !(actor->unk53 & 0xF)) {
        EFFECT_OFFSET->vx = 600;
        EFFECT_OFFSET->vy = 1000;
        EFFECT_OFFSET->vz = -400;
        EFFECT_VELOCITY->vy = 50;
        func_800B39B4(rot, rot, 17, 0);
        EFFECT_OFFSET->vx = -600;
        EFFECT_OFFSET->vy = 1000;
        EFFECT_OFFSET->vz = -400;
        EFFECT_VELOCITY->vy = 50;
        func_800B39B4(rot, rot, 17, 0);
    } else if (moving && actor->actorType == 8 && !(actor->unk53 & 3)) {
        EFFECT_OFFSET->vz = -700;
        func_800B39B4(rot, 0, 18, 0);
    }
}

void ResetEffectState(void) {
    u8* p;

    *(s16*)0x1F800010 = 0;
    *(s16*)0x1F800012 = 0x32;
    *(s16*)0x1F800014 = 0;
    *(s16*)0x1F800020 = 0;
    WmGetPosFromPcEntity((VECTOR*)0x1F800000);
    *(s16*)0x1F80001C = 0;
    *(s16*)0x1F80001A = 0;
    *(s16*)0x1F800018 = 0;
    func_800B39B4(0, 0, 7, 0);
    p = (u8*)&D_800C6A10[D_800C6940];
    p[3] = 0x10;
    p[2] = 0x10;
}

extern u8 D_800C6A08;

// Spawns the effect sprites of one effect type at the actor's position.
void func_800B5314(WorldActor* actor, s32 type) {
    WorldSpriteFrame* frame;
    s32 angle;

    EFFECT_ROT_Y = actor->unk3C;
    *EFFECT_POS = actor->altPos;
    EFFECT_VELOCITY->vx = EFFECT_VELOCITY->vy = EFFECT_VELOCITY->vz = 0;
    EFFECT_OFFSET->vx = EFFECT_OFFSET->vy = EFFECT_OFFSET->vz = 0;
    switch (type) {
    case 20:
    case 21:
    case 22:
        EFFECT_OFFSET->vy = func_800A1D04() == 0 ? 600 : 300;
        EFFECT_OFFSET->vz = -200;
        func_800B39B4(actor->unk3C, 0, type, 0);
        break;
    case 23:
        EFFECT_OFFSET->vy = func_800A1D04() == 0 ? 600 : 300;
        EFFECT_OFFSET->vz = -200;
        EFFECT_VELOCITY->vy = 50;
        func_800B39B4(actor->unk3C, 0, type, 0);
        break;
    case 1:
        EFFECT_ROT_Y = 0;
        EFFECT_OFFSET->vz = 500;
        EFFECT_VELOCITY->vz = 30;
        func_800B39B4(0, 0, 0x1C, 0);
        EFFECT_OFFSET->vz = -500;
        EFFECT_VELOCITY->vz = -30;
        func_800B39B4(0, 0, 0x20, 0);
        EFFECT_OFFSET->vz = 0x161;
        EFFECT_VELOCITY->vz = 0x15;
        EFFECT_OFFSET->vx = 0x161;
        EFFECT_VELOCITY->vx = 0x15;
        func_800B39B4(0, 0, 0x23, 0);
        EFFECT_OFFSET->vx = -0x161;
        EFFECT_VELOCITY->vx = -0x15;
        func_800B39B4(0, 0, 0x1D, 0);
        EFFECT_OFFSET->vz = -0x161;
        EFFECT_VELOCITY->vz = -0x15;
        func_800B39B4(0, 0, 0x1F, 0);
        EFFECT_OFFSET->vx = 0x161;
        EFFECT_VELOCITY->vx = 0x15;
        func_800B39B4(0, 0, 0x21, 0);
        EFFECT_OFFSET->vz = 0;
        EFFECT_VELOCITY->vz = 0;
        EFFECT_OFFSET->vx = 500;
        EFFECT_VELOCITY->vx = 30;
        func_800B39B4(0, 0, 0x22, 0);
        EFFECT_OFFSET->vx = -500;
        EFFECT_VELOCITY->vx = -30;
        func_800B39B4(0, 0, 0x1E, 0);
        break;
    case 2:
        angle = func_800ADFC0() << 4;
        EFFECT_VELOCITY->vx = rcos(angle) >> 6;
        EFFECT_VELOCITY->vy = 120;
        EFFECT_OFFSET->vz = 500;
        func_800B39B4(angle, 0, 0x31, 20);
        break;
    case 3:
        EFFECT_OFFSET->vy = 300;
        EFFECT_OFFSET->vz = -1000;
        EFFECT_VELOCITY->vy = 20;
        EFFECT_VELOCITY->vz = -10;
        func_800B39B4(actor->unk3C, actor->unk3C + (func_800ADFC0() - 0x80) * 8, 0x38, 1);
        break;
    case 4:
        EFFECT_OFFSET->vx = 30;
        EFFECT_OFFSET->vy = 400;
        EFFECT_OFFSET->vz = 500;
        func_800B39B4(actor->unk3C, 0, 0x39, 0);
        frame = &D_800C6A10[D_800C6A08];
        frame->width = frame->height = 11;
        break;
    case 5:
        EFFECT_OFFSET->vx = 30;
        EFFECT_OFFSET->vy = 400;
        EFFECT_OFFSET->vz = 500;
        func_800B39B4(actor->unk3C, 0, 0x3A, 0);
        break;
    case 6:
        EFFECT_VELOCITY->vy = 50;
        EFFECT_ROT_Y = 0;
        func_800B39B4(0, 0, 7, 0);
        frame = &D_800C6A10[D_800C6940];
        frame->width = frame->height = 16;
        break;
    }
}

static void func_800B579C(s32 arg0, u8 arg1, u8 arg2, u8 arg3) {
    WorldEffectSlot* slot = &D_8010D9B8[arg0];

    slot->modelId = arg1;
    slot->unk1 = arg2;
    slot->interval = arg3;
    slot->timer = 0;
}

static void func_800B57C0(s32 arg0) { D_8010D9B8[arg0].interval = 0; }

static void WmUpdateEffects(void) {
    WorldEffectSlot* slot;
    WorldActor* actor;
    s32* tail;
    u8* head;
    s32 timer;

    if (D_8010D9AC != 0) {
        tail = (s32*)D_8010D9B0;
        if (tail != NULL) {
            head = D_8010D9A4;
            D_8010D9A4 = (u8*)D_8010D9AC;
            D_8010D9B0 = 0;
            D_8010D9AC = 0;
            *tail = (s32)head;
        }
    }
    WmDrawBillboardSprites();
    func_800B4244();
    for (slot = D_8010D9B8; slot < &D_8010D9B8[2]; slot++) {
        if (slot->interval > 0) {
            timer = slot->timer;
            slot->timer = timer - 1;
            if ((s8)timer < 2) {
                if (WmSetActiveEntityWithModelId(slot->modelId) != 0) {
                    slot->timer = slot->interval;
                    actor = WmGetActiveEntity(slot->modelId);
                    func_800B5314(actor, slot->unk1);
                } else {
                    slot->interval = 0;
                }
            }
        }
    }
}

static void WmCreateShadowPacket(POLY_FT4* prims, RECT* rect) {
    s32 i;
    s32 tpage;

    if (prims != NULL && rect != NULL) {
        i = 0;
        do {
            setlen(prims, 9);
            setcode(prims, 0x2E);
            prims->r0 = prims->g0 = prims->b0 = 0x20;
            prims->clut = 0x7CC4;
            if (GetGraphType() == 1 || GetGraphType() == 2) {
                tpage = 0x129;
            } else {
                tpage = 0x59;
            }
            prims->tpage = tpage;
            prims->u0 = prims->u2 = rect->x;
            prims->v0 = prims->v1 = rect->y;
            prims->u1 = prims->u3 = rect->x + rect->w;
            prims->v2 = prims->v3 = rect->y + rect->h;
            prims++;
            i++;
        } while (i < 2);
    }
}

void WmDrawGroundQuad(s16 halfX, s16 halfZ, s16 y, s16 angle, POLY_FT4* prim, s32 offsetY) {
    SVECTOR v[4];
    SVECTOR rot;
    SVECTOR pos;
    MATRIX rotMatrix;
    MATRIX m;
    s32 sz0;
    s32 sz1;
    s32 sz2;
    s32 minz;
    s32 minz2;
    s32 otz;

    pos.vx = prim->pad1;
    pos.vy = -D_80116508;
    pos.vz = prim->pad2;
    WmSetTranslationVectorInScreenSpace(&pos);
    v[1].vx = v[3].vx = halfX;
    v[2].vz = v[3].vz = halfZ;
    v[0].vx = v[2].vx = -halfX;
    v[0].vz = v[1].vz = -halfZ;
    v[0].vy = v[1].vy = v[2].vy = v[3].vy = y;
    rot.vx = rot.vz = 0;
    rot.vy = angle;
    RotMatrix(&rot, &rotMatrix);
    MulRotMatrix0(&rotMatrix, &m);
    SetRotMatrix(&m);
    gte_ldv3(&v[0], &v[1], &v[2]);
    gte_rtpt();
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_stsz3(&sz0, &sz1, &sz2);
    minz = sz0;
    if (sz1 < minz) {
        minz = sz1;
    }
    if (sz2 < minz) {
        minz = sz2;
    }
    sz0 = minz;
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy2(&prim->x3);
    prim->y0 = offsetY + prim->y0;
    prim->y1 = offsetY + prim->y1;
    prim->y2 = offsetY + prim->y2;
    prim->y3 = offsetY + prim->y3;
    gte_stsz(&sz1);
    minz2 = sz0;
    if (sz1 < sz0) {
        minz2 = sz1;
    }
    sz0 = minz2 >> 4;
    if (sz0 >= 0 && sz0 < 0x1000) {
        addPrim(&D_800BD130[sz0], prim);
    }
}

void func_800B5C7C(WorldActor* actor) {
    POLY_FT4* prim;
    s32 brightness;
    s32 halfZ;
    s16 halfX;

    brightness = 32 - ((actor->pos.vy - actor->unk48) >> 8);
    if (brightness < 0) {
        brightness = 0;
    }
    prim = &actor->prims[WmGetCurrRenderBufferId()];
    prim->r0 = prim->g0 = prim->b0 = brightness;
    halfZ = 100 - ((actor->pos.vy - actor->unk48) >> 6);
    switch (actor->actorType) {
    case 4:
    case 19:
    case 41:
    case 42:
        halfZ = (u32)(halfZ * 3) >> 1;
        halfX = halfZ;
        break;
    case 3:
        halfX = halfZ * 2;
        halfZ = (u32)halfZ * 6;
        break;
    case 11:
        halfX = halfZ * 6;
        halfZ *= 12;
        break;
    default:
        halfX = halfZ;
        break;
    }
    WmDrawGroundQuad(
        halfX, halfZ, actor->unk48, (u16)actor->unk3C + (actor->unk3E + 0x800) + func_800A1DC0() * 4, prim, 0);
}

void WmSetCalculateAllPartsLighting(FieldModelEntry* model) {
    u8* part;
    s32 i;

    part = model->partsOffset + model->modelData;
    if (part == NULL) {
        return;
    }
    for (i = 0; i < model->partCount; i++) {
        *part = 1;
        part += 0x20;
    }
}

// Poses one model for this frame: the transform, the lighting type by walkmesh and actor type, the bone matrices,
// the shadow packets of type 12, and the distance fade of the far models.
void WmUpdateModelByAnimationFrame(FieldModelEntry* model, WorldActor* actor, s16 animId, s16 frame, SVECTOR* rot) {
    MATRIX m;
    MATRIX identity;
    u8* packet;
    u32* matrixDst;
    u32* matrixSrc;
    s32 walkmesh;
    s32 brightness;
    u8 actorType;

    packet = (u8*)0x1F800000;
    actorType = actor != NULL ? actor->actorType : 0xFF;
    WmSetModelTransformMatrix(model, rot, &m, actorType == WmGetModelIdFromPcEntity());
    walkmesh = actor != NULL ? actor->walkmesh & 0x1F : 0;
    model->kawaiType = -1;
    if ((((0x060400FA >> walkmesh) & 1) && WmGetWmId() != 2 && actorType != 3 && actorType != 0x19) ||
        actorType == 0x1D) {
        model->kawaiType = 0xC;
    }
    if (actor != NULL && actor->unk5E == 0xC && model->kawaiType <= 0) {
        WmSetCalculateAllPartsLighting(model);
    }
    if (actor != NULL) {
        actor->unk5E = model->kawaiType;
    }
    if (model->kawaiType > 0 && (model->kawaiType == 4 || model->kawaiType == 8 || model->kawaiType == 9 ||
                                 model->kawaiType == 11 || model->kawaiType == 12)) {
        identity.m[0][0] = identity.m[1][1] = identity.m[2][2] = 0x1000;
        identity.t[0] = identity.t[1] = identity.t[2] = 0;
        identity.m[0][1] = identity.m[0][2] = identity.m[1][0] = identity.m[1][2] = identity.m[2][0] =
            identity.m[2][1] = 0;
        *(s32*)0x1F800000 = 3;
        WmCalculateBoneMatrixes(model, &identity, animId, frame);
        matrixDst = (u32*)model->partMatrices;
        matrixSrc = (u32*)&m;
        matrixDst[0] = matrixSrc[0];
        matrixDst[1] = matrixSrc[1];
        matrixDst[2] = matrixSrc[2];
        matrixDst[3] = matrixSrc[3];
        matrixDst[4] = matrixSrc[4];
        matrixDst[5] = matrixSrc[5];
        matrixDst[6] = matrixSrc[6];
        matrixDst[7] = matrixSrc[7];
    } else {
        *(s32*)0x1F800000 = 3;
        WmCalculateBoneMatrixes(model, &m, animId, frame);
    }
    if (actor != NULL && model->kawaiType == 0xC) {
        packet[0] = 0;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0;
        packet[4] = 1;
        packet[5] = 0;
        packet[6] = 0;
        packet[7] = 0;
        packet[8] = -((actor->pos.vy - actor->unk42 + actor->yOffset) >> 2);
        packet[9] = -((actor->pos.vy - actor->unk42 + actor->yOffset) >> 2) >> 8;
        WmUpdateModelPacket(model, packet);
        packet[0] = 1;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0;
        packet[4] = 0;
        packet[5] = 0;
        packet[6] = 0;
        packet[7] = 0;
        packet[8] = 0;
        packet[9] = 0;
        WmUpdateModelPacket(model, packet);
    }
    if (actorType == 0x11 || actorType == 0x12 || actorType == 0x1A || actorType == 0x1B || actorType == 0x1C ||
        actorType == 0x1E) {
        brightness = 0xFF - ((m.t[2] - 0xFA0) >> 3);
        if (brightness < 0) {
            brightness = 0;
        } else if (brightness > 0xFF) {
            brightness = 0xFF;
        }
        packet[0] = 0x20;
        packet[1] = 0x20;
        packet[2] = 0x30;
        packet[3] = brightness;
        packet[4] = brightness;
        packet[5] = brightness;
        packet[6] = 0;
        packet[7] = 0;
        packet[8] = 0;
        packet[9] = 0;
        packet[10] = 0;
        packet[11] = 0;
        packet[12] = 0;
        packet[13] = 0;
        packet[14] = 0;
        packet[15] = 0xF0;
        packet[16] = 0;
        packet[17] = 0;
        packet[18] = 0;
        packet[19] = 0;
        packet[20] = 0;
        packet[21] = 0;
        packet[22] = 0;
        packet[23] = 0;
        packet[24] = 0;
        packet[25] = 0;
        packet[26] = 0;
        packet[27] = 0;
        packet[28] = 0;
        packet[29] = 0;
        WmUpdateModelLighting(model, packet);
        WmSetGteColourSettings();
    }
    WmUpdateModelPacket2(model);
}

void WmApplyModelLightingById(s16 modelId, s16 lightId) {
    u8* model;
    s32 i;
    SVECTOR* light;
    u8* packet;
    u8* buffer;

    model = WmGetModelDataByModelId(modelId);
    if (model == NULL) {
        return;
    }
    packet = (u8*)0x1F800000;
    model[1] = 2;
    i = 0;
    light = &D_800C70DC[lightId];
    buffer = &D_800C752C;
    do {
        packet[0] = light->vx;
        packet[1] = (u16)light->vx >> 8;
        packet[2] = light->vy;
        packet[3] = (u16)light->vy >> 8;
        packet[4] = light->vz;
        packet[5] = (u16)light->vz >> 8;
        packet[6] = 1;
        WmApplyModelLightingToPacket(model, packet);
        i++;
        *buffer = *buffer == 0;
    } while (i < 2);
}

void WmInitMusicData(WmDataHeader* file) {
    s32* src;
    s32 i;

    src = (s32*)file + (file->music[0] >> 2);
    for (i = 0; i < 0x2000; i++) {
        D_8010D9C0[i] = src[i];
    }
    for (i = 0; i < 7; i++) {
        D_801159C0[i] = (s32)&D_8010D9C0[(file->music[i] - file->music[0]) >> 2];
    }
    D_801159DC = 0;
    D_801159E0 = 0;
}

static void func_800B63E0(s32 arg0) { D_801159DC = arg0; }

void PlayMusicTrack(s32 arg0) {
    AkaoCmd* cmd;
    s32 prev;

    if (D_801159DC != 0) {
        cmd = &g_AkaoCmd;
        if (arg0 != 1) {
            u16 op = AKAO_PLAY_MUSIC;
            if (D_801159E0 == 1) {
                op = AKAO_PLAY_MUSIC_SAVE_CURR;
            }
            cmd->opcode = op;
        } else {
            cmd->opcode = AKAO_FADE_PLAY_MUSIC;
        }
        g_AkaoCmd.params[0] = D_801159C0[arg0 - 1];
        g_AkaoCmd.params[1] = 4;
        AkaoExec();
    }
    prev = D_801159E0;
    D_801159E0 = arg0;
    D_80116510 = prev;
}

static void WmPlayCurrentMusicTrack(void) { PlayMusicTrack(D_801159E0); }

static s32 WmGetCurrentMusicTrack(void) { return D_801159E0; }

static void func_800B64D8(u32 arg0) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = arg0;
    AkaoExec();
}

void func_800B650C(void) {
    g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_SET_REVERB_MUL;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
}

static void WmSetMusicVolume(u32 arg0) {
    g_AkaoCmd.opcode = AKAO_VOLUME_SET;
    g_AkaoCmd.params[0] = arg0;
    AkaoExec();
}

static void func_800B65A4(u32 arg0, s32 arg1) {
    g_AkaoCmd.opcode = AKAO_SLIDE_ALL_PITCH;
    g_AkaoCmd.params[0] = arg0;
    g_AkaoCmd.params[1] = arg1;
    AkaoExec();
}

void ToggleAmbientSound(s32 arg0) {
    if (D_8010CB20 < arg0) {
        g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
        D_8010CB20 = arg0;
        g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
        g_AkaoCmd.params[1] = arg0;
        AkaoExec();
    } else if (arg0 == -D_8010CB20) {
        D_8010CB20 = 0;
        g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
    }
}

static void WmInitModelVariablesAndArray(void) {
    s32 i;

    for (i = 0; i < 0x2B; i++) {
        D_801159E8[i] = -1;
        D_80115A14[i] = 0;
    }
    D_80115A40 = NULL;
    D_80115A44 = 0;
    D_80115A50 = 0;
    D_80115A4C = 0;
    D_80115A48 = 0;
    D_80115A54 = 0;
    D_80115A64 = 0;
    D_80115A5C = 0;
    D_80115A60 = 0;
    D_80115A58 = 0;
    D_80115A68 = 0;
    D_800C80BC = D_80115A6C;
}

void WmCalculateBonesAndLighting(FieldModelEntry* model) {
    MATRIX m;
    u8* packet;
    u8* buffer;

    packet = (u8*)0x1F800000;
    m.m[0][0] = m.m[1][1] = m.m[2][2] = 0x1000;
    m.t[0] = m.t[1] = m.t[2] = 0;
    m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
    *(s32*)0x1F800000 = 1;
    WmCalculateBoneMatrixes(model, &m, 0, 0);
    packet[0] = 0x40;
    packet[1] = 0x40;
    packet[2] = 0x40;
    packet[3] = 0x6E;
    packet[4] = 0x6E;
    packet[5] = 0x6E;
    packet[6] = 0xAA;
    packet[7] = 0xAA;
    packet[8] = 0xAA;
    packet[9] = 0x3C;
    packet[10] = 0x3C;
    packet[11] = 0x3C;
    packet[12] = 0x6D;
    packet[13] = 0xFD;
    packet[14] = 0x9B;
    packet[15] = 0x01;
    packet[16] = 0xC2;
    packet[17] = 0x0F;
    packet[18] = 0x00;
    packet[19] = 0x06;
    packet[20] = 0xEB;
    packet[21] = 0xF2;
    packet[22] = 0xD1;
    packet[23] = 0xF8;
    packet[24] = 0x98;
    packet[25] = 0xF4;
    packet[26] = 0x3E;
    packet[27] = 0xFA;
    packet[28] = 0x4C;
    packet[29] = 0xF6;
    packet[30] = 0x00;
    WmCalculateModelLighting(model, (u8*)0x1F800000);
    packet[0] = 0;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0;
    packet[4] = 0;
    packet[5] = 0;
    packet[6] = 1;
    WmApplyModelLightingToPacket(model, (u8*)0x1F800000);
    buffer = &D_800C752C;
    packet[0] = 0;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0;
    packet[4] = 0;
    packet[5] = 0;
    packet[6] = 1;
    *buffer ^= 1;
    WmApplyModelLightingToPacket(model, (u8*)0x1F800000);
    *buffer ^= 1;
    WmSetGteColourSettings();
}

void WmLoadPcCharModelFile(s16 modelId) {
    if (D_80115A60 == 0 && WmAddMutexPriority(2) != 0) {
        D_80115A48 = 0;
        SysCdromStartLoadLzs(
            D_800C74C4[modelId * 2], D_800C74C4[modelId * 2 + 1], (u_long*)0x8014A600, WmPcCharModelLoadFileCallback);
        SystemCdromReadChain();
        D_80115A60 = 1;
    }
    D_80115A5C = modelId;
}

void WmLoadPcCharModelIntoMemory(void) {
    FieldModelEntry* model;

    WmLoadTexturesToVram((WorldTextureBlock*)(((D_8014A608 >> 2) << 2) + 0x8014A604));
    model = D_8014A610;
    WmLoadModelPacketAndScale(model, WM_PC_MODEL_PACKETS, 0);
    WmCalculateBonesAndLighting(model);
    D_80115A48 = 1;
    D_801159E8[0] = D_801159E8[1] = D_801159E8[2] = -1;
    D_801159E8[D_80115A5C] = 0;
}

void WmPcCharModelLoadFileCallback(void) {
    if (D_80115A60 != 0) {
        D_80115A60 = 0;
        WmRemoveMutexPriority(2);
        WmLoadPcCharModelIntoMemory();
    }
}

void WmLoadModelPacketsForSet(s16 arg0) {
    s32 dst;
    s32 i;
    s32 j;
    s8 id;
    FieldModelEntry* model;
    FieldModelPart* parts;

    dst = WM_SET_MODEL_PACKETS;
    for (i = 0; i < D_8013A800; i++) {
        dst = WmLoadModelPacketAndScale(&D_8013A804[i], dst, i);
    }
#ifdef PLATFORM_PSYZ
    if (dst > WM_SET_MODEL_PACKETS + sizeof(g_WmSetModelPackets)) {
        WARNF("world: the packets of model set %d end at %08X, past their buffer", arg0, dst);
    }
#endif
    for (i = 3; i < 32; i++) {
        id = D_800C7114[D_80115A58][i];
        D_801159E8[i] = id;
        if (id >= 0 && i == 24) {
            model = &D_8013A804[D_801159E8[24] - 1];
            parts = (FieldModelPart*)(model->partsOffset + model->modelData);
            for (j = 0; j < model->partCount; j++) {
                WmUpdatePartTransparency(&parts[j], 1);
            }
        }
    }
    D_80115A4C = 1;
}

static void StartStreamRead(void) {
    if (D_80115A60 != 0) {
        return;
    }
    WmAbortMapLoading();
    D_80115A40 = (WmPackModels*)WmReserveMapBuffer(2);
    if (WmAddMutexPriority(2) != 0) {
        D_80115A60 = 1;
        D_80115A50 = 0;
        SysCdromStartLoadLzs(D_800C74DC, D_800C74E0, (u_long*)D_80115A40, WmPackModelLoadFileCallback);
        SystemCdromReadChain();
    }
}

void WmLoadPackModelsIntoMemory(void) {
    WmPackModels* pack = D_80115A40;
    s32 i;
    s32 offset;

    D_80115A50 = 1;
    offset = ((pack->packets >> 2) << 2) + 4;
    D_80115A44 = offset + (s32)pack;
#ifdef PLATFORM_PSYZ
    // Native primitives are larger than the PS1 packet area after the pack.
    D_80115A44 = (s32)g_WmPackModelPackets;
#endif
    for (i = 32; i < 43; i++) {
        D_801159E8[i] = i - 19;
        if (D_801159E8[i] >= 0 && i >= 41 && i < 43) {
            WmApplyModelLightingById(i, 0);
        }
    }
}

void WmPackModelLoadFileCallback(void) {
    if (D_80115A60 != 0) {
        D_80115A60 = 0;
        WmRemoveMutexPriority(2);
        WmLoadPackModelsIntoMemory();
    }
}

void func_800B6E08(void) {
    s32 i;

    if (D_80115A50 != 0) {
        D_80115A50 = 0;
        D_80115A64 = 3;

        for (i = 0; i < 0x2B; i++) {
            D_80115A14[i] = 0;
        }

        for (i = 0x20; i < 0x2B; i++) {
            D_801159E8[i] = -1;
        }
    }
}

static void func_800B6E78(void) {
    s32 temp_v0;

    if (D_80115A60 != 0) {
        SystemCdromReadChain();
    }
    if (D_80115A50 != 0 && func_800A8CA4() == 0) {
        func_800B6E08();
    }
    if (D_80115A64 != 0 && --D_80115A64 == 0) {
        func_800A8048();
    }
}

void* WmGetModelDataByModelId(s16 modelId) {
    FieldModelEntry* model;
    s32 index;

    if (modelId < 0 || modelId >= 43) {
        modelId = 0;
    }
    if (D_801159E8[modelId] < 0) {
        if (modelId < 3) {
            WmLoadPcCharModelFile(modelId);
        } else if (modelId < 32) {
            return NULL;
        }
    }
    if (modelId < 3) {
        return D_80115A48 ? D_8014A610 : NULL;
    }
    if (modelId < 32) {
        return D_80115A4C ? &D_8013A804[D_801159E8[modelId] - 1] : NULL;
    }
    if (D_80115A50) {
        index = D_801159E8[modelId] - 13;
        if (!D_80115A14[modelId]) {
            model = &D_80115A40->models[index];
#ifdef PLATFORM_PSYZ
            if ((u32)(D_80115A44 - (s32)g_WmPackModelPackets) + WmGetModelTotalRenderPacketSize(model) >
                sizeof(g_WmPackModelPackets)) {
                WARNF("world: no packet space for pack model %d", modelId);
                return NULL;
            }
#endif
            if ((u32)(WmGetModelTotalRenderPacketSize(model) + D_80115A44) > 0x801BD7FF) {
                func_800A0B40(8);
            }
            D_80115A44 = WmLoadModelPacketAndScale(model, D_80115A44, index);
            if (modelId < 41) {
                WmCalculateBonesAndLighting(model);
            }
            D_80115A14[modelId] = 1;
        }
        return &D_80115A40->models[index];
    }
    return NULL;
}

static void func_800B7104(s16 arg0) {
    D_80115A58 = arg0;
    WmLoadModelPacketsForSet(arg0);
}

static void WmAbortModelLoading(void) {
    SystemCdromAbortLoading();
    D_80115A60 = 0;
}

static void func_800B715C(s32 arg0) { D_80115A68 = arg0; }

static s32 func_800B716C(void) { return D_80115A68; }

static s32 func_800B717C(void) {
    s32 temp_a0;
    s32 temp_v1;
    s32 var_v0;

    var_v0 = 0;
    if (*(u16*)Savemap.memory_bank_1 >= 1000) {
        if (*(u16*)Savemap.memory_bank_1 < 1580) {
            temp_a0 = Savemap.memory_bank_1[0x7A] & 1;
            if (*(u16*)Savemap.memory_bank_1 >= 1620) {
                return (temp_a0 | 2) + 1;
            }
            return temp_a0 + 1;
        }
        temp_v1 = (*(u16*)Savemap.memory_bank_1 < 1620) ^ 1;
        if (Savemap.memory_bank_4[0x86] & 0x10) {
            return (temp_v1 | 2) + 5;
        }
        return temp_v1 + 5;
    }
    return var_v0;
}

s32 func_800B7200(void) {
    u16 progress = *(u16*)Savemap.memory_bank_1;
    return progress >= 1000 && progress < 1200;
}

static s32 func_800B7218(void) { return Savemap.memory_bank_4[0xFE]; }

void WmInitAllEntityStructs(u8* savemap);

void WmReadSavemap(s32* arg0, s32* arg1, s32 arg2) {
    VECTOR pos;
    u16* entityPos;
    s32* slot;
    u32 view;
    s32 i;
    s32 sum;

    sum = 0;
    for (i = 0x380; i < 0x400; i++) {
        sum += Savemap.memory_bank_1[i];
    }
    if (sum & 0xFF) {
        func_800A0B40(2);
    }
    if (arg0 != NULL) {
        D_8011626C = *arg0;
    } else {
        D_8011626C = 0;
    }
    if (arg1 != NULL) {
        D_80116270 = *arg1;
    } else {
        D_80116270 = 0;
    }
    view = (*(u16*)&Savemap.memory_bank_4[0xF8] >> 12) & 3;
    WmSetCamView(view < 3 ? view : 0);
    if ((D_8011626C == 0 && D_80116270 == 0) || (u32)(D_8011626C - 1) < 2) {
        WmSetCamRot(*(u16*)&Savemap.memory_bank_4[0xF8] & 0xFFF);
    }
    WmSetCamMode(*(u16*)&Savemap.memory_bank_4[0xF8] >> 14);
    WmSyncPartyMembers(&Savemap.memory_bank_2[9], Savemap.partyID, 0);
    WmRandomInit(Savemap.time);
    func_800B3300(*(s32*)&Savemap.memory_bank_4[0xF4]);
    func_800A7E8C(*(u16*)&Savemap.memory_bank_4[0xB6]);
    WmInitAllEntityStructs(&Savemap.memory_bank_4[0xB8]);
    if (arg2 != 0) {
        *(u16*)&Savemap.memory_bank_1[0x1E] &= ~0x300;
    } else {
        WmSnowReset(Savemap.memory_bank_4[0xFB]);
        if (D_8011626C == 1) {
            for (i = 0, entityPos = (u16*)&Savemap.memory_bank_4[0xE8]; i < 3; i++) {
                if (*(s32*)entityPos != 0) {
                    WmInsertInEntityStructList();
                    WmInitActiveEntityStruct(i + 21);
                    pos.vx = entityPos[0];
                    pos.vy = 0;
                    pos.vz = entityPos[1];
                    WmSetActiveEntityPos(&pos);
                }
                entityPos += 2;
            }
        } else {
            for (i = 2, slot = (s32*)&Savemap.memory_bank_4[0xF0]; i >= 0; i--) {
                *slot-- = 0;
            }
        }
    }
    func_800B7820();
}

static u8 WmScriptGetTopFromStoreStack(void);

void WmWriteSavemap(void) {
    VECTOR pos;
    s32* entityPos;
    s32 i;
    s32 sum;

    if (func_800A1D04() == 0 && WmGetWmId() != 3) {
        WmSetCamRot(0);
    }
    *(s16*)&Savemap.memory_bank_4[0xF8] =
        (WmGetRealCamRot() & 0xFFF) | ((func_800A1D04() << 12) & 0x3000) | (WmGetCamMode() << 14);
    Savemap.memory_bank_4[0xFD] = WmGetModelIdFromPcEntity();
    if (Savemap.memory_bank_4[0xFD] == 3 && func_800A92F8(WmScriptGetTopFromStoreStack() & 0xFF) != 0) {
        Savemap.memory_bank_4[0xFD] = 43;
    }
    func_800ADA08();
    Savemap.memory_bank_4[0xFE] = WmGetWmId();
    *(s32*)&Savemap.memory_bank_4[0xF4] = func_800B3350();
    *(s16*)&Savemap.memory_bank_4[0xB6] = func_800A7E7C();
    if (Savemap.memory_bank_4[0xFE] == 3) {
        Savemap.memory_bank_4[0xFB] = func_800B32F0();
        for (i = 0, entityPos = (s32*)&Savemap.memory_bank_4[0xE8]; i < 3; i++, entityPos++) {
            if (WmSetActiveEntityWithModelId(i + 21) != 0) {
                WmGetPosFromActiveEntity(&pos);
                *entityPos = (u16)pos.vx | (pos.vz << 16);
            } else {
                *entityPos = 0;
            }
        }
    }
    sum = 0;
    for (i = 0x380; i < 0x3FF; i++) {
        sum += Savemap.memory_bank_1[i];
    }
    Savemap.memory_bank_4[0xFF] = -sum;
}

static void GetSavedParams(s32* arg0, s32* arg1, s32* arg2) {
    s32 flags;

    if (arg0 != NULL) {
        *arg0 = D_8011626C;
    }
    if (arg1 != NULL) {
        *arg1 = D_80116270;
    }
    if (arg2 != NULL) {
        flags = D_80116274;
        if (D_80116278 != 0) {
            flags |= 0x20000000;
        }
        *arg2 = flags;
    }
    *(u16*)&Savemap.memory_bank_1[0x1E] |= 0x300;
    WmWriteSavemap();
}

static void func_800B76A8(void) {
    u32 var_a0;

    var_a0 = Savemap.memory_bank_4[0xFD];
    if (var_a0 >= 3) {
        if (var_a0 >= 0x2B) {
            WmSetActiveEntityWithModelId(0x13);
            func_800BBA5C();
            var_a0 = 3;
        }
        WmSetActiveEntityWithModelId(var_a0);
        func_800BBA5C();
        func_800A31C0(WmGetActiveEntityTotalRot());
    }
}

void WmSetFieldToLoad(s32 arg0) {
    u8* p;
    s32 index;

    index = ((((arg0 >> 8) - 1) << 1) & 0x1FE) | (arg0 & 1);
    p = &D_800BF5F0[index * 12];

    g_FieldState.eventCmdParam = *(u16*)(p + 6);
    g_FieldState.pcPosX = *(u16*)(p + 0);
    g_FieldState.pcPosY = *(u16*)(p + 2);
    g_FieldState.pcPosI = *(u16*)(p + 4);
    D_8011626C = 0;
    D_80116270 = arg0;
    g_FieldState.pcDirection = p[8];
}

void func_800B77A8(s32 arg0) {
    void WmSetFieldToLoad(s32 arg0);

    if (arg0 & 0x40000000) {
        WmSetFieldToLoad(0x2100);
    }
    D_8011626C = 1;
    D_80116274 = arg0;
}

static void func_800B77F4(s32 arg0) {
    *(volatile s32*)&Savemap.countdown_timer_seconds = arg0;
    D_80116278 = 1;
    Savemap.memory_bank_1[0x5F] = 1;
}

static void func_800B7820(void) {
    D_80116278 = 0;
    Savemap.memory_bank_1[0x5F] = 0;
}

void func_800B7838(void) {
    D_8011626C = 2;
    D_80116270 = 0;
    D_80116274 = 0;
}

static s32 func_800B785C(void) { return D_8011626C; }

static s32 func_800B786C(void) { return D_80116270; }

void WmSyncPartyMembers(u8* slots, u8* next, s32 notify) {
    s32 oldMask;
    s32 newMask;
    s32 bits;
    s32 mask;
    u32 i;
    u8 id;

    oldMask = (1 << slots[0]) | (1 << slots[1]) | (1 << slots[2]);
    newMask = (1 << next[0]) | (1 << next[1]) | (1 << next[2]);
    if (notify != 0) {
        WmBuildPartyChangeLists(oldMask, newMask);
    }
    bits = oldMask & ~newMask;
    for (i = 0; i < 3; i++) {
        mask = 1 << slots[i];
        if (bits & mask) {
            slots[i] = 0xFF;
        }
    }
    bits = ~oldMask & newMask;
    i = 0;
    for (id = 0; bits != 0; bits = (u32)bits >> 1, id++) {
        if (bits & 1) {
            for (; i < 3; i++) {
                if (slots[i] == 0xFF) {
                    break;
                }
            }
            if (i >= 3) {
                return;
            }
            slots[i++] = id;
        }
    }
}

// Player party member model ID (0=Cloud, 1=Tifa, 2=Cid)
s32 WmGetPcCharModelIdFromParty(void) {
    if ((Savemap.memory_bank_2[0x9] != 0) && (Savemap.memory_bank_2[0xA] != 0) && (Savemap.memory_bank_2[0xB] != 0)) {
        if ((Savemap.memory_bank_2[0x9] != 2) && (Savemap.memory_bank_2[0xA] != 2) &&
            (Savemap.memory_bank_2[0xB] != 2)) {
            if ((Savemap.memory_bank_2[0x9] == 8) || (Savemap.memory_bank_2[0xA] == 8) ||
                (Savemap.memory_bank_2[0xB] == 8)) {
                return 2;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

static void WmScriptSetFirstToStoreStack(s8 arg0);
static s32 WmScriptIsDataInStoreStack(void);

void WmSyncPartyAndPcModel(void) {
    void (*setModel)();
    s32 modelId;

    WmSyncPartyMembers(&Savemap.memory_bank_2[9], Savemap.partyID, WmGetWmId() != 2);
    if (WmGetWmId() != 2) {
        modelId = WmGetPcCharModelIdFromParty() & 0xFF;
        setModel = WmScriptIsDataInStoreStack() ? WmScriptSetFirstToStoreStack : WmSetPcEntityModelId;
        setModel(modelId);
    }
}

static void CopyAreaName(s16 arg0) {
    u8* src;
    u8* base;
    u8* dst;
    u8* end;
    s32 term;
    u8 c;

    src = (u8*)func_800A40F0(arg0);
    term = 0xFF;
    base = Savemap.memory_bank_1;
    dst = base + 0x368;
    end = base + 0x380;
    do {
        c = *src++;
        *dst++ = c;
    } while (c != term && (s32)dst < (s32)end);
}

static void func_800B7B1C(s32 arg0) { Savemap.memory_bank_4[0xFC] = arg0; }

static s32 func_800B7B2C(void) { return Savemap.memory_bank_4[0xFC]; }

static s32 func_800B7B3C(void) { return (g_BattleMode >> 3) & 1; }

// Enemy Lure/Away Modifier
static s32 func_800B7B54(void) {
    u32 var_v1;

    var_v1 = D_80062F19;
    if (var_v1 > 0x10) {
        var_v1 *= 2;
    }
    return var_v1;
}

static s32 func_800B7B78(void) {
    s32 var_v1;

    var_v1 = D_80062F1B & 0x7F;
    if (var_v1 >= 0x11) {
        var_v1 *= 2;
    }
    return var_v1;
}

static s32 func_800B7BA0(void) { return D_80062F1B >> 7; }

static s32 func_800B7BB0(void) { return D_80062F1A; }

static s32 func_800B7BC0(void) { return Savemap.memory_bank_2[0x85] & 1; }

static s32 func_800B7BD0(void) { return 1; }

static s32 func_800B7BD8(void) {
    s32 var_a0;
    s32 var_v1;

    for (var_a0 = 0, var_v1 = 0; var_v1 < 3; var_v1++) {
        var_a0 += Savemap.partyID[var_v1] != 0xFF;
    }
    return (var_a0 < 2) ^ 1;
}

static s32 func_800B7C14(void) { return 1; }

static void func_800B7C1C(void) {
    D_80116284 = 0;
    func_800B7C44();
}

// Reset World Step Fraction to -140 (spawn reset)
static void func_800B7C44(void) { D_8011627C = -0x8C; }

// Reset World Step Fraction to -30 (vehicle reset)
static void func_800B7C58(void) { D_8011627C = -0x1E; }

static void func_800B7C6C(s32 arg0) { D_80116280 = arg0; }

// World encounter check
// Returns the battle scene in bits 0-9, bit 31 for a preemptive strike and bit 30
// for the Yuffie fight; -1 when no battle starts
s32 func_800B7C7C(void) {
    WmEncounterSet* set;
    s32 terrain;
    s32 region;
    s32 density;
    s32 level;
    s32 roll;
    s32 sum;
    s32 i;
    s32 retry;
    s32 scene;
    s32 preemptive;
    s32 chocobo;
    s32 yuffie;

    preemptive = 0;
    chocobo = 0;
    yuffie = 0;
    scene = -1;
    terrain = WmGetPcEntityTerrainId();
    region = WmGetPcEntityWalkmeshRegion();
    if (func_800B7B54()) {
        if (region < 0) {
            region = 0;
        } else if (region >= 16) {
            region = 15;
        }
        if (terrain == 16) {
            terrain = 0;
        }
        if (terrain == 24) {
            terrain = 8;
        }
        // terrain now becomes the index of the encounter set for this terrain
        if (D_800C72B4[region][0] == terrain) {
            terrain = 0;
        } else if (D_800C72B4[region][1] == terrain) {
            terrain = 1;
        } else if (D_800C72B4[region][2] == terrain) {
            terrain = 2;
        } else if (D_800C72B4[region][3] == terrain) {
            terrain = 3;
        } else {
            terrain = 0;
        }
        set = &D_800BD9E8[region][terrain];
        density = set->info >> 8;
        if (density) {
            D_80116284 += (func_800B7B54() << 10) / density;
        } else {
            D_80116284 += 0x7FFF;
        }
        if (func_800ADFC0() < D_80116284 >> 8 && (set->info & 1)) {
            if (func_800ADFC0() < D_800C72F4[region] &&
                (WmGetPcEntityTerrainId() == 1 || WmGetPcEntityTerrainId() == 25) && func_800B7BC0()) {
                level = func_80025658(0);
                for (i = 0; i < LEN(D_800BD948); i++) {
                    if (level <= D_800BD948[i].level) {
                        break;
                    }
                }
                if (i > 7) {
                    i = 7;
                }
                roll = D_800BD948[i].scene;
                roll &= 0x3FF;
                if (WmGetPcEntityTerrainId() == 25) {
                    scene = roll + 1;
                } else {
                    scene = roll;
                }
                yuffie = 1;
            } else {
                D_80116284 = 0;
                if (WmGetPcEntityWalkmeshFlag() && func_800B7BB0() && WmIsPcEntityModelInMask(7)) {
                    roll = (func_800ADFC0() << 12) / func_800B7BB0();
                    sum = set->chocobo[0];
                    if (roll < sum) {
                        scene = set->chocobo[0] & 0x3FF;
                    } else if (roll < (sum += set->chocobo[1])) {
                        scene = set->chocobo[1] & 0x3FF;
                    } else if (roll < (sum += set->chocobo[2])) {
                        scene = set->chocobo[2] & 0x3FF;
                    } else if (roll < (sum += set->chocobo[3])) {
                        scene = set->chocobo[3] & 0x3FF;
                    }
                    for (i = 0; i < LEN(D_800BD968); i++) {
                        if (D_800BD968[i].scene == scene) {
                            break;
                        }
                    }
                    if (i < 32) {
                        func_800B7B1C(D_800BD968[i].rating);
                    }
                    chocobo = scene != -1;
                }
                preemptive = func_800ADFC0() < func_800B7B78();
                if (!preemptive) {
                    if (func_800B7BD0() && scene < 0) {
                        roll = func_800ADFC0() << (func_800B7BA0() + 8);
                        sum = set->backAttack[0];
                        if (roll < sum) {
                            scene = set->backAttack[0] & 0x3FF;
                        } else if (roll < (sum += set->backAttack[1])) {
                            scene = set->backAttack[1] & 0x3FF;
                        }
                    }
                    if (func_800B7BD8() && scene < 0 && (roll = func_800ADFC0() << 8) < (sum = set->sideAttack)) {
                        scene = set->sideAttack & 0x3FF;
                    }
                    if (func_800B7C14() && scene < 0) {
                        roll = func_800ADFC0() << (func_800B7BA0() + 8);
                        sum = set->pincer;
                        if (roll < sum) {
                            scene = set->pincer & 0x3FF;
                        }
                    }
                }
                if (scene < 0) {
                    retry = 0;
                    do {
                        roll = func_800ADFC0() << 8;
                        sum = set->normal[0];
                        if (roll < sum) {
                            scene = set->normal[0] & 0x3FF;
                        } else if (roll < (sum += set->normal[1])) {
                            scene = set->normal[1] & 0x3FF;
                        } else if (roll < (sum += set->normal[2])) {
                            scene = set->normal[2] & 0x3FF;
                        } else if (roll < (sum += set->normal[3])) {
                            scene = set->normal[3] & 0x3FF;
                        } else if (roll < (sum += set->normal[4])) {
                            scene = set->normal[4] & 0x3FF;
                        } else if (roll < (sum += set->normal[5])) {
                            scene = set->normal[5] & 0x3FF;
                        }
                    } while (retry++ < 1 && scene == *(u16*)&Savemap.memory_bank_4[0xB4]);
                }
            }
        }
    }
    if (scene != -1) {
        *(u16*)&Savemap.memory_bank_4[0xB4] = scene;
        func_800B63E0(1);
        PlayMusicTrack(chocobo ? 5 : 4);
    }
    return scene | (preemptive << 31) | (yuffie << 30);
}

#ifdef PLATFORM_PSYZ
void NativeDriveWorldEncounters(void); // FF7_WORLD_ENCOUNTERS=1 (src/pc/drive.c)
#endif
static void func_800B832C(void) {
    VECTOR sp10;
    VECTOR sp20;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0;
    s32 battleEncounterProps;

#ifdef PLATFORM_PSYZ
    NativeDriveWorldEncounters();
#endif
    temp_a0 = WmGetWmId();
    if (g_FieldState.battlesDisabled == 0 && temp_a0 != 2 && !func_800B2FD0() && func_800A21A4()) {
        temp_s0 = WmGetPcEntityWalkmeshKind();
        WmGetPosFromPcEntity(&sp10);
        WmGetPos2FromPcEntity(&sp20);
        if (WmIsPcEntityModelInMask(0x47) && D_80116280) {
            if ((temp_s0 == 0) && (sp10.vx != sp20.vx || sp10.vz != sp20.vz)) {
                if ((D_8011627C == 8) || (D_8011627C == 0x10)) {
                    func_800262D8();
                }
                temp_v0 = D_8011627C < 0x10;
                D_8011627C += 1;
                if (temp_v0 == 0) {
                    D_8011627C = 0;
                    battleEncounterProps = func_800B7C7C();
                    if (battleEncounterProps != -1) {
                        WmSetPcEntityPos(&sp20);
                        func_800A3F4C(battleEncounterProps);
                    }
                }
            }
        } else {
            D_8011627C = 0;
        }
    }
}

// type?
static void WmDialogsInit(FieldScriptHeader* fieldScripts) {
    g_WindowToEntity[0] = 0xFF;
    g_CurrentEntity = 0xFF;
    g_FieldScripts = fieldScripts;
    fieldScripts->stringOffset = 8;
    WmDialog0ResetAndPointerInit();
    g_pFieldState = &g_FieldState;
}

static void WmDialogSetMessageToShowForId0(u8 arg0) {
    if (g_WindowData[0].state == WSTATE_INIT) {
        D_8011628C = 0;
        D_80116288 = 0;
        WmDialogSetMessageToShow(0, arg0);
    }
}

static void WmDialogSetAskToShowForId0(s32 arg0, s16 arg1, s16 arg2) {
    if (g_WindowData[0].state == WSTATE_INIT) {
        D_80116288 = arg1;
        D_8011628C = arg2;
        WmDialogSetAskToShow(0, arg0, D_80116288, D_8011628C, &D_80116290);
    }
}

static s32 WmDialogIsWindowWithId0Showing(void) { return g_WindowData[0].state != WSTATE_INIT; }

static s32 WmDialogSetWindowWithId0ToClose(void) {
    if ((g_WindowData[0].state != WSTATE_INIT) && (g_WindowData[0].state != WSTATE_CLOSING)) {
        WmDialogSetWindowToCloseIfPossible(0);
    }

    return g_WindowData[0].state != WSTATE_INIT;
}

void SystemMenuDrawDialog(WindowData*, s32, u32*, s32);

void WmDialogUpdate(void) {
    FieldState* fs;
    s32 keys;
    s32 prev;
    s32 prev2;

    if (g_WindowData[0].state == WSTATE_INIT) {
        return;
    }
    keys = InputReadPads();
    fs = g_pFieldState;
    prev = fs->activeKeysRaw;
    fs->activeKeysRaw = keys;
    fs->pressedKeysRaw = keys & ~prev;
    keys = InputReadPads();
    fs = g_pFieldState;
    prev2 = fs->activeKeys;
    fs->activeKeys = keys;
    fs->pressedKeys = keys & ~prev2;
    if (D_80116288 || D_8011628C) {
        WmDialogSetAskToShow(0, 0, D_80116288, D_8011628C, &D_80116290);
    } else {
        WmDialogSetMessageToShow(0, 0);
    }
    SystemMenuDrawDialog(g_WindowData, 1, D_800BD130, WmGetCurrRenderBufferId() == 0);
}

extern s16 D_80116290;

s16 WmDialogGetAskResult(void) { return g_WindowData[0].state == WSTATE_INIT ? D_80116290 : -1; }

static void WmDialogSetPosAndSizeForId0(SVECTOR* arg0) {
    if (arg0 != NULL) {
        WmDialogSetPosAndSize(0, arg0->vx, arg0->vy, arg0->vz, arg0->pad);
    }
}

static void WmDialogSetModeAndPermanencyForId0(s16 arg0, s16 arg1) { WmDialogSetModeAndPermanency(0, arg0, arg1); }

static void WmDialogPrintParam(const char* str, s32 val, s32 kind) {}

static void WmDialogPrintNoParam(const char* errmsg) {}

void WmDialog0ResetAndPointerInit(void) {
    s32 i;

    g_WindowCount = 0;
    for (i = 0; i < 1; i++) {
        WmDialogReset(i);
    }
    if (g_FieldScripts->stringOffset != 0) {
        D_80116298 = (u8*)g_FieldScripts + g_FieldScripts->stringOffset;
    } else {
        D_80116298 = NULL;
    }
}

static void WmDialogReset(s16 window) {
    s32 i;

    if (window == 1) {
        g_WindowData[window].y = 8;
    } else {
        g_WindowData[window].y = 149;
    }

    g_WindowData[window].x = 8;
    g_WindowData[window].width = 304;
    g_WindowData[window].height = 73;
    g_WindowData[window].currentWidth = 1;
    g_WindowData[window].currentHeight = 1;
    g_WindowData[window].state = WSTATE_INIT;
    g_WindowData[window].style = WSTYLE_NORMAL;
    g_WindowData[window].numDisplayType = WNDT_OFF;
    g_WindowData[window].unk1C = 0;
    g_WindowData[window].numDisplayLength = 6;
    g_WindowData[window].numDisplayX = 0;
    g_WindowData[window].numDisplayY = 0;
    g_WindowData[window].preventClose = 0;
    g_WindowToEntity[window] = 0xFF;

    for (i = 0; i < 4; i++) {
        D_801163B4[window][i] = 0;
        D_801163B8[window][i] = 0;
    }

    D_801163D0[window] = 0;
    if (g_DebugLevel & 3) {
        WmDialogPrintParam("mes reset=", window, 1);
    }
}

static s32 WmDialogSetWindowToCloseIfPossible(s16 window) {
    switch (g_WindowData[window].state) {
    case WSTATE_SHOW:
        return 0;
    case WSTATE_TXT:
    case WSTATE_WAIT_ROW:
    case WSTATE_TXT_DONE:
    case WSTATE_SCROLL_ROW:
    case WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK:
    case WSTATE_PAUSE_TXT_UNTIL_OK:
        g_WindowData[window].state = WSTATE_CLOSING;
    }
    return 1;
}

static void WmDialogSetModeAndPermanency(s16 window, s16 style, s16 preventClose) {
    g_WindowData[window].style = style;
    g_WindowData[window].preventClose = preventClose;
}

static void WmDialogsReset(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        g_WindowData[i].state = WSTATE_INIT;
        g_WindowData[i].stringLength = 0;
        g_WindowToEntity[i] = 0xFF;
        D_801163D0[i] = 0;
    }
    g_WindowCount = 0;
}

static void WmDialogSetPosAndSize(s16 window, s16 x, s16 y, s16 width, s16 height) {
    if (x < 8) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("win limit x=", x, 2);
        }
        x = 8;
    }
    if (x + width > 312) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("win limit x=", x + width, 3);
        }
        x = 312 - width;
    }
    if (y < 8) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("win limit y=", y, 2);
        }
        y = 8;
    }
    if (y + height > 224) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("win limit y=", y + height, 3);
        }
        y = 224 - height;
    }

    g_WindowData[window].x = x;
    g_WindowData[window].y = y;
    g_WindowData[window].width = width;
    g_WindowData[window].height = height;
}

static void WmDialogAddPos(s16 window, s16 dx, s16 dy) {
    g_WindowData[window].x += dx;
    g_WindowData[window].y += dy;
}

static void WmDialogSetHeight(s16 window, s16 height) { g_WindowData[window].height = height; }

static s32 WmDialogSetMessageToShow(u8 window, u8 message) {
    switch (g_WindowData[window].state) {
    case WSTATE_INIT:
        if (WmDialogInitWindow(window, message)) {
            return 1;
        }
        break;
    case WSTATE_SHOW:
        WmDialogInscreaseWindow(window);
        break;
    case WSTATE_TXT:
        WmDialogStringOutput(window);
        break;
    case WSTATE_SCROLL_ROW:
        WmDialogTextScrollByRow(window);
        break;
    case WSTATE_SCROLL_TXT_WHILE_OK:
        WmDialogTextScrollDuringOk(window);
        break;
    case WSTATE_PAUSE_TXT_UNTIL_OK:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_TXT;
        }
        break;
    case WSTATE_PAUSE_TXT:
        if (D_801163D0[window] == 0) {
            g_WindowData[window].state = WSTATE_TXT;
        } else {
            D_801163D0[window]--;
        }
        break;
    case WSTATE_WAIT_ROW:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            if (g_WindowData[window].currentRow == (g_WindowData[window].height - 9) / 16 - 1 + D_801162A4[window]) {
                g_WindowData[window].state = WSTATE_SCROLL_ROW;
                g_WindowData[window].textScrolling -= 2;
                D_801162A4[window]++;
            }
        }
        break;
    case WSTATE_TXT_DONE:
        if (!(g_WindowData[window].preventClose & 1) && (g_pFieldState->pressedKeys & PAD_CIRCLE)) {
            g_WindowData[window].state = WSTATE_CLOSING;
            WmDialogDiscreaseWindow(window);
        }
        break;
    case WSTATE_WAIT_NEXT_WINDOW:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            WmDialogStartText(window);
        }
        break;
    case WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_SCROLL_TXT_WHILE_OK;
            D_801162A8[window] = g_WindowData[window].currentRow * 16 + 17;
            g_WindowData[window].textScrolling -= 2;
        }
        break;
    case WSTATE_INIT_NEXT:
        WmDialogStartText(window);
        break;
    case WSTATE_UNK5:
    case WSTATE_CLOSING:
        if (WmDialogDiscreaseWindow(window)) {
            return 1;
        }
        break;
    }

    return 0;
}

s32 WmDialogSetAskToShow(u8 window, u8 message, u8 first, u8 last, s16* selectedLine) {
    switch (g_WindowData[window].state) {
    case WSTATE_INIT:
        if (WmDialogInitWindow(window, message)) {
            return 1;
        }
        break;
    case WSTATE_SHOW:
        WmDialogInscreaseWindow(window);
        break;
    case WSTATE_TXT:
        WmDialogStringOutput(window);
        break;
    case WSTATE_SCROLL_ROW:
        WmDialogTextScrollByRow(window);
        break;
    case WSTATE_SCROLL_TXT_WHILE_OK:
        WmDialogTextScrollDuringOk(window);
        break;
    case WSTATE_PAUSE_TXT_UNTIL_OK:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_TXT;
        }
        break;
    case WSTATE_PAUSE_TXT:
        if (D_801163D0[window] == 0) {
            g_WindowData[window].state = WSTATE_TXT;
        } else {
            D_801163D0[window]--;
        }
        break;
    case WSTATE_WAIT_ROW:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            if (g_WindowData[window].currentRow == (g_WindowData[window].height - 9) / 16 - 1 + D_801162A4[window]) {
                g_WindowData[window].state = WSTATE_SCROLL_ROW;
                g_WindowData[window].textScrolling -= 2;
                D_801162A4[window]++;
            }
        }
        break;
    case WSTATE_TXT_DONE:
        if (!(g_WindowData[window].preventClose & 1)) {
            g_WindowData[window].pointerEnabled = 1;

            if (g_pFieldState->pressedKeysRaw & PAD_UP) {
                if (first < *selectedLine) {
                    WmDialogPlaySound();
                }
                (*selectedLine)--;
            }
            if (g_pFieldState->pressedKeysRaw & PAD_DOWN) {
                if (*selectedLine < last) {
                    WmDialogPlaySound();
                }
                (*selectedLine)++;
            }
            if (*selectedLine < first) {
                *selectedLine = first;
            }
            if (last < *selectedLine) {
                *selectedLine = last;
            }

            g_WindowData[window].pointerX = 5;
            g_WindowData[window].pointerY = *selectedLine * 16 + 6;

            if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
                WmDialogPlaySound();
                g_WindowData[window].state = WSTATE_CLOSING;
                WmDialogDiscreaseWindow(window);
            }
        }
        break;
    case WSTATE_WAIT_NEXT_WINDOW:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            WmDialogStartText(window);
        }
        break;
    case WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK:
        if (g_pFieldState->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_SCROLL_TXT_WHILE_OK;
            D_801162A8[window] = g_WindowData[window].currentRow * 16 + 17;
            g_WindowData[window].textScrolling -= 2;
        }
        break;
    case WSTATE_INIT_NEXT:
        WmDialogStartText(window);
        break;
    case WSTATE_UNK5:
    case WSTATE_CLOSING:
        if (WmDialogDiscreaseWindow(window)) {
            g_WindowData[window].pointerEnabled = 0;
            return 1;
        }
        g_WindowData[window].pointerEnabled ^= 1;
        break;
    }

    return 0;
}

static void WmDialogPlaySound(void) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = SFX_MENU_CURSOR_MOVE;
    g_AkaoCmd.params[1] = AKAO_PAN_CENTER;
    AkaoExec();
}

static s32 WmDialogInitWindow(s16 window, s16 stringId) {
    if (D_80116298 == NULL) {
        WmDialogPrintNoParam("No mes data!");
        return 1;
    }

    if (g_WindowToEntity[window] != 0xFF) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("mes busy=", window, 1);
        }
        return 0;
    }

    g_WindowToEntity[window] = g_CurrentEntity;
    g_WindowData[window].currentWidth = g_WindowData[window].width / 4;
    g_WindowData[window].currentHeight = g_WindowData[window].height / 4;
    if (g_WindowData[window].currentHeight < 8) {
        g_WindowData[window].currentHeight = 8;
    }
    if (g_WindowData[window].currentWidth < 8) {
        g_WindowData[window].currentWidth = 8;
    }

    g_WindowData[window].text = D_801162B4[window];
    g_WindowData[window].textScrolling = 0;
    g_WindowData[window].stringLength = 0;
    g_WindowData[window].stringByteLength = 0;
    g_WindowData[window].currentRow = 0;
    g_WindowData[window].pointerEnabled = 0;
    D_801162B4[window][0] = 0xFF;

    D_801162B0[window] = D_80116298;
    D_801162B0[window] += D_80116298[stringId * 2 + 2];
    D_801162B0[window] += D_80116298[stringId * 2 + 3] << 8;

    g_WindowCount++;
    D_8011629C[window] = 1;
    D_801162A0[window] = 0;
    D_801162A4[window] = 0;
    D_801162AC[window] = 0;
    D_801163C0[window] = 0;
    D_801163C4[window] = -1;
    g_WindowData[window].state = WSTATE_SHOW;
    return 0;
}

static void WmDialogInscreaseWindow(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("mes busy=", window, 1);
        }
        return;
    }

    g_WindowData[window].currentWidth += g_WindowData[window].width / 4;
    if (g_WindowData[window].currentWidth < 8) {
        g_WindowData[window].currentWidth = 8;
    }
    if (g_WindowData[window].width < g_WindowData[window].currentWidth) {
        g_WindowData[window].currentWidth = g_WindowData[window].width;
    }

    g_WindowData[window].currentHeight += g_WindowData[window].height / 4;
    if (g_WindowData[window].currentHeight < 8) {
        g_WindowData[window].currentHeight = 8;
    }
    if (g_WindowData[window].height < g_WindowData[window].currentHeight) {
        g_WindowData[window].currentHeight = g_WindowData[window].height;
    }

    if (g_WindowData[window].currentWidth == g_WindowData[window].width &&
        g_WindowData[window].currentHeight == g_WindowData[window].height) {
        g_WindowData[window].state = WSTATE_TXT;
    }
}

static void WmDialogStringOutput(s16 window) {
    u8 opcode;
    u16 len;
    s16 i;
    s16 baseCredit;
    s16 characterCost;
    u8* name;
    u16 value;

    if (g_WindowToEntity[window] != g_CurrentEntity) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("mes busy=", window, 1);
        }
        return;
    }

    /*
     * To render text gradually, the game implements a text-writing credit
     * system. The > comparison in the while-loop means it can emit one
     * fewer character on the first update.
     * D_8011629C can add 0-8 characters per update and increase scrolling
     * speed. It's ramped up or down based on the state of OK.
     * field_msg_speed  baseCredit  characterCost   chars/update
     * 0                6           1               6
     * 1-32             5           1               5
     * 33-64            4           1               4
     * 65-96            3           1               3
     * 97-159           2           1               2
     * 160-191          2           2               1
     * 192-223          2           3               2/3
     * 224-255          2           4               1/2
     */

    if (g_WindowData[window].preventClose & 2) {
        baseCredit = 256;
        characterCost = 1;
    } else {
        SaveWork* save;

        if (g_pFieldState->activeKeys & PAD_CIRCLE) {
            D_8011629C[window]++;
            if (D_8011629C[window] > 128) {
                D_8011629C[window] = 128;
            }
        } else {
            D_8011629C[window]--;
            if (D_8011629C[window] < 2) {
                D_8011629C[window] = 1;
            }
        }

        save = &Savemap;
        if (save->field_msg_speed < 128) {
            baseCredit = ((128 - save->field_msg_speed) >> 5) + 2;
            characterCost = 1;
        } else {
            baseCredit = 2;
            characterCost = ((save->field_msg_speed - 128) >> 5) + 1;
        }
    }

    D_801162A0[window] += characterCost * (D_8011629C[window] >> 4) + baseCredit;

    while (D_801162A0[window] > characterCost) {
        switch (*D_801162B0[window]) {
        // End of string.
        case 0xFF:
            g_WindowData[window].state = WSTATE_TXT_DONE;
            D_801162A0[window] = 0;
            goto end;

        // Next row.
        case 0xE7:
            if (g_WindowData[window].currentRow == (g_WindowData[window].height - 9) / 16 - 1 + D_801162A4[window]) {
                g_WindowData[window].state = WSTATE_WAIT_ROW;
                D_8011629C[window] = 1;
                D_801162A0[window] = 0;
                goto end;
            }
            D_801162B4[window][g_WindowData[window].stringByteLength] = *D_801162B0[window];
            D_801162B0[window]++;
            g_WindowData[window].stringByteLength++;
            g_WindowData[window].currentRow++;
            continue;

        // Wait for next window.
        case 0xE8:
        case 0xE9:
            D_801162B0[window]++;
            g_WindowData[window].state = WSTATE_WAIT_NEXT_WINDOW;
            D_8011629C[window] = 1;
            D_801162A0[window] = 0;
            goto end;

        // Write player-chosen character name from savemap.
        case 0xEA: // Cloud
        case 0xEB: // Barret
        case 0xEC: // Tifa
        case 0xED: // Aerith
        case 0xEE: // Red XIII
        case 0xEF: // Yuffie
        case 0xF0: // Cait Sith
        case 0xF1: // Vincent
        case 0xF2: // Cid
            value = *D_801162B0[window] - 0xEA;
            name = GetCharacterName(value);
            if (name[D_801162AC[window]] == 0xFF || D_801162AC[window] >= 9) {
                D_801162B0[window]++;
                D_801162AC[window] = 0;
            } else {
                D_801162B4[window][g_WindowData[window].stringByteLength] = name[D_801162AC[window]];
                g_WindowData[window].stringByteLength++;
                D_801162AC[window]++;
                g_WindowData[window].stringLength++;
                D_801162A0[window] -= characterCost;
            }
            continue;

        // Write name of party member.
        case 0xF3:
        case 0xF4:
        case 0xF5:
            value = Savemap.memory_bank_1[22 + *D_801162B0[window]];
            if (value == 0xFF) {
                if (D_801162AC[window] >= 9) {
                    D_801162B0[window]++;
                    D_801162AC[window] = 0;
                } else {
                    D_801162B4[window][g_WindowData[window].stringByteLength] = 0xD2;
                    g_WindowData[window].stringByteLength++;
                    D_801162AC[window]++;
                    g_WindowData[window].stringLength++;
                    D_801162A0[window] -= characterCost;
                }
            } else {
                name = GetCharacterName(value);
                if (name[D_801162AC[window]] == 0xFF || D_801162AC[window] >= 9) {
                    D_801162B0[window]++;
                    D_801162AC[window] = 0;
                } else {
                    D_801162B4[window][g_WindowData[window].stringByteLength] = name[D_801162AC[window]];
                    g_WindowData[window].stringByteLength++;
                    D_801162AC[window]++;
                    g_WindowData[window].stringLength++;
                    D_801162A0[window] -= characterCost;
                }
            }
            continue;

        // Opcode prefix.
        case 0xFE:
            D_801162B4[window][g_WindowData[window].stringByteLength] = *D_801162B0[window];
            D_801162B0[window]++;
            g_WindowData[window].stringByteLength++;
            switch (*D_801162B0[window]) {
            // Pause writing text until the player presses OK.
            case 0xDC:
                g_WindowData[window].stringByteLength--;
                D_801162B0[window]++;
                g_WindowData[window].state = WSTATE_PAUSE_TXT_UNTIL_OK;
                D_8011629C[window] = 1;
                D_801162A0[window] = 0;
                goto end;

            // Pause writing and wait for OK before scrolling the text.
            case 0xE0:
                g_WindowData[window].stringByteLength--;
                D_801162B0[window]++;
                g_WindowData[window].state = WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK;
                D_8011629C[window] = 1;
                D_801162A0[window] = 0;
                goto end;

            // Copy an integer from a memory bank.
            case 0xDE:
            case 0xDF:
            case 0xE1:
                g_WindowData[window].stringByteLength--;
                D_801162B0[window]--;
                if (D_801163C4[window] == -1) {
                    // First iteration. Fetch and convert the value.
                    value = func_800BAE60(window);
                    if (g_DebugLevel & 3) {
                        WmDialogPrintParam("mpara=", value, 4);
                    }
                    opcode = D_801162B0[window][1];
                    switch (opcode) {
                    // Integer to decimal string.
                    case 0xDE:
                        WmDialogAddDigitWithoutLeadingSpace(value, D_801163C8[window]);
                        break;
                    // Integer to decimal string with space fill.
                    case 0xE1:
                        WmDialogAddDigitWithLeadingSpace(value, D_801163C8[window]);
                        break;
                        // Integer to hexadecimal string.
                    case 0xDF:
                        WmDialogAddHexDigitWithoutLeadingSpace(value, D_801163C8[window]);
                        break;
                    }
                    D_801163C4[window]++;
                } else if (D_801163C8[window][D_801163C4[window]] == 0xFF || D_801163C4[window] >= 8) {
                    // Last converted character has been copied.
                    D_801162B0[window] += 2;
                    D_801163C4[window] = -1;
                    D_801163C0[window]++;
                } else {
                    // Copy the next character of the converted integer.
                    D_801162B4[window][g_WindowData[window].stringByteLength] = D_801163C8[window][D_801163C4[window]];
                    g_WindowData[window].stringByteLength++;
                    D_801163C4[window]++;
                    g_WindowData[window].stringLength++;
                    D_801162A0[window] -= characterCost;
                }
                continue;

            // Copy a string from a memory bank.
            case 0xE2:
                g_WindowData[window].stringByteLength--;
                D_801162B0[window]--;
                if (D_801163C4[window] == -1) {
                    value = D_801162B0[window][2];
                    value |= D_801162B0[window][3] << 8;
                    len = D_801162B0[window][4];
                    len |= D_801162B0[window][5] << 8;
                    if (g_DebugLevel & 3) {
                        WmDialogPrintParam("gstr=", value, 4);
                        if (g_DebugLevel & 3) {
                            WmDialogPrintParam("glen=", len, 4);
                        }
                    }
                    for (i = 0; i < len; i++) {
                        D_801163C8[window][i] = Savemap.memory_bank_1[value + i];
                    }
                    D_801163C8[window][i] = 0xFF;
                    D_801163C4[window]++;
                } else if (D_801163C8[window][D_801163C4[window]] == 0xFF) {
                    D_801162B0[window] += 6;
                    D_801163C4[window] = -1;
                } else {
                    D_801162B4[window][g_WindowData[window].stringByteLength] = D_801163C8[window][D_801163C4[window]];
                    g_WindowData[window].stringByteLength++;
                    D_801163C4[window]++;
                    g_WindowData[window].stringLength++;
                    D_801162A0[window] -= characterCost;
                }
                continue;

            // Font colors.
            case 0xD2: // Gray
            case 0xD3: // Blue
            case 0xD4: // Red
            case 0xD5: // Purple
            case 0xD6: // Green
            case 0xD7: // Cyan
            case 0xD8: // Yellow
            case 0xD9: // White
            // Special global colors.
            case 0xDA: // Flash colors
            case 0xDB: // Rainbow colors, changes color for each character
            // Toggle left padding of characters.
            case 0xE9:
                D_801162B4[window][g_WindowData[window].stringByteLength] = *D_801162B0[window];
                D_801162B0[window]++;
                g_WindowData[window].stringByteLength++;
                continue;

            // Wait until the window wait time reaches 0 before resuming.
            case 0xDD:
                g_WindowData[window].state = WSTATE_PAUSE_TXT;
                D_801162B0[window]++;
                g_WindowData[window].stringByteLength++;
                D_801163D0[window] = *D_801162B0[window];
                D_801162B0[window]++;
                g_WindowData[window].stringByteLength++;
                D_801163D0[window] |= *D_801162B0[window] << 8;
                D_801162B0[window]++;
                g_WindowData[window].stringByteLength++;
                goto end;

            default:
                D_801162B4[window][g_WindowData[window].stringByteLength] = *D_801162B0[window];
                D_801162B0[window]++;
                g_WindowData[window].stringByteLength++;
                g_WindowData[window].stringLength++;
                D_801162A0[window] -= characterCost;
                continue;
            }

        // Two-byte characters used in the Japanese extended font(?)
        case 0xFA:
        case 0xFB:
        case 0xFC:
        case 0xFD:
            D_801162B4[window][g_WindowData[window].stringByteLength] = *D_801162B0[window];
            D_801162B0[window]++;
            g_WindowData[window].stringByteLength++;

        // Fall through to copy the second byte of the character.
        // Also used to copy all other characters directly.
        default:
            D_801162B4[window][g_WindowData[window].stringByteLength] = *D_801162B0[window];
            D_801162B0[window]++;
            g_WindowData[window].stringByteLength++;
            g_WindowData[window].stringLength++;
            D_801162A0[window] -= characterCost;
            continue;
        }
    }

end:
    D_801162B4[window][g_WindowData[window].stringByteLength] = 0xFF;
}

static void WmDialogTextScrollByRow(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("mes busy=", window, 1);
        }
        return;
    }

    if (g_WindowData[window].textScrolling & 0xF) {
        g_WindowData[window].textScrolling -= 2;
    } else {
        g_WindowData[window].state = WSTATE_TXT;
    }
}

static void WmDialogTextScrollDuringOk(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("mes busy=", window, 1);
        }
        return;
    }

    if (g_WindowData[window].textScrolling + D_801162A8[window] > 0) {
        g_WindowData[window].textScrolling -= D_8011629C[window] >> 2;
        if (g_pFieldState->activeKeys & PAD_CIRCLE) {
            D_8011629C[window]++;
            if (D_8011629C[window] > 128) {
                D_8011629C[window] = 128;
            }
        } else {
            D_8011629C[window]--;
            if (D_8011629C[window] < 2) {
                D_8011629C[window] = 1;
            }
        }
    } else {
        g_WindowData[window].state = WSTATE_INIT_NEXT;
    }
}

static void WmDialogStartText(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("mes busy=", window, 1);
        }
        return;
    }

    g_WindowData[window].state = WSTATE_TXT;
    g_WindowData[window].stringByteLength = 0;
    g_WindowData[window].stringLength = 0;
    g_WindowData[window].textScrolling = 0;
    g_WindowData[window].currentRow = 0;
    D_801162B4[window][0] = 0xFF;
    D_801162A4[window] = 0;
    D_8011629C[window] = 1;
}

static s32 WmDialogDiscreaseWindow(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        if (g_DebugLevel & 3) {
            WmDialogPrintParam("mes busy=", window, 1);
        }
        return 1;
    }

    if (g_WindowData[window].currentWidth >= 8) {
        g_WindowData[window].currentWidth -= g_WindowData[window].width / 4;
    } else {
        g_WindowData[window].currentWidth = 8;
    }

    if (g_WindowData[window].currentHeight >= 8) {
        g_WindowData[window].currentHeight -= g_WindowData[window].height / 4;
    } else {
        g_WindowData[window].currentHeight = 8;
    }

    if (g_WindowData[window].currentWidth < 9 && g_WindowData[window].currentHeight < 9) {
        g_WindowData[window].stringLength = 0;
        g_WindowData[window].state = WSTATE_INIT;
        g_WindowToEntity[window] = 0xFF;
        g_WindowCount--;
        return 1;
    }
    return 0;
}

static u16 func_800BAE60(s16 window) {
    u16 value;
    u16 offset;

    switch (D_801163B4[window][D_801163C0[window]]) {
    case 0:
        value = D_801163B8[window][D_801163C0[window]];
        break;
    case 1:
        offset = D_801163B8[window][D_801163C0[window]];
        value = Savemap.memory_bank_1[offset];
        break;
    case 2:
        offset = D_801163B8[window][D_801163C0[window]];
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case 3:
        offset = D_801163B8[window][D_801163C0[window]] + 0x100;
        value = Savemap.memory_bank_1[offset];
        break;
    case 4:
        offset = D_801163B8[window][D_801163C0[window]] + 0x100;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case 11:
        offset = D_801163B8[window][D_801163C0[window]] + 0x200;
        value = Savemap.memory_bank_1[offset];
        break;
    case 12:
        offset = D_801163B8[window][D_801163C0[window]] + 0x200;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case 13:
        offset = D_801163B8[window][D_801163C0[window]] + 0x300;
        value = Savemap.memory_bank_1[offset];
        break;
    case 15:
        offset = D_801163B8[window][D_801163C0[window]] + 0x400;
        value = Savemap.memory_bank_1[offset];
        break;
    case 14:
        offset = D_801163B8[window][D_801163C0[window]] + 0x300;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case 7:
        offset = D_801163B8[window][D_801163C0[window]] + 0x400;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case 5:
        offset = D_801163B8[window][D_801163C0[window]];
        value = g_FieldMapVars[offset];
        break;
    case 6:
        offset = D_801163B8[window][D_801163C0[window]];
        value = g_FieldMapVars[offset];
        value |= g_FieldMapVars[offset + 1] << 8;
        break;
    default:
        value = 0;
        break;
    }

    return value;
}

static void WmDialogAddDigitWithoutLeadingSpace(u16 value, u8* dst) {
    u32 foundDigit;
    s16 i;
    s16 divisor;
    s16 digit;

    foundDigit = 0;
    divisor = 10000;
    i = 0;
    while (divisor > 1) {
        digit = value / divisor;
        if (foundDigit || digit) {
            foundDigit = 1;
            dst[i] = D_800C7304[digit];
            i++;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    dst[i] = D_800C7304[value];
    dst[i + 1] = 0xFF;
}

static void WmDialogAddDigitWithLeadingSpace(u16 value, u8* dst) {
    s32 foundDigit;
    s16 i;
    s16 divisor;
    s16 digit;

    foundDigit = 0;
    divisor = 10000;
    i = 0;
    while (divisor > 1) {
        digit = value / divisor;
        if (foundDigit || digit) {
            foundDigit = 1;
            dst[i] = D_800C7304[digit];
            i++;
        } else {
            dst[i] = 0x3F;
            i++;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    dst[i] = D_800C7304[value];
    dst[i + 1] = 0xFF;
}

static void WmDialogAddHexDigitWithoutLeadingSpace(u16 value, u8* dst) {
    u32 foundDigit;
    s16 i;
    s16 divisor;
    s16 digit;

    foundDigit = 0;
    divisor = 0x1000;
    i = 0;
    while (divisor > 1) {
        digit = value / divisor;
        if (foundDigit || digit) {
            foundDigit = 1;
            dst[i] = D_800C7304[digit];
            i++;
        }
        value -= digit * divisor;
        divisor /= 16;
    }
    dst[i] = D_800C7304[value];
    dst[i + 1] = 0xFF;
}

static s32 func_800BB650(s16 stringId) {
    s16 i;
    s16 j;
    u8* str;
    u8* charName;
    u8 value;

    if (D_80116298 == NULL) {
        WmDialogPrintNoParam("No mes data!");
        return 0;
    }

    str = D_80116298;
    j = 0;
    i = 0;
    str += D_80116298[stringId * 2 + 2];
    str += D_80116298[stringId * 2 + 3] << 8;

    do {
        switch (*str) {
        case 0xFF:
            goto end;

        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xF1:
        case 0xF2:
            charName = GetCharacterName((s16)(*str - 0xEA)) + j;
            if (*charName == 0xFF || j >= 9) {
                str++;
                j = 0;
            } else {
                j++;
                Savemap.memory_bank_4[104 + i] = *charName;
                i++;
            }
            break;

        case 0xFA:
        case 0xFB:
        case 0xFC:
        case 0xFD:
        case 0xFE:
            value = *str;
            str++;
            Savemap.memory_bank_4[104 + i] = value;
            i++;

        default:
            value = *str;
            str++;
            Savemap.memory_bank_4[104 + i] = value;
            i++;
            break;
        }
    } while (i < 23);

end:
    Savemap.memory_bank_4[104 + i] = 0xFF;
    return 1;
}

static void WmDialogCopyStringIntoCharName(s16 battleCharId, s16 stringId) {
    u8* newName;
    s16 len;
    u8* charName;

    if (D_80116298 == NULL) {
        WmDialogPrintNoParam("No mes data!");
        return;
    }

    newName = D_80116298;
    newName += D_80116298[stringId * 2 + 2];
    newName += D_80116298[stringId * 2 + 3] << 8;
    len = 0;
    charName = GetCharacterName(battleCharId);

    while (*newName != 0xFF) {
        *charName++ = *newName++;
        len++;
    }

    if (len < 9) {
        *charName = 0xFF;
    }
}

static void func_800BB8B0(void) {
    D_801163D4 = 0;
    D_801163D8 = 0;
    D_801163E8 = &D_801163E0;
    D_801163EC = 0;
    D_801163DC = 0;
}

void WmMovePcEntityByDistance(s32 distance) {
    SVECTOR movement;
    s32 modelId;

    func_800AA238();
    WmSetPcEntityAsActiveEntity();
    movement.vx = movement.vy = 0;
    modelId = WmGetModelIdFromPcEntity();
    if (modelId == 5 || modelId == 13) {
        if (distance != 0) {
            movement.vz = distance;
        } else {
            movement.vz = WmIsPcEntityPosNeedRecalculation() ? 100 : 800;
        }
        WmRotateVectorByYAngle(&movement, WmGetPcEntityTotalRot());
    } else {
        movement.vz = 300;
        WmRotateVectorByYAngle(&movement, WmGetPcEntityTotalRot() + 0x400);
    }
    WmMoveActiveEntity(movement.vx, movement.vz);
}

void WmScriptPushToStoreStack(u8 arg0) {
    s8* temp_v1;

    temp_v1 = D_801163E8;
    if (temp_v1 < (s8*)&D_801163E8) {
        D_801163E8 = temp_v1 + 1;
        *temp_v1 = arg0;
    }
}

static u8 WmScriptPopFromStoreStack(void) {
    if (&D_801163E0 >= D_801163E8) {
        return 0;
    }

    D_801163E8 = D_801163E8 - 1;
    return D_801163E8[0];
}

static u8 WmScriptGetTopFromStoreStack(void) {
    u8 var_a0;

    var_a0 = 0;
    if (&D_801163E0 < D_801163E8) {
        var_a0 = D_801163E8[-1];
    }

    return var_a0;
}

static void WmScriptSetFirstToStoreStack(s8 arg0) { D_801163E0 = arg0; }

static s32 WmScriptIsDataInStoreStack(void) { return &D_801163E0 < D_801163E8; }

static void func_800BBA5C(void) {
    VECTOR sp10;
    s32 var_a1;
    s32 var_s0;

    if (WmGetModelIdFromPcEntity() == 5 && D_801163EC) {
        func_800A98A4(1);
        func_800A368C(1);
        return;
    }
    if (WmIsActiveEntitySeparateFromPcEntity()) {
        WmGetPosFromActiveEntity(&sp10);
        func_800A6994(&sp10, WmGetModelIdFromActiveEntity() == 3 ? -1 : 1);
        WmScriptPushToStoreStack(WmGetModelIdFromPcEntity());
        if (func_800A929C()) {
            WmLinkPcToActiveEntity();
            PlayMusicTrack(2);
            return;
        }
        WmUnlinkPcLinkedEntityFromAll();
        WmUnlinkPcEntityFromAll();
        WmSetActiveEntityAsPcEntity();
        switch (WmGetModelIdFromPcEntity()) {
        case 3:
            func_800A98A4(1);
            func_800A368C(1);
            ResetEffectState();
            if (WmGetCurrentMusicTrack() < 6) {
                PlayMusicTrack(func_800B7200() ? 1 : 3);
            }
            break;
        case 6:
            ToggleAmbientSound(0x1EC);
            break;
        }
    }
}

// credit to Ethanol for this match
s32 func_800BBBB0(void) {
    s32 temp_s0;

    temp_s0 = WmGetPcEntityTerrainId();
    if (func_800A9240()) {
        return (0x221B0F03 >> temp_s0) & 1;
    }

    switch (WmGetModelIdFromPcEntity()) {
    case 3:
        return temp_s0 == 0;
    case 5:
        return (0x70 >> temp_s0) & 1;
    case 6:
        return (0x221B0F83 >> temp_s0) & 1;
    case 0xD:
        return 1;
    }
    return 0;
}

static void func_800BBC4C(void) {
    s32 temp_s0;

    temp_s0 = WmGetModelIdFromPcEntity();
    if (D_801163D4 == 0) {
        if (func_800BBBB0() != 0) {
            if ((temp_s0 == 3) || ((temp_s0 == 5) && (WmIsPcEntityPosNeedRecalculation() != 0))) {
                func_800A368C(-1);
            } else {
                func_800A2108(0, 2);
            }
            D_801163D4 = 1;
            if (temp_s0 == 3 || temp_s0 == 4) {
                WmScriptDisableForPcEntity(1);
            }
        }
        if (WmGetPcEntityTerrainId() == 0x1B) {
            func_800ABA18(9);
        }
    }
}

static void func_800BBD0C(void) { D_801163D4 = 1; }

static void func_800BBD20(s32 arg0) {
    VECTOR sp10;
    VECTOR sp20;
    s16 temp_v0;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s4;
    s32 var_v0;

    temp_s2 = WmGetModelIdFromPcEntity() == 3;
    if (D_801163D8 != 0) {
        D_801163D8 -= 1;
        return;
    }

    if ((func_800A369C() == 0) && (WmGetWmId() != 3)) {
        temp_s4 = InputReadPads();
        if ((D_801163D4 == 0) && (arg0 == 1)) {
            func_800BBA5C();
        } else if (func_800A21A4() != 0) {
            var_v0 = func_800A9240() == 0 ? temp_s4 & PAD_CROSS
                                          : temp_s4 & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT | PAD_CROSS);
            if ((var_v0 == 0) && D_801163DC > 0 && D_801163DC < 15 &&
                ((WmIsPcEntityModelInMask(0x2000) == 0) || (WmGetPcEntityTerrainId() == 0x12))) {
                func_800BBC4C();
            } else {
                goto block_15;
            }
        } else {
        block_15:
            if (D_801163D4 == 1) {
                D_801163D4 = 2;
            } else if (D_801163D4 == 2) {
                D_801163D4 = 0;
                WmSetPcEntityAsActiveEntity();
                temp_s1 = WmGetModelIdFromActiveEntity();
                WmGetPosFromActiveEntity(&sp10);
                WmGetPos2FromActiveEntity(&sp20);
                func_800A2108(1, 2);
                if ((sp10.vx != sp20.vx) || (sp10.vz != sp20.vz)) {
                    func_800B7C58();
                    if (temp_s2 != 0) {
                        func_800A98A4(0);
                        WmScriptDisableForPcEntity(0);
                    }
                    func_800AA1B8();
                    func_800A1DD0(0);
                    if ((temp_s1 == 5) && (WmIsPcEntityPosNeedRecalculation() != 0)) {
                        func_800A98A4(0);
                    } else {
                        if (temp_s1 == 4) {
                            WmScriptDisableForPcEntity(0);
                        }

                        func_800AB988(temp_s1, 5);
                        if (temp_s1 == 4) {
                            WmScriptDisableForPcEntity(1);
                        }

                        if (func_800A929C() != 0) {
                            temp_v0 = WmGetRotFromEntityToEntity(&sp20, &sp10) - 0x400;
                            WmSetActiveEntityDirectionAndRot(temp_v0);
                            WmScriptPopFromStoreStack();
                            func_800A8E50();
                            if (temp_s1 < 0x29) {
                                WmSetActiveEntityAsPcEntity();
                            }

                            WmSetActiveEntityAnimId(2);
                            WmSetActiveEntityDirectionAndRot(temp_v0);
                            PlayMusicTrack(1);
                            func_800A2108(0, 6);
                            if (temp_s1 == 4) {
                                func_800A82DC();
                            } else if (temp_s1 >= 0x29) {
                                WmSetActiveEntityWithModelId(WmGetPcCharModelIdFromParty());
                                WmSetActiveEntityAsPcEntity();
                            }
                            func_800ADC3C(&sp10);
                        } else {
                            WmInsertInEntityStructList();
                            temp_s0 = WmScriptPopFromStoreStack() & 0xFF;
                            if (func_800A92F8(temp_s0) != 0) {
                                WmInitActiveEntityStruct(WmScriptGetTopFromStoreStack() & 0xFF);
                                WmSetActiveEntityAsPcEntity();
                                WmInsertInEntityStructList();
                                WmInitActiveEntityStruct(temp_s0);
                                WmLinkPcToActiveEntity();
                            } else {
                                WmInitActiveEntityStruct(temp_s0);
                                WmSetActiveEntityAsPcEntity();
                                if (temp_s2 != 0) {
                                    func_800BCA48();
                                }
                            }
                            WmSetPcEntityPosAndAltPos(&sp10);
                            if (func_800A9240() != 0) {
                                PlayMusicTrack(2);
                            } else {
                                PlayMusicTrack(1);
                            }

                            if (temp_s1 == 6) {
                                ToggleAmbientSound(-0x1EC);
                            } else if (temp_s1 == 5) {
                                ToggleAmbientSound(-0x1ED);
                            }

                            func_800A6994(&sp10, 1);
                        }
                    }
                } else {
                    if ((WmGetModelIdFromPcEntity() == 3) || (WmGetModelIdFromPcEntity() == 4)) {
                        WmScriptDisableForPcEntity(0);
                    }

                    if ((temp_s2 != 0) ||
                        ((WmGetModelIdFromPcEntity() == 5) && (WmIsPcEntityPosNeedRecalculation() != 0))) {
                        func_800A368C(1);
                    }
                }
            }
        }
        if ((temp_s4 & PAD_CROSS) != 0) {
            D_801163DC += 1;
            return;
        }
        D_801163DC = 0;
    }
}

static s32 func_800BC1AC(void) { return D_801163D4; }

static void func_800BC1BC(s32 arg0) { D_801163EC = arg0; }

void WmUiMapCreate(void) {
    s32 buffer;
    s32 i;
    s32 tpage;
    s32 color;
    u8 spriteCode;
    SPRT_8* sprite;

    for (buffer = 0; buffer < 2; buffer++) {
        setPolyFT4(&D_800C7314[buffer]);
        setcode(&D_800C7314[buffer], 0x2E);
        D_800C7314[buffer].tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 0x2B : 0x1B;
        setSprt(&D_800C7364[buffer]);
        setcode(&D_800C7364[buffer], 0x66);
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            tpage = 0x29;
        } else {
            tpage = 0x19;
        }
        SetDrawMode(&D_801164B0[buffer], 0, 1, tpage, NULL);
        for (i = 0; i < 6; i++) {
            sprite = &D_801163F0[buffer][i];
            color = D_800C73C4[i];
            setlen(sprite, 3);
            spriteCode = 0x76;
            sprite->u0 = 0x84;
            sprite->clut = 0x7CC8;
            *(s32*)&sprite->r0 = color;
            setcode(sprite, spriteCode);
        }
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            tpage = 0x29;
        } else {
            tpage = 0x19;
        }
        SetDrawMode(&D_801164C8[buffer], 0, 1, tpage, NULL);
        setPolyG3(&D_800C738C[buffer]);
        setcode(&D_800C738C[buffer], 0x32);
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            tpage = 0xA9;
        } else {
            tpage = 0x39;
        }
        SetDrawMode(&D_801164E0[buffer], 0, 1, tpage, NULL);
    }
    D_801164F8 = D_801164FC = 0;
    D_80116500 = 8;
}

extern u8 D_800C73DC[6]; // model id of each map marker; slot 0 is the player

// Places the map markers, the player arrow and the map frame on the mini map.
void WmUiMapUpdate(s16 angle) {
    SVECTOR rot;
    VECTOR trans;
    VECTOR pos;
    MATRIX m;
    SPRT_8* sprite;
    POLY_G3* arrow;
    POLY_FT4* frame;
    SPRT* map;
    s32 scale;
    s32 buffer;
    s32 pcModel;
    s32 x;
    s32 y;
    s32 i;
    s32 blink;

    if (D_801164F8 >= 2) {
        return;
    }
    scale = D_801164F8 == 1 && WmGetWmId() == 0 ? 24 : 8;
    D_80116500 = scale;
    x = 316 - scale * 11;
    y = 220 - scale * 8;
    buffer = WmGetCurrRenderBufferId();
    pcModel = WmGetModelIdFromPcEntity();
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            WmSetPcEntityAsActiveEntity();
        } else if (D_800C73DC[i] == pcModel || !WmSetActiveEntityWithModelId(D_800C73DC[i])) {
            continue;
        }
        WmGetPosFromActiveEntity(&pos);
        sprite = &D_801163F0[buffer][i];
        sprite->x0 = x + ((D_80116500 * pos.vx) >> 15) - 4;
        sprite->y0 = y + ((D_80116500 * pos.vz) >> 15) - 4;
        blink = VSync(-1) + i * 4;
        sprite->v0 = ((blink >> (i != 0)) & 0x10) * (D_80116500 >= 9 ? 2 : 1) + 4;
        addPrim(D_800BD130, sprite);
    }
    addPrim(D_800BD130, &D_801164C8[buffer]);
    if (func_800A1D04() == 2 || func_800A1D04() == 3) {
        arrow = &D_800C738C[buffer];
        WmGetPosFromPcEntity(&pos);
        arrow->x0 = x + ((D_80116500 * pos.vx) >> 15);
        arrow->y0 = y + ((D_80116500 * pos.vz) >> 15);
        rot.vx = rot.vy = 0;
        rot.vz = angle;
        RotMatrix(&rot, &m);
        trans.vx = trans.vy = trans.vz = 0;
        TransMatrix(&m, &trans);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        if (D_80116500 == 8) {
            i = -8;
        } else {
            i = -16;
        }
        rot.vx = i >> 1;
        rot.vy = i;
        gte_ldv0(&rot);
        gte_rt();
        gte_stlvnl(&trans);
        arrow->x1 = arrow->x0 + trans.vx;
        arrow->y1 = arrow->y0 + trans.vy;
        rot.vx = -rot.vx;
        gte_ldv0(&rot);
        gte_rt();
        gte_stlvnl(&trans);
        arrow->x2 = arrow->x0 + trans.vx;
        arrow->y2 = arrow->y0 + trans.vy;
        addPrim(D_800BD130, arrow);
        addPrim(D_800BD130, &D_801164E0[buffer]);
    }
    if (D_80116500 == 8) {
        map = &D_800C7364[buffer];
        map->x0 = x;
        map->y0 = y;
        addPrim(D_800BD130, map);
        addPrim(D_800BD130, &D_801164B0[buffer]);
    } else {
        frame = &D_800C7314[buffer];
        frame->x3 = frame->x1 = x + D_80116500 * 9;
        frame->x2 = frame->x0 = x;
        frame->y3 = frame->y2 = y + D_80116500 * 7;
        frame->y1 = frame->y0 = y;
        addPrim(D_800BD130, frame);
    }
}

static void WmSetCamMode(s16 arg0) {
    D_801164F8 = arg0;
    if (WmGetModelIdFromPcEntity() != 3) {
        D_801164FC = D_801164F8;
    }
}

static s16 WmGetCamMode(void) { return D_801164F8; }

static void func_800BCA48(void) {
    if (D_801164F8 == 1) {
        D_801164F8 = D_801164FC;
    }
}

// Retry: 42 versus 45 instructions; zero-load opcodes, GTE macros, registers and scheduling still differ.
// Handwritten GTE loop (inputs carried in $t4 and $t6, fixed scratchpad registers): retained assembly.
// It copies the 122 block vertices to the scratchpad and lowers a far vertex by the square of its
// depth past nearDepth plus its distance from the screen centre.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/world/nonmatchings/world", func_800BCA78);
#else
void func_800BCA78(SVECTOR* vertices, s32 nearDepth) {
    SVECTOR* scratch = (SVECTOR*)0x1F800000;
    s32 i;
    s32 depth;
    s32 screenX;
    s32 drop;
    s32 sxy;

    // The assembly also clears IR1 and IR3 first; RTPS overwrites both. Its first pass reads an
    // unset screen X, and adjusts nothing unless nearDepth is negative.
    depth = 0;
    screenX = 0;
    for (i = 0; i < 122; i++) {
        scratch[i] = vertices[i];
        gte_ldv0(&vertices[i]);
        gte_rtps();
        depth -= nearDepth;
        if (depth > 0 && i != 0) {
            screenX = (s16)screenX - 160;
            if (screenX < 0) {
                screenX = -screenX;
            }
            drop = ((u32)depth >> 6) + ((u32)screenX >> 5);
            scratch[i - 1].vy -= drop * drop;
        }
        gte_stsz(&depth);
        gte_stsxy2(&sxy);
        depth >>= 2;
        screenX = sxy;
    }
}
#endif

// It projects the scratchpad vertices three at a time, in place: each entry becomes screen x, y, depth and two
// flags that say the point is inside the 320 by 240 screen.
// Stacked dead code: the dead ifs set the reference counts
// the register allocator reads; each one left is needed (dropping any one alone breaks the match).
// Use the straight GTE operations for the triple projection.
#ifndef PLATFORM_PSYZ
#undef gte_SetFarColor
#undef gte_SetGeomScreen
#undef gte_SetRotMatrix
#undef gte_SetTransMatrix
#undef gte_avsz3
#undef gte_avsz4
#undef gte_dpcs
#undef gte_dpct
#undef gte_ldR11R12
#undef gte_ldR13R21
#undef gte_ldR31R32
#undef gte_ldclmv
#undef gte_lddp
#undef gte_ldlv0
#undef gte_ldrgb
#undef gte_ldrgb3
#undef gte_ldv0
#undef gte_ldv3
#undef gte_nclip
#undef gte_op12
#undef gte_rt
#undef gte_rtir
#undef gte_rtps
#undef gte_rtpt
#undef gte_rtv0
#undef gte_rtv0tr
#undef gte_stclmv
#undef gte_stflg
#undef gte_stlvl
#undef gte_stlvnl
#undef gte_stopz
#undef gte_stotz
#undef gte_strgb
#undef gte_strgb3
#undef gte_stsv
#undef gte_stsxy
#undef gte_stsxy2
#undef gte_stsxy3
#undef gte_stsz
#undef gte_stsz3
#undef gte_stszotz
#endif
#include <psxsdk/inline_c.h>

typedef struct {
    s16 x;
    s16 y;
    u16 z;
    u8 insideX;
    u8 insideY;
} WmScreenVertex;

void func_800BCB2C(void) {
    WmScreenVertex* screen = (WmScreenVertex*)0x1F800000;
    s32 triplesRemaining = 42;
    u32 firstLessSecond, secondEqualsThird, firstDiffersSecond, firstDiffersThird, firstSecondBits;
    u32 firstXY;
    // The target keeps both later coordinates in work registers.
    GTE_WORK_LOCAL(u32, secondXY, 12);
    GTE_WORK_LOCAL(u32, thirdXY, 13);
    u32 firstPacked;
    u32 screenY;

// Label loop keeps the single scratchpad pointer.
projectTriple: {
    gte_ldv3c(screen);
    triplesRemaining--;
    firstXY = (u16)(unsigned long)screen;
    gte_rtpt_b();
    if (firstXY != 0) {
        firstXY = *(u32*)&screen[-3].x;
        secondXY = *(u32*)&screen[-2].x;
        thirdXY = *(u32*)&screen[-1].x;
        // Dead conditions.
        firstLessSecond = firstXY < secondXY;
        secondEqualsThird = secondXY == thirdXY;
        firstDiffersSecond = firstXY != secondXY;
        firstDiffersThird = firstXY != thirdXY;
        firstSecondBits = firstXY ^ secondXY; // Dead comparison local.
        // Stacked dead conditions separate the coordinate groups.
        firstPacked = firstXY;
        firstXY = (u16)firstXY;
        // Dead ifs keep the register allocation; screenY is overwritten below.
        if ((firstLessSecond < 3) | (firstDiffersSecond < 3) | ((u32)triplesRemaining < 3) |
            ((unsigned long)screen < 3)) {
            screenY = 0;
        }
        if ((firstLessSecond < 4) | (firstDiffersSecond < 4) | ((u32)triplesRemaining < 4) |
            ((unsigned long)screen < 4)) {
            screenY = 0;
        }
        if ((firstLessSecond < 5) | (firstDiffersSecond < 5) | ((u32)triplesRemaining < 5) |
            ((unsigned long)screen < 5)) {
            screenY = 0;
        }
        if ((firstLessSecond < 6) | (firstDiffersSecond < 6) | ((u32)triplesRemaining < 6) |
            ((unsigned long)screen < 6)) {
            screenY = 0;
        }
        if ((firstLessSecond < 7) | (firstDiffersSecond < 7) | ((u32)triplesRemaining < 7) |
            ((unsigned long)screen < 7)) {
            screenY = 0;
        }
        if ((firstLessSecond < 8) | (firstDiffersSecond < 8) | ((u32)triplesRemaining < 8) |
            ((unsigned long)screen < 8)) {
            screenY = 0;
        }
        if (firstDiffersSecond < 9) {
            screenY = 0;
        }
        if ((u32)triplesRemaining < 9) {
            screenY = 0;
        }
        if ((unsigned long)screen < 9) {
            screenY = 0;
        }
        if (firstDiffersSecond < 10) {
            screenY = 0;
        }
        if ((u32)triplesRemaining < 10) {
            screenY = 0;
        }
        if ((unsigned long)screen < 10) {
            screenY = 0;
        }
        // Dead ifs keep the register allocation; screenY is overwritten below.
        if ((firstSecondBits < 1) | (firstSecondBits < 2) | (firstSecondBits < 3) | (firstSecondBits < 4) |
            (firstSecondBits < 5) | (firstSecondBits < 6) | (firstSecondBits < 7) | (firstSecondBits < 8) |
            (firstSecondBits < 9) | (firstSecondBits < 10) | (firstSecondBits < 11) | (firstSecondBits < 12) |
            (firstSecondBits < 13) | (firstSecondBits < 14) | (firstSecondBits < 15) | (firstSecondBits < 16) |
            (firstSecondBits < 17) | (firstSecondBits < 18) | (firstSecondBits < 19) | (firstSecondBits < 20)) {
            screenY = 0;
        }
        if ((u32)triplesRemaining < 11) {
            screenY = 0;
        }
        if ((u32)triplesRemaining < 12) {
            screenY = 0;
        }
        if ((u32)triplesRemaining < 13) {
            screenY = 0;
        }
        if ((u32)triplesRemaining < 14) {
            screenY = 0;
        }
        screenY = firstPacked >> 16;
        firstXY = firstXY < 320;
        screenY = screenY < 240;
        screen[-3].insideX = firstXY;
        screen[-3].insideY = screenY;
        // Dead ifs keep the register allocation; firstXY is no longer needed.
        if ((firstLessSecond < 1) | (firstDiffersSecond < 1) | ((u32)triplesRemaining < 1) |
            ((unsigned long)screen < 1)) {
            firstXY = 0;
        }
        if ((firstLessSecond < 2) | (firstDiffersSecond < 2) | ((u32)triplesRemaining < 2) |
            ((unsigned long)screen < 2)) {
            firstXY = 0;
        }
        if ((firstLessSecond < 3) | (firstDiffersSecond < 3) | ((u32)triplesRemaining < 3) |
            ((unsigned long)screen < 3)) {
            firstXY = 0;
        }
        if ((firstLessSecond < 4) | (firstDiffersSecond < 4) | ((u32)triplesRemaining < 4) |
            ((unsigned long)screen < 4)) {
            firstXY = 0;
        }
        if ((firstLessSecond < 5) | (firstDiffersSecond < 5) | ((u32)triplesRemaining < 5) |
            ((unsigned long)screen < 5)) {
            firstXY = 0;
        }
        if ((firstLessSecond < 6) | (firstDiffersSecond < 6) | ((u32)triplesRemaining < 6) |
            ((unsigned long)screen < 6)) {
            firstXY = 0;
        }
        if ((firstLessSecond < 7) | (firstDiffersSecond < 7) | ((u32)triplesRemaining < 7) |
            ((unsigned long)screen < 7)) {
            firstXY = 0;
        }
        if ((firstLessSecond < 8) | (firstDiffersSecond < 8) | ((u32)triplesRemaining < 8) |
            ((unsigned long)screen < 8)) {
            firstXY = 0;
        }
        if ((u32)triplesRemaining < 9) {
            firstXY = 0;
        }
        if (firstLessSecond < 14) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 14) {
            firstXY = 0;
        }
        if (firstLessSecond < 15) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 15) {
            firstXY = 0;
        }
        if (firstLessSecond < 16) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 16) {
            firstXY = 0;
        }
        if (firstLessSecond < 17) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 17) {
            firstXY = 0;
        }
        if (firstLessSecond < 18) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 18) {
            firstXY = 0;
        }
        if (firstLessSecond < 19) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 19) {
            firstXY = 0;
        }
        if (firstLessSecond < 20) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 20) {
            firstXY = 0;
        }
        // Dead comparisons after the first vertex.
        if (firstLessSecond < 21) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 21) {
            firstXY = 0;
        }
        if (firstLessSecond < 22) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 22) {
            firstXY = 0;
        }
        if (firstLessSecond < 23) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 23) {
            firstXY = 0;
        }
        if (firstLessSecond < 24) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 24) {
            firstXY = 0;
        }
        if (firstLessSecond < 25) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 25) {
            firstXY = 0;
        }
        if (firstLessSecond < 26) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 26) {
            firstXY = 0;
        }
        if (firstLessSecond < 27) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 27) {
            firstXY = 0;
        }
        if (firstLessSecond < 28) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 28) {
            firstXY = 0;
        }
        if (firstLessSecond < 29) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 29) {
            firstXY = 0;
        }
        if (firstLessSecond < 30) {
            firstXY = 0;
        }
        if (firstDiffersSecond < 30) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 31) | (firstDiffersSecond < 32) | (firstDiffersSecond < 33) |
            (firstDiffersSecond < 34) | (firstDiffersSecond < 35)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 36) | (firstDiffersSecond < 37) | (firstDiffersSecond < 38) |
            (firstDiffersSecond < 39) | (firstDiffersSecond < 40)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 41) | (firstDiffersSecond < 42) | (firstDiffersSecond < 43) |
            (firstDiffersSecond < 44) | (firstDiffersSecond < 45)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 46) | (firstDiffersSecond < 47) | (firstDiffersSecond < 48) |
            (firstDiffersSecond < 49) | (firstDiffersSecond < 50)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 51) | (firstDiffersSecond < 52) | (firstDiffersSecond < 53) |
            (firstDiffersSecond < 54) | (firstDiffersSecond < 55)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 56) | (firstDiffersSecond < 57) | (firstDiffersSecond < 58) |
            (firstDiffersSecond < 59) | (firstDiffersSecond < 60)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 61) | (firstDiffersSecond < 62) | (firstDiffersSecond < 63) |
            (firstDiffersSecond < 64) | (firstDiffersSecond < 65)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 66) | (firstDiffersSecond < 67) | (firstDiffersSecond < 68) |
            (firstDiffersSecond < 69) | (firstDiffersSecond < 70)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 71) | (firstDiffersSecond < 72) | (firstDiffersSecond < 73) |
            (firstDiffersSecond < 74) | (firstDiffersSecond < 75)) {
            firstXY = 0;
        }
        if ((firstDiffersSecond < 76) | (firstDiffersSecond < 77) | (firstDiffersSecond < 78) |
            (firstDiffersSecond < 79) | (firstDiffersSecond < 80)) {
            firstXY = 0;
        }
        // Dead comparison checks.
        if ((firstSecondBits < 1) | (firstSecondBits < 2) | (firstSecondBits < 3) | (firstSecondBits < 4) |
            (firstSecondBits < 5) | (firstSecondBits < 6) | (firstSecondBits < 7) | (firstSecondBits < 8) |
            (firstSecondBits < 9) | (firstSecondBits < 10) | (firstSecondBits < 11) | (firstSecondBits < 12) |
            (firstSecondBits < 13) | (firstSecondBits < 14) | (firstSecondBits < 15) | (firstSecondBits < 16) |
            (firstSecondBits < 17) | (firstSecondBits < 18) | (firstSecondBits < 19) | (firstSecondBits < 20)) {
            firstXY = 0;
        }
        if ((u32)triplesRemaining < 11) {
            firstXY = 0;
        }
        if ((u32)triplesRemaining < 12) {
            firstXY = 0;
        }
        if ((u32)triplesRemaining < 13) {
            firstXY = 0;
        }
        if ((u32)triplesRemaining < 14) {
            firstXY = 0;
        }
        if (firstLessSecond < secondXY) {
            firstXY = 0;
        }
        if (firstLessSecond < secondEqualsThird) {
            firstXY = 0;
        }
        if (firstLessSecond < firstDiffersSecond) {
            firstXY = 0;
        }
        if (firstLessSecond < firstDiffersThird) {
            firstXY = 0;
        }
        // Dead store between the first and second vertices.
        if (screenY) {
            firstXY = 0;
        }
        screenY = secondXY;
        secondXY = (u16)secondXY;
        screenY >>= 16;
        secondXY = secondXY < 320;
        screenY = screenY < 240;
        screen[-2].insideX = secondXY;
        screen[-2].insideY = screenY;
        // Dead store between the second and third vertices.
        if (screenY) {
            secondXY = 0;
        }
        screenY = thirdXY;
        thirdXY = (u16)thirdXY;
        screenY >>= 16;
        thirdXY = thirdXY < 320;
        screenY = screenY < 240;
        screen[-1].insideX = thirdXY;
        screen[-1].insideY = screenY;
    }
    gte_stsxyz3c(screen);
    screen += 3;
}
    if (triplesRemaining > 0) {
        goto projectTriple;
    }
}

// Handwritten assembly: no stack frame, the loop state in $t0-$t9, a `bgez $zero` jump and nop padding.
// It fills the POLY_GT3 buffer of a block with its visible triangles: screen positions from the
// scratchpad (func_800BCB2C), colours from the vertex normals (NCT), the CLUT row from the depth fog
// and the OT entry from the deepest vertex. A triangle that is near and covers the point (160, 160)
// sets D_800BD13C. The loop runs once before it tests `end`, as the assembly does. The assembly links
// the OT entry by hand and assumes its top byte is 0, as ClearOTagR leaves it; addPrim gives the same.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/world/nonmatchings/world", func_800BCBE8);
#else
#ifndef gte_nct
#ifdef PLATFORM_PSYZ
#define gte_nct() Psyz_GteCommand(0x00D80420)
#else
// The SDK form, as include/psxsdk/inline_c.h has it.
#define gte_nct() __asm__ volatile("nop;nop;.word 0x4AD80420")
#endif
#endif

void func_800BCBE8(WorldTriangle* tris, WorldTriangle* end, SVECTOR* norms, u32* prims) {
    WmScreenVertex* screen = (WmScreenVertex*)0x1F800000;
    WorldTriangle* tri;
    WmScreenVertex* a;
    WmScreenVertex* b;
    WmScreenVertex* c;
    POLY_GT3* prim;
    s32 i0;
    s32 i1;
    s32 i2;
    s32 opz;
    s32 maxZ;
    s32 fog;
    s32 depth;
    u32 tex;

    prim = (POLY_GT3*)prims;
    tri = tris;
    do {
        i0 = tri->vert[0] & 0x7F;
        i1 = tri->vert[1] & 0x7F;
        i2 = tri->vert[2] & 0x7F;
        a = &screen[i0];
        b = &screen[i1];
        c = &screen[i2];
        gte_ldsxy3(*(u32*)&a->x, *(u32*)&b->x, *(u32*)&c->x);
        gte_nclip();
        // Off screen: no vertex inside the screen width, or none inside its height.
        if (!(a->insideX | b->insideX | c->insideX) || !(a->insideY | b->insideY | c->insideY)) {
            continue;
        }
        gte_stopz(&opz);
        if (D_800BD144 != 0 && D_800BD144 == (s32)tri) {
            D_800BD144 = 0;
        }
        if (opz < 0) {
            continue;
        }
        if (a->z < b->z) {
            maxZ = b->z < c->z ? c->z : b->z;
        } else {
            maxZ = a->z < c->z ? c->z : a->z;
        }
        gte_ldrgb(&prim->r0);
        gte_ldv3(&norms[i0], &norms[i1], &norms[i2]);
        if (maxZ <= D_800BD134 && (a->x < 160 || b->x < 160 || c->x < 160) &&
            (a->x > 160 || b->x > 160 || c->x > 160) && (a->y < 160 || b->y < 160 || c->y < 160) &&
            (a->y > 160 || b->y > 160 || c->y > 160)) {
            D_800BD13C = 1;
        }
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_nct();
        fog = 0;
        if (D_800BD138 != 0) {
            depth = maxZ - D_800BD138;
            if (depth > 0) {
                fog = (depth >> 3) & 0xFFC0;
                if (fog > 0x3C0) {
                    fog = 0x3C0;
                }
            }
        }
        tex = D_800BD148[tri->textureAndLocationAndFlags & 0x1FF];
        prim->u0 = tri->u0;
        prim->v0 = tri->v0;
        prim->clut = tex + fog;
        prim->u1 = tri->u1;
        prim->v1 = tri->v1;
        prim->tpage = tex >> 16;
        prim->u2 = tri->u2;
        prim->v2 = tri->v2;
        prim->pad2 = tri->textureAndLocationAndFlags;
        addPrim(&D_800BD130[maxZ >> 4], prim);
        gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
        prim++;
    } while (++tri < end);
}
#endif

// Handwritten GTE pipeline: retained assembly; native C preserves signed inputs and MAC wrapping.
// Its three bgtz exits go to func_800BD124 (return 0), the first code in the world_unk
// segment: the tail of this routine, not a C function.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/world/nonmatchings/world", func_800BCECC);
#else
s32 func_800BCECC(WorldTriangle* tri, SVECTOR* point, s32* height) {
    SVECTOR* vertices = (SVECTOR*)0x1F800000;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;
    SVECTOR* start;
    SVECTOR* end;
    s32 i;
    s32 dx;
    s32 dz;
    s32 px;
    s32 pz;
    s32 cross;
    SVECTOR ab;
    SVECTOR ac;
    s32 normalX;
    s32 normalY;
    s32 normalZ;
    s32 numerator;

    a = &vertices[tri->vert[0] & 0x7F];
    b = &vertices[tri->vert[1] & 0x7F];
    c = &vertices[tri->vert[2] & 0x7F];
    for (i = 0; i < 3; i++) {
        start = i == 0 ? a : i == 1 ? b : c;
        end = i == 0 ? b : i == 1 ? c : a;
        dx = (s16)(end->vx - start->vx);
        dz = (s16)(end->vz - start->vz);
        px = (s16)(point->vx - start->vx);
        pz = (s16)(point->vz - start->vz);
        cross = (u32)(dz * px) - (u32)(dx * pz);
        if (cross > 0) {
            return 0;
        }
    }
    ab.vx = b->vx - a->vx;
    ab.vy = b->vy - a->vy;
    ab.vz = b->vz - a->vz;
    ac.vx = c->vx - a->vx;
    ac.vy = c->vy - a->vy;
    ac.vz = c->vz - a->vz;
    normalX = (u32)(ab.vy * ac.vz) - (u32)(ab.vz * ac.vy);
    normalY = (u32)(ab.vz * ac.vx) - (u32)(ab.vx * ac.vz);
    normalZ = (u32)(ab.vx * ac.vy) - (u32)(ab.vy * ac.vx);
    normalY >>= 8;
    if (normalY != 0) {
        normalX >>= 8;
        normalZ >>= 8;
        numerator = (u32)normalY * a->vy + (u32)normalX * (a->vx - point->vx) + (u32)normalZ * (a->vz - point->vz);
        *height = (long long)numerator / normalY;
    } else {
        *height = (a->vy + b->vy + c->vy) / 3;
    }
    return 1;
}
#endif
