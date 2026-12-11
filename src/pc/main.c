#include <game.h>
#include "../field/field_private.h"
#include <psyz/audio.h>
#include <psyz/dbgserver.h>
#include <psyz/input.h>
#include <psyz/system.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define DISK_CUE_FORMAT "disks/Final Fantasy VII (USA) (Disc %d).cue"

// libcd counts lid openings in CD_nopen and drops its cached directory when
// the count changes (tools/psyz/decomp/src/libcd/iso9660.c).
extern int CD_nopen;

// The disc number that main keeps (src/main/cd.c) and the movie table per disc.
extern int D_80071A64;
s32 SYS_GetDiskNo(void);
void SysMovieLoadMovieSettings(void);

// The disc in the drive: FF7_DISC=<1-3> at boot, 1 by default.
static s32 s_Disc = 1;

void NativeMovieInit(const char* cue); // movie_native.c

static s32 OpenDisc(s32 diskNo) {
    char path[64];

    snprintf(path, sizeof(path), DISK_CUE_FORMAT, diskNo);
    if (Psyz_CdSetDiskPath(path) < 0) {
        WARNF("failed to open disk image '%s'", path);
        return -1;
    }
    CD_nopen++;
    INFOF("disc %d in the drive: %s", diskNo, path);
    // the movie stream reads the disc image itself
    NativeMovieInit(path);
    return 0;
}

// GameMain asks for disc n at a disc change (opcode DSKCG) and when a save
// from another disc loads (src/main/110B8.c). On the PS1, DSCHANGE asks the
// player to swap the disc and waits; natively the image of disc n opens at
// once, so the disc check passes and the wait does not run. A disc whose
// image fails to open leaves the old disc in, and DSCHANGE then waits.
static void TraceVSyncMark(const char* what); // FF7_TRACE_VSYNC, below
void NativeInsertDisc(s32 diskNo) {
    TraceVSyncMark("main field loop");
    if (diskNo == s_Disc || diskNo < 1 || diskNo > 3) {
        return;
    }
    if (OpenDisc(diskNo) < 0) {
        OpenDisc(s_Disc);
        return;
    }
    s_Disc = diskNo;
    // What func_80034150 (src/main/cd.c) does when DSCHANGE sees the new
    // disc: the disc number, then that disc's movie table.
    D_80071A64 = SYS_GetDiskNo();
    SysMovieLoadMovieSettings();
}

static void ReserveAddrRam(uintptr_t addr, size_t size) {
    void* p = mmap((void*)addr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    if (p == MAP_FAILED) {
        ERRORF("failed to reserve 0x%08X with len 0x%x", addr, size);
        exit(1);
    }
}

static void ReservePsxRam(void) {
    ReserveAddrRam(0x80010000, 0x1F0000);
    ReserveAddrRam(0x1F800000, 0x400);
}

unsigned char g_FileBufCmp[0x80000];
unsigned char g_FileBufDec[0x80000];

static void LoadFile(const char* filename, void* dst, size_t len) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        ERRORF("failed to load '%s'", filename);
        exit(1);
    }
    fread(dst, 1, len, f);
    fclose(f);
}

extern u8* D_800707C0;
extern s8 D_80062DFC;

typedef struct {
    s32 tableBase;
    s32 rowBase;
    s32 vAdd;
    s32 clutRow;
} GlyphMode;

void* SysCdromGetPackPointer(void* ptr, s32 idx) { return (u8*)ptr + ((s32*)ptr)[idx]; }

u8* D_8003623C; // header of the selected frame
u8* D_80036240; // parts of the selected frame
s32 func_80036244(void* anim, u16 frame) {
    u8* base = anim;
    s16 frameTableOff = *(s16*)(base + 2);
    u8* hdr = base + frame * 8 + frameTableOff * 4 + 4;
    u8* parts = base + *(s32*)(base + *(s16*)(hdr + 2) * 4 + 4);

    D_8003623C = hdr;
    D_80036240 = parts + 4;
    return *(s32*)parts;
}

extern void GameMain(void);

