#include <game.h>
#include "../field/field_private.h"
#include <psyz/log.h>
#include <psyz/video.h>
#include <stdio.h>
#include <stdlib.h>

// FF7_BG_SHOT=<dir>, off by default. On the first frame of each field map,
// after AddBackgroundToRender and before the models add their primitives,
// NativeBgShot draws the frame's ordering table, which then holds the
// background alone, into the back buffer and saves that buffer's 320 x 240
// frame as <dir>/map-<id>.ppm. It appends the state the frame was drawn with
// to <dir>/shots.tsv: the camera scroll, the drawing offsets of the three
// background environments, the source offsets that cull and wrap the tiles,
// the layer depths and the animation states. The game then clears the
// buffer and draws the frame as usual, so the run is not changed.
//
// A field port can draw the same frame from that state and compare it with
// the saved one, pixel for pixel.
//
// With FF7_BG_SHOT_VRAM=1 it also saves the whole VRAM as it is before that
// frame is drawn, as <dir>/map-<id>.vram (1024 x 512 halfwords, little
// endian): the textures and palettes the frame reads, after whatever the
// map's scripts and loaders changed since the MIM upload.
//
// With FF7_BG_SHOT_FULL=1 it also saves that same frame as the game drew it,
// models, effects and windows included, as <dir>/map-<id>-full.ppm, and
// appends its map and buffer to <dir>/full.tsv; the state is the map's row of
// shots.tsv. NativeBgShotFull reads the frame at the start of the map's next
// field tick (from NativeTraceFieldTick, src/pc/main.c), when the game has
// drawn it and before that tick's script and SysFadeUpdate change the fade
// tiles the renderer may not have drawn yet; the two buffers swap each tick,
// so the frame's buffer is not cleared before then. A map that is left
// before its next tick has no full frame.
//
// With FF7_BG_SHOT_TICK=<n> it also saves the whole frame of the map's tick
// <n> (the first frame is tick 0), read the same way at the start of tick
// <n> + 1, as <dir>/map-<id>-later.ppm, and appends the state of that tick
// to <dir>/later.tsv in the columns of shots.tsv. A map that is left before
// tick <n> + 1 has no later frame. <dir>/later-frames.tsv lists each later
// frame's map and buffer, as full.tsv does for the first frames.

// With FF7_SOFT_RASTER=1 (src/pc/softraster.c) the saved frames are PSY-Z's
// software rasteriser's pixels, the PS1 GPU's integer rules, in place of the
// GPU renderer's.

typedef struct FieldBgSourceOffsets {
    DVECTOR layer01;
    DVECTOR layer2;
    DVECTOR layer3;
} FieldBgSourceOffsets;

extern FieldBgSourceOffsets g_FieldBgSourceOffsets;
extern DRAWENV D_80113FE4[2];
extern DRAWENV D_8011409C[2];

static const char* s_BgShotDir;
static s32 s_BgShotVram;
static s32 s_BgShotInit;
static s32 s_BgShotMap = -1;
static s32 s_BgShotFull;
// The map whose full frame waits for the next tick, -1 when none, the
// buffer row its frame starts on, and the name of its file.
static s32 s_FullMap = -1;
static s32 s_FullBuf;
static const char* s_FullName;
// FF7_BG_SHOT_TICK, -1 when unset, and the ticks of the current map so far.
static s32 s_LaterTick = -1;
static s32 s_MapTick;

unsigned char* NativeVramDump(int* w, int* h);

static void BgShotSave(const char* path, s32 y0) {
    RECT one = {0, 0, 1, 1};
    u_long pixel;
    int w;
    int h;
    unsigned char* rgb;
    FILE* f;
    s32 y;

    // A read from VRAM makes the renderer draw the primitives it holds.
    StoreImage(&one, &pixel);
    DrawSync(0);
    rgb = NativeVramDump(&w, &h);
    if (!rgb) {
        fprintf(stderr, "FF7_BG_SHOT: no VRAM dump\n");
        return;
    }
    f = fopen(path, "wb");
    if (f) {
        fprintf(f, "P6\n320 240\n255\n");
        for (y = 0; y < 240; y++) {
            fwrite(rgb + ((y0 + y) * w) * 3, 1, 320 * 3, f);
        }
        fclose(f);
    } else {
        fprintf(stderr, "FF7_BG_SHOT: cannot write %s\n", path);
    }
    free(rgb);
}