// PSY-Z copies the pads to the InitPAD buffers before it runs the VSync
// callback, and polls the platform again on the next VSync. A pad frame that
// the debug server injects in its callback (POST /input) never reaches the
// game. Copy the current frame to the game's buffers after that callback.
extern u8 s_PadBuffers[2][34];
static PsyzVSyncCb s_PrevVSyncCb;
// FF7_BOOT_BATTLE=<scene id>, off by default. Start a new game as usual. Five
// seconds after the field has the game, this asks for one battle with the
// values the field script opcode BATTLE writes (OpcodeFuncBatle). The field
// loop then leaves through its own EVTCMD_ENTERING_BATTLE path, and main calls
// func_800111E4 as it does for any field battle.
// The opcode waits while another event command is pending. This does not: it
// replaces any pending command, and the log line names the command replaced.
// No script opcode waits for this battle to clear the command when it ends, so
// it is marked as a random encounter (D_8007EBC8), as FieldBattleCheck does:
// FIELD_Main then clears the command on the way back. Without that the field
// asks for the same battle again as soon as it runs.
#define BOOT_BATTLE_DELAY 300
extern volatile s16 g_GameState;
extern u8 D_8007EBC8;
static s32 s_BootBattleScene = -1;
static s32 s_BootBattleFrames;
// FF7_BOOT_EVENT=<command>:<param>[:<game>], off by default: the same, for any
// field event command (EVTCMD_* in include/game.h) with its parameter, once,
// after the same delay. 8 opens shop <param>, 14 the save screen, 1 a map
// change. It replaces any pending command. 12 starts minigame <game> as the
// script opcode MGAME does (OpcodeFuncMgame), with field <param> to return to:
// 0 highway, 1 chocobo, 2 snobo, 3 condor, 4 submar, 5 jet, 6 snobo2.
static s32 s_BootEventCmd = -1;
static s32 s_BootEventParam;
static s32 s_BootEventGame;
static s32 s_BootEventFrames;
static void BootEventOnVSync(void) {
    if (s_BootEventCmd < 0 || g_GameState != GAMESTATE_FIELD) {
        return;
    }
    if (++s_BootEventFrames < BOOT_BATTLE_DELAY) {
        return;
    }
    INFOF("FF7_BOOT_EVENT: command %d param %d game %d, event command was %d", s_BootEventCmd, s_BootEventParam,
          s_BootEventGame, g_FieldState.eventCmd);
    g_FieldState.eventCmd = s_BootEventCmd;
    g_FieldState.eventCmdParam = s_BootEventParam;
    if (s_BootEventCmd == EVTCMD_LOAD_MINIGAME) {
        g_FieldState.movieCommandState = MOVCMD_IDLE;
        g_FieldState.backgroundLayerVisibility[0] = s_BootEventGame; // the minigame id
    }
    s_BootEventCmd = -1;
}
// FF7_BOOT_MAPS=<first>-<last>[:<seconds>], off by default: a sweep of field
// maps in one run (tools/native/native-fields.sh). After the boot delay it
// changes to map <first>, then to the next id each <seconds> (default 8) of
// field time, as a gateway does (FieldEntityGatewayMapLoad) but with the
// player at (0, 0) on triangle 0. Ids 1 to 64 are the world map and are
// skipped, and so is each id in FF7_BOOT_MAPS_SKIP=<id>,<id>,... (the maps
// with no loadable DAT, tools/native/field-unloadable.py). A change the field
// has in hand already goes first. FF7_BOOT_MAPS_PARTY=<char>,<char>,<char>
// (character ids, 255 for an empty slot) sets the party before each change:
// NEW GAME has Cloud alone, and some maps give the leader animations that
// only another character's model has (JUNBIN1, field 396).
// FF7_BOOT_MAPS_SET=<offset>=<byte>,... writes those bytes of the save map
// before each change: memory_bank_4[30] (0xEC2) 2 shows the gateway arrows
// and the position cursor, bit 7 of memory_bank_5[0x83] (0x1027) the rain.
// FF7_BOOT_MAPS_DISC=<id>=<disc>,... puts disc <disc> in the drive before
// the change to map <id> (NativeInsertDisc), as FF7_DISC does for
// FF7_BOOT_BATTLE: NEW GAME asks for disc 1, and a map whose files differ
// between the discs (FIELD/TUNNEL_6.MIM, field 778) then reads the disc
// that story reaches it on.
static s32 s_BootMapNext = -1;
static u8 s_BootMapDisc[1024];
static s32 s_BootMapSetCount;
static u16 s_BootMapSetAt[16];
static u8 s_BootMapSetTo[16];
static s32 s_BootMapParty[3] = {-1, -1, -1};
static s32 s_BootMapLast;
static u8 s_BootMapSkip[1024];
static s32 s_BootMapEvery = 8 * 60;
static s32 s_BootMapFrames;
static void BootMapsOnVSync(void) {
    if (s_BootMapNext < 0 || g_GameState != GAMESTATE_FIELD) {
        return;
    }
    if (++s_BootMapFrames < s_BootMapEvery) {
        return;
    }
    if (g_FieldState.eventCmd != EVTCMD_NONE) {
        return;
    }
    if (s_BootMapNext > s_BootMapLast) {
        INFOF("FF7_BOOT_MAPS: done");
        s_BootMapNext = -1;
        return;
    }
    if ((u32)(s_BootMapNext - 1) < 64) {
        s_BootMapNext = 65;
    }
    while (s_BootMapNext <= s_BootMapLast && s_BootMapNext < 1024 && s_BootMapSkip[s_BootMapNext]) {
        INFOF("FF7_BOOT_MAPS: map %d skipped", s_BootMapNext);
        s_BootMapNext++;
    }
    if (s_BootMapNext > s_BootMapLast) {
        INFOF("FF7_BOOT_MAPS: done");
        s_BootMapNext = -1;
        return;
    }
    INFOF("FF7_BOOT_MAPS: map %d", s_BootMapNext);
    if (s_BootMapNext < 1024 && s_BootMapDisc[s_BootMapNext]) {
        NativeInsertDisc(s_BootMapDisc[s_BootMapNext]);
        INFOF("FF7_BOOT_MAPS_DISC: disc %d for map %d", s_Disc, s_BootMapNext);
    }
    if (s_BootMapParty[0] >= 0) {
        s32 i;
        for (i = 0; i < 3; i++) {
            // the party list and the field's copy that the PC opcode reads
            Savemap.partyID[i] = s_BootMapParty[i];
            Savemap.memory_bank_2[9 + i] = s_BootMapParty[i];
        }
    }
    {
        s32 i;
        for (i = 0; i < s_BootMapSetCount; i++) {
            ((u8*)&Savemap)[s_BootMapSetAt[i]] = s_BootMapSetTo[i];
        }
    }
    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
    g_FieldState.eventCmdParam = s_BootMapNext;
    g_FieldState.movieCommandState = MOVCMD_IDLE;
    g_FieldState.pcPosX = 0;
    g_FieldState.pcPosY = 0;
    g_FieldState.pcPosI = 0;
    g_FieldState.pcDirection = 0;
    s_BootMapNext++;
    s_BootMapFrames = 0;
}
static void BootBattleOnVSync(void) {
    if (s_BootBattleScene < 0 || g_GameState != GAMESTATE_FIELD) {
        return;
    }
    if (++s_BootBattleFrames < BOOT_BATTLE_DELAY) {
        return;
    }
    INFOF("FF7_BOOT_BATTLE: scene %d, event command was %d", s_BootBattleScene, g_FieldState.eventCmd);
    // NEW GAME asks for disc 1 (Savemap.memory_bank_1[768]). The battle reads
    // the disc FF7_DISC named instead: SNOVA/LASBOSS3.BIN (Supernova, effect
    // 143) is on disc 3 only. The battle files are at the same sectors on the
    // three discs.
    if (getenv("FF7_DISC")) {
        NativeInsertDisc(atoi(getenv("FF7_DISC")));
    }
    g_FieldState.eventCmd = EVTCMD_ENTERING_BATTLE;
    g_FieldState.eventCmdParam = s_BootBattleScene;
    g_FieldState.movieCommandState = MOVCMD_IDLE;
    D_8007EBE0 = 1;
    D_8007EBC8 = 1;
    s_BootBattleScene = -1;
}

// FF7_TRACE=1, off by default. Logs the game state, the field map id
// (g_FieldCurrentMap) and the event command when they change, the gateways,
// the control direction and the walkmesh (corners and neighbours of each
// triangle) of each field when it starts, the state of the four dialog
// windows when it changes, the player's position every 5 frames in the
// field, in the menu module the overlay id and the main menu row, and in the world map its loop
// state, camera and player position every 30 frames and its random battle conditions when they change. A scripted drive
// steers by these lines (tools/native/native-walk.py). The lines start with "TRACE".
static s32 s_Trace;
static s32 s_TraceState = -1;
static s32 s_TraceEventCmd = -1;
static s32 s_TraceCamera[6];
extern s16 g_CameraScrollStartX;
extern s16 g_CameraScrollStartY;
extern s16 g_CameraScrollNumSteps;
extern s16 g_CameraScrollCurrentStep;
void FieldBGGetEntityScreenPos(SVECTOR* screenPos);
static s32 s_TraceMap = -1;
static s32 s_TraceGates;
static s32 s_TraceMenu = -1;
static s32 s_TraceRow = -1;
extern s32 D_80062DD4;                // the menu overlay id (src/main/ovl.c)
extern s32 g_PartyMenuSelectedMenuId; // the main menu row
// the name entry cursor (src/menu/namemenu.c): the side (0 the letters, 1 the
// commands on the right), its row, and the name cursor
static s32 s_TraceNameMenu;
static s32 s_TraceName[3];
extern s32 D_801D9024;
extern MenuTable D_801D9744[2];
extern u8 D_801D978C;
static s16 s_TraceWindow[4] = {-1, -1, -1, -1};
// the text of a dialog page that waits for circle, and the pointer row of a
// choice (OpcodeFuncAsk, field_opcodes.c): only the choice update shows the
// pointer in WSTATE_TXT_DONE (field_dialog.c). The walker picks an answer by
// its text (native-walk.py, ask:<text>)
extern u8 g_WindowString[4][256];
static s16 s_TraceAskRow[4] = {-1, -1, -1, -1};
// the world map (src/world/world.h): its loop state, the camera view, rotation,
// pitch and distance, and the player actor's position
extern s32 D_800E566C;
extern s32 D_800E5648;
extern s32 D_800E560C;
extern s16 D_800E56D8;
extern s32 D_800E5614;
extern u8* D_8010AD40; // the player's WorldActor, its position (VECTOR) at 0x0C
static s32 s_TraceWorld[2] = {-99, -99};
// the world map's random battle conditions (world.c func_800B832C): the
// field's BTLON switch, the world script's switch, the flag that menus,
// dialogs and battles clear while they run, and the danger count
extern s32 D_80116280;
extern s32 D_800E55FC;
extern s32 D_80116284;
static s32 s_TraceEncounters[3] = {-99, -99, -99};
static s32 s_TraceFrames;
static s32 s_TraceParty = -1; // Savemap.partyID as one word, to log its changes
// the first four bytes of the pad 0 buffer the game reads, and the tutorial
// flag: while it is set, InputReadPadsRaw takes the keys from the tutorial
// script instead of the pad (src/main/input.c)
static u32 s_TracePad = 0xFFFFFFFF;
static s32 s_TraceTutorial = -1;
extern s32 g_TutorialActive;
// the last logged x, y and talk flag of each field model (the talk check in
// field_entity.c needs a model in range and the player facing it)
static s32 s_TraceModel[32][3];
// the last logged active flag of each field line (-1: log it again)
static s8 s_TraceLine[32];
void NativeTraceBattle(s32 frame);        // drive.c
void NativeTraceBattleReady(s32 frame);   // drive.c
void NativeTraceBattleEffects(s32 frame); // drive.c
void NativeTraceBattleModels(s32 frame);  // drive.c

// With FF7_TRACE, the seed of each battle's random table. batini.c seeds it
// with VSync(-1), PSY-Z's own VSync count, which no other trace line gives.
// The native link wraps the call (-Wl,--wrap in CMakeLists.txt): this logs
// the seed and runs the game's function unchanged.
void __real_SysInitRndTablePos(s32 seed);
// With FF7_TRACE, from a battle's seed line until the game leaves the battle
// state, each random draw the game makes through btlrand.c's entry points and
// libc rand() (PSY-Z's libc2/rand.c: the PS1 BIOS generator, A(0x2F), with
// one state from boot), as "rnd <source> <value>".
// The link wraps the calls other files make; a call inside btlrand.c is part
// of the logged entry point. s_TraceRandCalls counts every wrapped rand()
// call since boot, logged at each seed line.
static s32 s_TraceRnd;
static u32 s_TraceRandCalls;
void __wrap_SysInitRndTablePos(s32 seed) {
    if (s_Trace) {
        INFOF("TRACE frame %d battle seed %d", s_TraceFrames, seed);
        INFOF("TRACE frame %d rnd rand calls %u", s_TraceFrames, s_TraceRandCalls);
        s_TraceRnd = 1;
    }
    __real_SysInitRndTablePos(seed);
}

u8 __real_SysGetRandomByteFromTable(void);
u8 __wrap_SysGetRandomByteFromTable(void) {
    u8 v = __real_SysGetRandomByteFromTable();
    if (s_TraceRnd) {
        INFOF("TRACE frame %d rnd byte %d", s_TraceFrames, v);
    }
    return v;
}

u8 __real_SysGetRandomByteRange(s32 upperBound);
u8 __wrap_SysGetRandomByteRange(s32 upperBound) {
    u8 v = __real_SysGetRandomByteRange(upperBound);
    if (s_TraceRnd) {
        INFOF("TRACE frame %d rnd range %d %d", s_TraceFrames, upperBound, v);
    }
    return v;
}

u16 __real_SysRandomTwoBytes(void);
u16 __wrap_SysRandomTwoBytes(void) {
    u16 v = __real_SysRandomTwoBytes();
    if (s_TraceRnd) {
        INFOF("TRACE frame %d rnd two %d", s_TraceFrames, v);
    }
    return v;
}

void __real_SysIncSeedForRandom(void);
void __wrap_SysIncSeedForRandom(void) {
    __real_SysIncSeedForRandom();
    if (s_TraceRnd) {
        INFOF("TRACE frame %d rnd inc 0", s_TraceFrames);
    }
}

int __real_rand(void);
int __wrap_rand(void) {
    int v = __real_rand();
    s_TraceRandCalls++;
    if (s_TraceRnd) {
        INFOF("TRACE frame %d rnd rand %d", s_TraceFrames, v);
    }
    return v;
}