static void BgShotSaveVram(const char* path) {
    static u_short vram[1024 * 512];
    RECT all = {0, 0, 1024, 512};
    FILE* f;

    StoreImage(&all, (u_long*)vram);
    DrawSync(0);
    f = fopen(path, "wb");
    if (!f) {
        fprintf(stderr, "FF7_BG_SHOT: cannot write %s\n", path);
        return;
    }
    fwrite(vram, sizeof(vram[0]), 1024 * 512, f);
    fclose(f);
}

// Appends the frame's state to <dir>/<name>.tsv.
static void BgShotRow(const char* name, s32 buf, s32 y0, s32 drawn) {
    char path[1024];
    s32 i;
    FILE* f;
    long size;

    snprintf(path, sizeof(path), "%s/%s.tsv", s_BgShotDir, name);
    f = fopen(path, "a");
    if (!f) {
        fprintf(stderr, "FF7_BG_SHOT: cannot write %s\n", path);
        return;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    if (size == 0) {
        fprintf(f, "map\tbuf\tenabled\tscroll_x\tscroll_y\tshake_x\tshake_y\tphase2_x\tphase2_y\tphase3_x\tphase3_y"
                   "\tcam_ofs_x\tcam_ofs_y\tofs01_x\tofs01_y\tofs2_x\tofs2_y\tofs3_x\tofs3_y\tsrc01_x\tsrc01_y"
                   "\tsrc2_x\tsrc2_y\tsrc3_x\tsrc3_y\tdepth2\tdepth3\tvis\tdrawn\n");
    }
    fprintf(
        f, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t", g_FieldCurrentMap, buf, g_CameraScrollEnabled,
        g_CameraScrollX, g_CameraScrollY, g_FieldState.shakeX.currentOffset, g_FieldState.shakeY.currentOffset,
        g_FieldTriggers->layer2ScrollPhaseX, g_FieldTriggers->layer2ScrollPhaseY, g_FieldTriggers->layer3ScrollPhaseX,
        g_FieldTriggers->layer3ScrollPhaseY, g_FieldCamera->offset.vx, g_FieldCamera->offset.vy);
    fprintf(f, "%d\t%d\t%d\t%d\t%d\t%d\t", D_80113F2C[buf].ofs[0], D_80113F2C[buf].ofs[1] - y0, D_80113FE4[buf].ofs[0],
            D_80113FE4[buf].ofs[1] - y0, D_8011409C[buf].ofs[0], D_8011409C[buf].ofs[1] - y0);
    fprintf(f, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t", g_FieldBgSourceOffsets.layer01.vx, g_FieldBgSourceOffsets.layer01.vy,
            g_FieldBgSourceOffsets.layer2.vx, g_FieldBgSourceOffsets.layer2.vy, g_FieldBgSourceOffsets.layer3.vx,
            g_FieldBgSourceOffsets.layer3.vy, g_FieldState.layer2Depth, g_FieldState.layer3Depth);
    for (i = 0; i < 64; i++) {
        fprintf(f, "%02x", g_FieldState.backgroundLayerVisibility[i]);
    }
    fprintf(f, "\t%d\n", drawn);
    fclose(f);
}

void NativeBgShotFull(void) {
    char path[1024];
    FILE* f;

    if (s_FullMap < 0) {
        return;
    }
    if (s_FullMap == g_FieldCurrentMap) {
        // A read from VRAM makes the renderer draw what it holds.
        DrawSync(0);
        snprintf(path, sizeof(path), "%s/map-%d-%s.ppm", s_BgShotDir, s_FullMap, s_FullName);
        BgShotSave(path, s_FullBuf ? 232 : 0);
        // full.tsv for the first frames, later-frames.tsv for the later
        // ones (later.tsv holds their state).
        snprintf(path, sizeof(path), "%s/%s.tsv", s_BgShotDir, s_FullName[0] == 'f' ? "full" : "later-frames");
        f = fopen(path, "a");
        if (f) {
            fseek(f, 0, SEEK_END);
            if (ftell(f) == 0) {
                fprintf(f, "map\tbuf\n");
            }
            fprintf(f, "%d\t%d\n", s_FullMap, s_FullBuf);
            fclose(f);
        } else {
            fprintf(stderr, "FF7_BG_SHOT: cannot write %s\n", path);
        }
    }
    s_FullMap = -1;
}

void NativeBgShot(FieldRenderData* renderData, s32 drawn) {
    char path[1024];
    s32 buf;
    s32 y0;

    if (!s_BgShotInit) {
        s_BgShotInit = 1;
        s_BgShotDir = getenv("FF7_BG_SHOT");
        if (s_BgShotDir && !*s_BgShotDir) {
            s_BgShotDir = NULL;
        }
        s_BgShotVram = getenv("FF7_BG_SHOT_VRAM") != NULL;
        s_BgShotFull = getenv("FF7_BG_SHOT_FULL") != NULL;
        if (getenv("FF7_BG_SHOT_TICK") && *getenv("FF7_BG_SHOT_TICK")) {
            s_LaterTick = atoi(getenv("FF7_BG_SHOT_TICK"));
        }
    }
    if (!s_BgShotDir) {
        return;
    }
    buf = renderData == &g_FieldRenderData[0] ? 0 : 1;
    // The frame of buffer 1 starts at VRAM row 232; its offsets carry the 232.
    y0 = buf ? 232 : 0;
    if (g_FieldCurrentMap == s_BgShotMap) {
        if (++s_MapTick == s_LaterTick) {
            BgShotRow("later", buf, y0, drawn);
            s_FullMap = g_FieldCurrentMap;
            s_FullBuf = buf;
            s_FullName = "later";
        }
        return;
    }
    s_BgShotMap = g_FieldCurrentMap;
    s_MapTick = 0;

    DrawSync(0);
    if (s_BgShotVram) {
        snprintf(path, sizeof(path), "%s/map-%d.vram", s_BgShotDir, g_FieldCurrentMap);
        BgShotSaveVram(path);
    }
    ClearImage(&D_8007EAAC[buf].clip, 0, 0, 0);
    DrawOTag(&renderData->otSceneDrenv);
    DrawOTag(&renderData->ot[4095]);
    snprintf(path, sizeof(path), "%s/map-%d.ppm", s_BgShotDir, g_FieldCurrentMap);
    BgShotSave(path, y0);
    if (s_BgShotFull) {
        s_FullMap = g_FieldCurrentMap;
        s_FullBuf = buf;
        s_FullName = "full";
    }

    BgShotRow("shots", buf, y0, drawn);
}

// FF7_INTRO_SHOT=<dir> with FF7_INTRO_SHOT_TICKS=<n>[,<n>...]: the frames of
// the intro credits (ENDING_Loop(0), before the title) at the chosen ticks.
// Tick 0 is the first pass of ENDING_Loop's frame loop. The loop's StartFrame
// waits with VSync(0), the only wait in the loop that runs the VSync
// callback, so each callback is the start of one tick. At that point
// StartFrame's DrawSync has finished the tick before, and D_8007EBD0 still
// points at that tick's draw environment, whose clip is the frame it drew.
// The frame of tick <n> is saved at the start of tick <n> + 1 as
// <dir>/intro-<n>.ppm (the clip, 8 bits a channel, as the renderer holds
// VRAM), with a row of <dir>/intro.tsv (tick, clip x, y, w, h). With
// FF7_INTRO_SHOT_VRAM=1 it also saves <dir>/intro-<n>.vram (1024 x 512
// halfwords, little endian). The game exits after the last chosen tick.
// The intro ends at a key press: run it with no drive.
#define INTRO_SHOT_MAX 64
extern volatile s16 g_GameState; // stubs.c
static s32 s_IntroInit;
static const char* s_IntroDir;
static s32 s_IntroTicks[INTRO_SHOT_MAX];
static s32 s_IntroCount;
static s32 s_IntroTick = -1; // the tick whose frame the next callback finds
static s32 s_IntroDone;
static s32 s_IntroLast; // the last chosen tick

static void IntroShotSave(const char* path, const RECT* clip) {
    RECT one = {0, 0, 1, 1};
    u_long pixel;
    int w;
    int h;
    unsigned char* rgb;
    FILE* f;
    s32 y;

    StoreImage(&one, &pixel);
    DrawSync(0);
    rgb = Psyz_VideoAllocVramDump(&w, &h);
    if (!rgb) {
        fprintf(stderr, "FF7_INTRO_SHOT: no VRAM dump\n");
        return;
    }
    f = fopen(path, "wb");
    if (f) {
        fprintf(f, "P6\n%d %d\n255\n", clip->w, clip->h);
        for (y = 0; y < clip->h; y++) {
            fwrite(rgb + ((clip->y + y) * w + clip->x) * 3, 1, clip->w * 3, f);
        }
        fclose(f);
    } else {
        fprintf(stderr, "FF7_INTRO_SHOT: cannot write %s\n", path);
    }
    free(rgb);
}

void NativeIntroShotOnVSync(void) {
    char path[1024];
    const char* p;
    char* end;
    FILE* f;
    RECT clip;
    s32 i;

    if (!s_IntroInit) {
        s_IntroInit = 1;
        s_IntroDir = getenv("FF7_INTRO_SHOT");
        p = getenv("FF7_INTRO_SHOT_TICKS");
        while (s_IntroDir && *s_IntroDir && p && *p && s_IntroCount < INTRO_SHOT_MAX) {
            long n = strtol(p, &end, 0);
            if (end == p) {
                break;
            }
            s_IntroTicks[s_IntroCount++] = n;
            if (n > s_IntroLast) {
                s_IntroLast = n;
            }
            p = *end == ',' ? end + 1 : end;
        }
        if (!s_IntroCount) {
            s_IntroDone = 1;
        }
    }
    if (s_IntroDone) {
        return;
    }
    // Before the first StartFrame of the intro the pointer is unset; the
    // field sets it too, so the intro is over once a field has run.
    if (!D_8007EBD0) {
        return;
    }
    if (g_GameState == GAMESTATE_FIELD) {
        s_IntroDone = 1;
        return;
    }
    s_IntroTick++;
    for (i = 0; i < s_IntroCount; i++) {
        if (s_IntroTicks[i] != s_IntroTick) {
            continue;
        }
        clip = D_8007EBD0->clip;
        snprintf(path, sizeof(path), "%s/intro-%d.ppm", s_IntroDir, s_IntroTick);
        IntroShotSave(path, &clip);
        if (getenv("FF7_INTRO_SHOT_VRAM")) {
            snprintf(path, sizeof(path), "%s/intro-%d.vram", s_IntroDir, s_IntroTick);
            BgShotSaveVram(path);
        }
        snprintf(path, sizeof(path), "%s/intro.tsv", s_IntroDir);
        f = fopen(path, "a");
        if (f) {
            fseek(f, 0, SEEK_END);
            if (ftell(f) == 0) {
                fprintf(f, "tick\tx\ty\tw\th\n");
            }
            fprintf(f, "%d\t%d\t%d\t%d\t%d\n", s_IntroTick, clip.x, clip.y, clip.w, clip.h);
            fclose(f);
        }
        INFOF("FF7_INTRO_SHOT: tick %d", s_IntroTick);
        break;
    }
    if (s_IntroTick >= s_IntroLast) {
        s_IntroDone = 1;
        INFOF("FF7_INTRO_SHOT: done");
        exit(0);
    }
}