static void TraceOnVSync(void) {
    FieldEntity* pc;
    FieldGateway* g;
    FieldWalkmeshAccess* a;
    SVECTOR* t;
    s32 i, n;

    if (!s_Trace) {
        return;
    }
    s_TraceFrames++;
    n = s_PadBuffers[0][0] | s_PadBuffers[0][1] << 8 | s_PadBuffers[0][2] << 16 | s_PadBuffers[0][3] << 24;
    if ((u32)n != s_TracePad || g_TutorialActive != s_TraceTutorial) {
        s_TracePad = n;
        s_TraceTutorial = g_TutorialActive;
        INFOF("TRACE frame %d pad %02x %02x keys %04x tutorial %d", s_TraceFrames, s_PadBuffers[0][0],
              s_PadBuffers[0][1], (u16)~(s_PadBuffers[0][3] | s_PadBuffers[0][2] << 8), g_TutorialActive);
    }
    if (g_GameState != s_TraceState) {
        INFOF("TRACE frame %d state %d -> %d", s_TraceFrames, s_TraceState, g_GameState);
        if (s_TraceState == GAMESTATE_BATTLE) {
            s_TraceRnd = 0;
        }
        s_TraceState = g_GameState;
    }
    n = Savemap.partyID[0] | Savemap.partyID[1] << 8 | Savemap.partyID[2] << 16;
    if (n != s_TraceParty) {
        // In field 137 the battle with the Sector 8 soldiers held a turn for
        // party unit 1 while Cloud had been in slot 0 (run p2-walk62)
        INFOF("TRACE frame %d party %02x %02x %02x", s_TraceFrames, Savemap.partyID[0], Savemap.partyID[1],
              Savemap.partyID[2]);
        s_TraceParty = n;
    }
    if (g_GameState == GAMESTATE_BATTLE) {
        NativeTraceBattle(s_TraceFrames);
        NativeTraceBattleReady(s_TraceFrames);
        NativeTraceBattleEffects(s_TraceFrames);
        NativeTraceBattleModels(s_TraceFrames);
    }
    if (g_GameState == GAMESTATE_MENU && (D_80062DD4 != s_TraceMenu || g_PartyMenuSelectedMenuId != s_TraceRow)) {
        INFOF("TRACE frame %d menu %d row %d", s_TraceFrames, D_80062DD4, g_PartyMenuSelectedMenuId);
        s_TraceMenu = D_80062DD4;
        s_TraceRow = g_PartyMenuSelectedMenuId;
    }
    if (s_TraceNameMenu && (D_801D9024 != s_TraceName[0] || D_801D9744[D_801D9024 & 1].row != s_TraceName[1] ||
                            D_801D978C != s_TraceName[2])) {
        s_TraceName[0] = D_801D9024;
        s_TraceName[1] = D_801D9744[D_801D9024 & 1].row;
        s_TraceName[2] = D_801D978C;
        INFOF(
            "TRACE frame %d name side %d row %d len %d", s_TraceFrames, s_TraceName[0], s_TraceName[1], s_TraceName[2]);
    }
    if (g_GameState == GAMESTATE_WORLD &&
        (s_TraceFrames % 30 == 0 || D_800E566C != s_TraceWorld[0] || D_800E5648 != s_TraceWorld[1])) {
        VECTOR zero = {0};
        VECTOR* pos = D_8010AD40 ? (VECTOR*)(D_8010AD40 + 0x0C) : &zero;
        s_TraceWorld[0] = D_800E566C;
        s_TraceWorld[1] = D_800E5648;
        INFOF("TRACE frame %d world state %d view %d rot %d pitch %d dist %d pc %d %d %d", s_TraceFrames, D_800E566C,
              D_800E5648, D_800E560C, D_800E56D8, D_800E5614, pos->vx, pos->vy, pos->vz);
    }
    if (g_GameState == GAMESTATE_WORLD && (g_FieldState.battlesDisabled != s_TraceEncounters[0] ||
                                           D_80116280 != s_TraceEncounters[1] || D_800E55FC != s_TraceEncounters[2])) {
        s_TraceEncounters[0] = g_FieldState.battlesDisabled;
        s_TraceEncounters[1] = D_80116280;
        s_TraceEncounters[2] = D_800E55FC;
        INFOF("TRACE frame %d world encounters disabled %d switch %d active %d danger %d", s_TraceFrames,
              g_FieldState.battlesDisabled, D_80116280, D_800E55FC, D_80116284);
    }
    if (g_GameState != GAMESTATE_FIELD) {
        return;
    }
    pc = &g_FieldEntity[g_PlayerModelId];
    if (g_FieldCurrentMap != s_TraceMap) {
        INFOF("TRACE frame %d map %d -> %d keys %x", s_TraceFrames, s_TraceMap, g_FieldCurrentMap,
              g_FieldState.activeKeys);
        s_TraceMap = g_FieldCurrentMap;
        s_TraceGates = 1;
    }
    if (g_FieldState.eventCmd != s_TraceEventCmd) {
        INFOF("TRACE frame %d eventCmd %d -> %d param %d pc %d %d tri %d dir %d keys %x smode %d", s_TraceFrames,
              s_TraceEventCmd, g_FieldState.eventCmd, g_FieldState.eventCmdParam, pc->PosX >> 12, pc->PosY >> 12,
              pc->PosI, pc->MoveDir, g_FieldState.activeKeys, pc->scriptedMoveMode);
        s_TraceEventCmd = g_FieldState.eventCmd;
    }
    // The new field's data is in place once its loop runs with no command.
    if (s_TraceGates && g_FieldState.eventCmd == EVTCMD_NONE && g_FieldTriggers) {
        s_TraceGates = 0;
        // log every model and line again after this line: a reader drops those of the previous field here
        memset(s_TraceModel, 0x80, sizeof(s_TraceModel));
        memset(s_TraceLine, -1, sizeof(s_TraceLine));
        INFOF("TRACE map %d control %d", g_FieldCurrentMap, g_FieldTriggers->controlDirection);
        INFOF("TRACE camera range %d %d %d %d rail %d view %d", g_FieldTriggers->cameraRange.left,
              g_FieldTriggers->cameraRange.top, g_FieldTriggers->cameraRange.right, g_FieldTriggers->cameraRange.bottom,
              g_FieldTriggers->cameraRailMode, g_FieldTriggers->viewOffset);
        for (i = 0; i < 12; i++) {
            g = &g_FieldTriggers->gateways[i];
            if (g->fieldMapId != 0x7FFF) {
                INFOF("TRACE gateway %d to %d line %d %d %d - %d %d %d dest %d %d tri %d dir %d", i, g->fieldMapId,
                      g->pos.x1, g->pos.y1, g->pos.z1, g->pos.x2, g->pos.y2, g->pos.z2, g->destFieldPos.vx,
                      g->destFieldPos.vy, g->pcPosI, g->pcDirection);
            }
        }
        n = (*D_8009A044)->triangleCount;
        for (i = 0; i < n; i++) {
            t = &g_WalkmeshTriangles[i * 3];
            a = &g_WalkmeshAccesses[i];
            INFOF("TRACE tri %d %d %d %d %d %d %d %d %d %d z %d", i, t[0].vx, t[0].vy, t[1].vx, t[1].vy, t[2].vx,
                  t[2].vy, a->access1, a->access2, a->access3, (t[0].vz + t[1].vz + t[2].vz) / 3);
        }
    }
    // the camera scroll and the fade, when they change, at most every 5
    // frames (field 125: a scroll that jumped 1400 pixels)
    if (s_TraceFrames % 5 == 0 &&
        (s_TraceCamera[0] != g_FieldState.cameraScrollMode || s_TraceCamera[1] != g_FieldState.cameraScrollState ||
         s_TraceCamera[2] != g_CameraScrollX || s_TraceCamera[3] != g_CameraScrollY ||
         s_TraceCamera[4] != g_FieldState.fadeType || s_TraceCamera[5] != g_FieldState.fadeAdjust)) {
        s_TraceCamera[0] = g_FieldState.cameraScrollMode;
        s_TraceCamera[1] = g_FieldState.cameraScrollState;
        s_TraceCamera[2] = g_CameraScrollX;
        s_TraceCamera[3] = g_CameraScrollY;
        s_TraceCamera[4] = g_FieldState.fadeType;
        s_TraceCamera[5] = g_FieldState.fadeAdjust;
        SVECTOR target = {0};
        if (g_FieldState.cameraScrollMode >= SCRL_TO_ENTITY_INSTANT &&
            g_FieldState.cameraScrollMode <= SCRL_TO_ENTITY_SMOOTH) {
            FieldBGGetEntityScreenPos(&target);
        }
        INFOF("TRACE frame %d camera mode %d state %d on %d scroll %d %d center %d %d fade %d adjust %d start %d %d "
              "step %d/%d target %d %d",
              s_TraceFrames, g_FieldState.cameraScrollMode, g_FieldState.cameraScrollState, g_CameraScrollEnabled,
              g_CameraScrollX, g_CameraScrollY, g_CameraCenterX, g_CameraCenterY, g_FieldState.fadeType,
              g_FieldState.fadeAdjust, g_CameraScrollStartX, g_CameraScrollStartY, g_CameraScrollCurrentStep,
              g_CameraScrollNumSteps, target.vx, target.vy);
    }
    for (i = 0; i < 4; i++) {
        if (g_WindowData[i].state != s_TraceWindow[i]) {
            // num: the number display (WSPCL), 1 for the countdown clock of field 125
            INFOF("TRACE frame %d window %d state %d -> %d num %d", s_TraceFrames, i, s_TraceWindow[i],
                  g_WindowData[i].state, g_WindowData[i].numDisplayType);
            s_TraceWindow[i] = g_WindowData[i].state;
            s_TraceAskRow[i] = -1;
            if (s_TraceWindow[i] == WSTATE_TXT_DONE || s_TraceWindow[i] == WSTATE_WAIT_NEXT_WINDOW) {
                // the field's text code: a byte below 0x5F is the character
                // 0x20 above it, 0xE7 starts a row (shown as |)
                char text[257];
                s32 j, n = g_WindowData[i].stringByteLength;

                if (n < 0) {
                    n = 0;
                }
                if (n > 256) {
                    n = 256;
                }
                for (j = 0; j < n; j++) {
                    u8 c = g_WindowString[i][j];

                    if (c < 0x5F) {
                        text[j] = c + 0x20;
                    } else if (c == 0xE7) {
                        text[j] = '|';
                    } else {
                        text[j] = '?';
                    }
                }
                text[n] = 0;
                INFOF("TRACE frame %d window %d text %s", s_TraceFrames, i, text);
            }
        }
        if (g_WindowData[i].state == WSTATE_TXT_DONE && g_WindowData[i].pointerEnabled &&
            (g_WindowData[i].pointerY - 6) / 16 != s_TraceAskRow[i]) {
            s_TraceAskRow[i] = (g_WindowData[i].pointerY - 6) / 16;
            INFOF("TRACE frame %d window %d choice row %d", s_TraceFrames, i, s_TraceAskRow[i]);
        }
    }
    if (s_TraceFrames % 5 == 0) {
        INFOF("TRACE frame %d pc %d %d %d tri %d dir %d lock %d smode %d arg %d", s_TraceFrames, pc->PosX >> 12,
              pc->PosY >> 12, pc->PosZ >> 12, pc->PosI, pc->Dir, g_FieldState.characterLock, pc->scriptedMoveMode,
              pc->ActionArg);
        // the other models, each when its position or talk flag changes
        n = g_FieldState.modelCount < 32 ? g_FieldState.modelCount : 32;
        for (i = 0; i < n; i++) {
            FieldEntity* m = &g_FieldEntity[i];
            if (i == g_PlayerModelId || (s_TraceModel[i][0] == m->PosX >> 12 && s_TraceModel[i][1] == m->PosY >> 12 &&
                                         s_TraceModel[i][2] == m->TalkOff)) {
                continue;
            }
            s_TraceModel[i][0] = m->PosX >> 12;
            s_TraceModel[i][1] = m->PosY >> 12;
            s_TraceModel[i][2] = m->TalkOff;
            INFOF("TRACE frame %d model %d %d %d %d talkoff %d talk %d solid %d visible %d", s_TraceFrames, i,
                  m->PosX >> 12, m->PosY >> 12, m->PosZ >> 12, m->TalkOff, m->TalkRange, pc->SolidRange, m->visible);
        }
        // the field lines (a talk or a push on one runs its script: the elevator in field 121)
        for (i = 0; i < 32; i++) {
            FieldLine* l = &g_FieldLines[i];
            if (s_TraceLine[i] == l->isActive || (s_TraceLine[i] == -1 && !l->isActive)) {
                continue;
            }
            s_TraceLine[i] = l->isActive;
            INFOF("TRACE frame %d line %d %d %d %d - %d %d %d active %d", s_TraceFrames, i, l->pos.x1, l->pos.y1,
                  l->pos.z1, l->pos.x2, l->pos.y2, l->pos.z2, l->isActive);
        }
    }
}

// FF7_TRACE=2: the first three runs of each field script instruction in a
// map, with the entity, the script offset and ten bytes from there. Called by
// the opcode loops in field_event.c before each opcode.
void NativeDriveOnVSync(void);     // drive.c
void NativeIntroShotOnVSync(void); // bgshot.c

// FF7_TRACE: GameMain calls this when it shows the game over screen
// (src/main/110B8.c). The field sets and clears the command between two
// VSyncs, so the trace on VSync never sees it.
void NativeTraceGameOver(void) {
    if (s_Trace) {
        INFOF("TRACE frame %d game over", s_TraceFrames);
    }
}

// FF7_TRACE: the world calls this each time it takes or gives back the
// player's control (func_800A2108, src/world/world.c). Control comes back
// only for the reason that took it last, or after reason 6.
void NativeTraceWorldControl(s32 enable, s32 reason, s32 last, s32 state) {
    if (s_Trace) {
        INFOF("TRACE frame %d world control %s reason %d last %d state %d", s_TraceFrames, enable ? "on" : "off",
              reason, last, state);
    }
}

// FF7_TRACE: the world script's control opcode (0x307) names the actor
// whose script runs it and the script word after the opcode.
void NativeTraceWorldScriptControl(s32 actorType, s32 scriptIdx) {
    // FF7_WORLD_SCRIPT_DUMP=<file>: the world script block as loaded from the
    // TXZ (0x7000 bytes at 0x800D05EC: the function table, then the words).
    static s32 dumped;
    if (!dumped && getenv("FF7_WORLD_SCRIPT_DUMP")) {
        FILE* f = fopen(getenv("FF7_WORLD_SCRIPT_DUMP"), "wb");
        dumped = 1;
        if (f) {
            fwrite((void*)(long)0x800D05EC, 1, 0x7000, f);
            fclose(f);
        }
    }
    if (s_Trace) {
        INFOF("TRACE frame %d world script control actor %d word 0x%X", s_TraceFrames, actorType, scriptIdx);
    }
}

// FF7_TRACE: HandleKawaiDataInModel (src/field/field_camera.c) calls this for
// each drawn model. It logs, once per map and entity, an animation id that is
// past the model's animation count: FieldModelAnimCalcMtrxs then reads its
// animation record from past the model's table.
void NativeTraceFieldAnim(s32 entity, s32 animId, s32 count) {
    static s32 map = -1;
    static u8 logged[256];

    if (!s_Trace || animId < count) {
        return;
    }
    if (map != g_FieldCurrentMap) {
        map = g_FieldCurrentMap;
        memset(logged, 0, sizeof(logged));
    }
    if (entity >= 0 && entity < 256 && !logged[entity]) {
        logged[entity] = 1;
        INFOF("TRACE frame %d field anim entity %d id %d of %d", s_TraceFrames, entity, animId, count);
    }
}

// FF7_TRACE: HandleNameMenu calls this around NAMEMENU_Main (src/main/1F6B4.c).
// The cursor variables are bound to the overlay's PS1 addresses, which other
// menu overlays use for their own data, so they are read only in between.
void NativeTraceNameMenu(s32 on) {
    s_TraceNameMenu = on;
    s_TraceName[0] = s_TraceName[1] = s_TraceName[2] = -1;
    if (s_Trace) {
        INFOF("TRACE frame %d name %s", s_TraceFrames, on ? "open" : "shut");
    }
}

static u8 s_TraceOpRuns[0x10000];
static s32 s_TraceOpMap = -1;
void NativeTraceOp(void) {
    u8* code;
    s32 pc;

    if (s_Trace < 2) {
        return;
    }
    if (g_FieldCurrentMap != s_TraceOpMap) {
        memset(s_TraceOpRuns, 0, sizeof(s_TraceOpRuns));
        s_TraceOpMap = g_FieldCurrentMap;
    }
    pc = g_FieldScriptPC[g_CurrentEntity];
    if (s_TraceOpRuns[pc] >= 3) {
        return;
    }
    s_TraceOpRuns[pc]++;
    code = (u8*)g_FieldScripts + pc;
    INFOF("TRACE frame %d op entity %d pc %04x: %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x", s_TraceFrames,
          g_CurrentEntity, pc, code[0], code[1], code[2], code[3], code[4], code[5], code[6], code[7], code[8],
          code[9]);
}

// FF7_TRACE=2: what a replay of the field scripts needs besides the DAT.
// FieldEventInit calls NativeTraceFieldInit first: the map, the random table
// position (OpcodeFuncRandm), the field debug switches, the eight key words
// of g_FieldState (the KEY opcodes of an init script read the last field's),
// and the save map in rows of 256 bytes. FieldMainLoop calls
// NativeTraceFieldTick once a tick, after FieldButtonsUpdate: the tick since
// the last init, the keys it read, and the clocks the main loop advances.
extern u8 g_RandomTableIndex;
extern u8 g_RandomTableStep;
static s32 s_TraceTicks;
void NativeTraceFieldInit(void) {
    FieldState* f = &g_FieldState;
    u8* save = (u8*)&Savemap;
    char hex[2 * 256 + 1];
    s32 at, i, n;

    s_TraceTicks = 0;
    if (s_Trace < 2) {
        return;
    }
    INFOF("TRACE frame %d field init map %d random %d %d debug %d %d %d %d keys %x %x %x %x %x %x %x %x", s_TraceFrames,
          g_FieldCurrentMap, g_RandomTableIndex, g_RandomTableStep, D_80099FFC, D_80070788, D_80071E24, g_DebugLevel,
          f->activeKeysRaw, f->activeKeysPrevRaw, f->pressedKeysRaw, f->releasedKeysRaw, f->activeKeys,
          f->activeKeysPrev, f->pressedKeys, f->releasedKeys);
    for (at = 0; at < (s32)sizeof(Savemap); at += 256) {
        n = (s32)sizeof(Savemap) - at < 256 ? (s32)sizeof(Savemap) - at : 256;
        for (i = 0; i < n; i++) {
            sprintf(hex + i * 2, "%02x", save[at + i]);
        }
        INFOF("TRACE frame %d field save %04x %s", s_TraceFrames, at, hex);
    }
    // g_MenuColors (main's window colours) as the map starts: SWCOL, the
    // title and the menus set them, and no map start resets them.
    for (i = 0; i < NUM_MENU_COLOR; i++) {
        sprintf(hex + i * 2, "%02x", g_MenuColors[i]);
    }
    INFOF("TRACE frame %d menucolors %s", s_TraceFrames, hex);
}

// FF7_TRACE_FX=<first>-<last>, off by default: at the start of each field
// tick while g_FieldCurrentMap is in the range, the state the tick before
// left in the rain and the point light. One `fx rain` line (g_RainForce and
// the rain bit of memory_bank_5[0x83]) and one `fx drop` line for each drop
// of g_FieldRain that renders (its timer, seed, base depth and two points),
// each with an `fx line` line: the screen ends of its LINE_F2 in the buffer
// the tick before drew.
// For each model entry whose D_8009A048 entry is not -1 (a point light runs on
// it): one `fx light` line with the 20 bytes of g_FieldKawaiParams.params
// that KawaiAnimatedPointLight wrote (position, range, colour, back colour)
// and, per part, one `fx pkt` line per packet of the buffer the tick before
// drew (g_FieldPrimitiveBufferIndex): the address word of its tag, its
// length and the colour of each corner.
static s32 s_TraceFxFirst = -1;
static s32 s_TraceFxLast = -1;
extern s8 D_8009A048[16];              // stubs_field.c
extern s16 g_FieldRain[64 * 0x18 / 2]; // stubs_field.c, struct FieldRain[64]
extern u8 g_FieldKawaiParams[0x3E0];   // field_kawai_char_model.c, FieldKawaiWork
static void TraceFxPackets(FieldModelPart* part, s32 buffer) {
    static const s32 kinds[8][3] = {
        // size, corners with a colour each, the stride from one colour to the next
        {sizeof(POLY_GT4), 4, 12}, {sizeof(POLY_GT3), 3, 12}, {sizeof(POLY_FT4), 1, 0}, {sizeof(POLY_FT3), 1, 0},
        {sizeof(POLY_F3), 1, 0},   {sizeof(POLY_F4), 1, 0},   {sizeof(POLY_G3), 3, 8},  {sizeof(POLY_G4), 4, 8},
    };
    const u8* counts = &part->polyGT4Count;
    u8* packet = part->packets + (buffer ? part->packetBufferSize : 0);
    char line[256];
    s32 k, i, c, n;

    for (k = 0; k < 8; k++) {
        for (i = 0; i < counts[k]; i++, packet += kinds[k][0]) {
            P_TAG* tag = (P_TAG*)packet;
            u8* rgb = &tag->r0;
            n = snprintf(
                line, sizeof(line), "kind %d n %d addr %d len %d rgb", k, i, getaddr(tag) != 0, (s32)getlen(tag));
            for (c = 0; c < kinds[k][1]; c++) {
                n += snprintf(line + n, sizeof(line) - n, " %d,%d,%d", rgb[0], rgb[1], rgb[2]);
                rgb += kinds[k][2];
            }
            INFOF("TRACE fx pkt %s", line);
        }
    }
}
static void TraceFxLine(void) {
    FieldModelEntry* entry;
    FieldModelPart* parts;
    s16* d;
    s32 i, j;
    char hex[64];

    if (s_TraceFxFirst < 0 || g_FieldCurrentMap < s_TraceFxFirst || g_FieldCurrentMap > s_TraceFxLast) {
        return;
    }
    INFOF("TRACE fx rain map %d tick %d force %d bit %d", g_FieldCurrentMap, s_TraceTicks, g_RainForce,
          (Savemap.memory_bank_5[0x83] & 0x80) != 0);
    for (i = 0; i < 64; i++) {
        d = &g_FieldRain[i * 12];
        if (d[11] == 1) {
            LINE_F2* line = &g_FieldRenderData[(D_80075DEC & 1) ^ 1].rain[i];
            INFOF("TRACE fx drop %d wait %d seed %d z %d p1 %d %d %d p2 %d %d %d", i, d[8], d[9], d[10], d[0], d[1],
                  d[2], d[4], d[5], d[6]);
            INFOF("TRACE fx line %d %d %d %d linked %d", line->x0, line->y0, line->x1, line->y1, getaddr(line) != 0);
        }
    }
    if (!D_8007E770 || !g_FieldModelData) {
        return;
    }
    // KawaiExecute indexes D_8009A048 by the model entry, not the entity.
    for (i = 0; i < g_FieldModelData->modelCount && i < 16; i++) {
        if (D_8009A048[i] == -1) {
            continue;
        }
        entry = &g_FieldModelData->modelEntries[i];
        for (j = 0; j < 20; j++) {
            snprintf(hex + j * 2, 3, "%02x", g_FieldKawaiParams[j]);
        }
        INFOF("TRACE fx light model %d state %d type %d buf %d params %s", i, D_8009A048[i], entry->kawaiType,
              g_FieldPrimitiveBufferIndex, hex);
        parts = (FieldModelPart*)(entry->modelData + entry->partsOffset);
        for (j = 0; j < entry->partCount; j++) {
            INFOF("TRACE fx part %d flags %d", j, parts[j].flags);
            TraceFxPackets(&parts[j], g_FieldPrimitiveBufferIndex);
        }
    }
}

void NativeTraceFieldTick(void) {
    extern void NativeBgShotFull(void); // bgshot.c
    NativeBgShotFull();
    TraceFxLine();
    if (s_Trace >= 2) {
        INFOF("TRACE frame %d tick %d raw %x keys %x time %u countdown %u", s_TraceFrames, s_TraceTicks,
              g_FieldState.activeKeysRaw, g_FieldState.activeKeys, Savemap.time, Savemap.countdown_timer_seconds);
    }
    s_TraceTicks++;
}

// FF7_TRACE_VSYNC=<first>-<last>, off by default: one line per VSync while
// g_FieldCurrentMap is in the range, before the game's VSync callback runs:
// the VSync count, the field ticks since the last init, the buffer index
// D_80075DEC (which SysBgFadeRender flips), the callback mode D_80095DD4 and
// D_80071A58, the fade, the event command, and the clocks the callback then
// advances (Savemap.time and game_timer_fraction) with the two flags that
// stop them (D_80062D98, g_SavemapBusy).
extern s8 D_80071A58; // field_main.c: the mode of SysFadeBgUpdate
static s32 s_TraceVSyncFirst = -1;
static s32 s_TraceVSyncLast = -1;
static s32 s_TraceVSyncCount;
static void TraceVSyncLine(void) {
    if (s_TraceVSyncFirst < 0) {
        return;
    }
    s_TraceVSyncCount++;
    if (g_FieldCurrentMap < s_TraceVSyncFirst || g_FieldCurrentMap > s_TraceVSyncLast) {
        return;
    }
    INFOF("TRACE vsync %d map %d state %d tick %d buf %d rb %d mode %d bg %d fade %d adj %d cmd %d time %u frac %u "
          "stop %d %d",
          s_TraceVSyncCount, g_FieldCurrentMap, g_GameState, s_TraceTicks, D_80075DEC, g_FieldState.renderBuffer,
          D_80095DD4, D_80071A58, g_FieldState.fadeType, g_FieldState.fadeAdjust, g_FieldState.eventCmd, Savemap.time,
          Savemap.game_timer_fraction, D_80062D98, g_SavemapBusy);
}

// A mark between the VSync lines: GameMain's field loop calls
// NativeInsertDisc at its head, before InitFieldFromSavemap.
static void TraceVSyncMark(const char* what) {
    if (s_TraceVSyncFirst >= 0) {
        INFOF("TRACE vsync mark %s after vsync %d", what, s_TraceVSyncCount);
    }
}

static void PublishPadsAfterVSyncCb(void) {
    if (s_PrevVSyncCb) {
        s_PrevVSyncCb();
    }
    Psyz_PadsGet(0, (char*)s_PadBuffers[0], 4);
    Psyz_PadsGet(1, (char*)s_PadBuffers[1], 4);
    BootBattleOnVSync();
    BootEventOnVSync();
    BootMapsOnVSync();
    TraceOnVSync();
    NativeDriveOnVSync();
    NativeIntroShotOnVSync();
    TraceVSyncLine();
}

int main(int argc, char* argv[]) {
    const char* bootBattle = getenv("FF7_BOOT_BATTLE");
    const char* bootEvent = getenv("FF7_BOOT_EVENT");

    setvbuf(stdout, NULL, _IONBF, 0);
    if (bootBattle && *bootBattle) {
        s_BootBattleScene = atoi(bootBattle);
    }
    if (bootEvent && *bootEvent) {
        char* end;
        s_BootEventCmd = strtol(bootEvent, &end, 0);
        s_BootEventParam = *end == ':' ? strtol(end + 1, &end, 0) : 0;
        s_BootEventGame = *end == ':' ? strtol(end + 1, NULL, 0) : 0;
    }
    if (getenv("FF7_BOOT_MAPS") && *getenv("FF7_BOOT_MAPS")) {
        char* end;
        s_BootMapNext = strtol(getenv("FF7_BOOT_MAPS"), &end, 0);
        s_BootMapLast = *end == '-' ? strtol(end + 1, &end, 0) : s_BootMapNext;
        if (*end == ':') {
            s_BootMapEvery = strtol(end + 1, NULL, 0) * 60;
        }
        // the first change comes after the boot delay
        s_BootMapFrames = s_BootMapEvery - BOOT_BATTLE_DELAY;
    }
    if (getenv("FF7_BOOT_MAPS_PARTY") && *getenv("FF7_BOOT_MAPS_PARTY")) {
        char* p = getenv("FF7_BOOT_MAPS_PARTY");
        s32 i;
        for (i = 0; i < 3 && *p; i++) {
            char* end;
            s_BootMapParty[i] = strtol(p, &end, 0) & 0xFF;
            p = *end == ',' ? end + 1 : "";
        }
        for (; i < 3; i++) {
            s_BootMapParty[i] = 0xFF;
        }
    }
    if (getenv("FF7_BOOT_MAPS_SET")) {
        char* p = getenv("FF7_BOOT_MAPS_SET");
        while (*p && s_BootMapSetCount < 16) {
            char* end;
            long at = strtol(p, &end, 0);
            if (end == p || *end != '=') {
                break;
            }
            p = end + 1;
            long to = strtol(p, &end, 0);
            if (end == p) {
                break;
            }
            if (at >= 0 && at < (long)sizeof(Savemap)) {
                s_BootMapSetAt[s_BootMapSetCount] = at;
                s_BootMapSetTo[s_BootMapSetCount] = to;
                s_BootMapSetCount++;
            }
            p = *end == ',' ? end + 1 : end;
        }
    }
    if (getenv("FF7_BOOT_MAPS_DISC")) {
        char* p = getenv("FF7_BOOT_MAPS_DISC");
        while (*p) {
            char* end;
            long id = strtol(p, &end, 0);
            long disc;
            if (end == p || *end != '=') {
                break;
            }
            p = end + 1;
            disc = strtol(p, &end, 0);
            if (end == p) {
                break;
            }
            if (id >= 0 && id < 1024 && disc >= 1 && disc <= 3) {
                s_BootMapDisc[id] = (u8)disc;
            }
            p = *end == ',' ? end + 1 : end;
        }
    }
    if (getenv("FF7_BOOT_MAPS_SKIP")) {
        char* p = getenv("FF7_BOOT_MAPS_SKIP");
        while (*p) {
            char* end;
            long id = strtol(p, &end, 0);
            if (end == p) {
                break;
            }
            if (id >= 0 && id < 1024) {
                s_BootMapSkip[id] = 1;
            }
            p = *end == ',' ? end + 1 : end;
        }
    }
    // FF7_TRACE=1: the state trace; FF7_TRACE=2 adds the field script instructions
    if (getenv("FF7_TRACE_VSYNC") && *getenv("FF7_TRACE_VSYNC")) {
        char* end;
        s_TraceVSyncFirst = strtol(getenv("FF7_TRACE_VSYNC"), &end, 0);
        s_TraceVSyncLast = *end == '-' ? strtol(end + 1, NULL, 0) : s_TraceVSyncFirst;
    }
    if (getenv("FF7_TRACE_FX") && *getenv("FF7_TRACE_FX")) {
        char* end;
        s_TraceFxFirst = strtol(getenv("FF7_TRACE_FX"), &end, 0);
        s_TraceFxLast = *end == '-' ? strtol(end + 1, NULL, 0) : s_TraceFxFirst;
    }
    if (getenv("FF7_TRACE")) {
        s_Trace = atoi(getenv("FF7_TRACE")) > 1 ? 2 : 1;
    }
    Psyz_DebugServer(8081);
    s_PrevVSyncCb = Psyz_SetVSyncCb(PublishPadsAfterVSyncCb);
    ReservePsxRam();
    if (getenv("FF7_DISC")) {
        s_Disc = atoi(getenv("FF7_DISC"));
    }
    if (OpenDisc(s_Disc) < 0) {
        return 1;
    }
    if (Psyz_AudioInit() < 0) {
        ERRORF("failed to open the audio device");
    }
    GameMain();
    return 0;
}
