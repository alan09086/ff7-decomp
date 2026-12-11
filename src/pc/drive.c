// Aids for the traced native drive (tools/native/native-walk.py). Each one
// runs only when its environment variable is set.
#include <game.h>
#include "../battle/battle.h"
#include "../field/field_private.h"
#include <libcd.h>
#include <stdlib.h>

void func_800A4350(s16 actorId, s16 cmdIndex, s16 attackIndex, u16 targetMask); // battle.c

extern volatile s16 g_GameState; // stubs.c

void NativeInsertDisc(s32 diskNo); // main.c
s32 NativeMovieSkip(void);         // movie_native.c
void NativeMovieHold(s32 on);      // movie_native.c
void SysMovieAbortPlay(void);      // main/34F3C.c
extern s32 D_80071A64;             // current disc
extern u32 D_80071A60;             // current CD operation
extern u32 D_8009A1F4[];           // current disc's movie table, five words per row
extern u32 D_8006E110;             // next frame of an in-memory movie
extern u8 D_800F7DE4;              // battle1.c: every model ready and no effect

extern void (*g_BattleEffectCallbacks[100])(void); // battle1.c: the 0x64 effect queue
extern CdlLOC D_80071A68;                          // cd.c: the read chain's sector
extern size_t D_80071A6C;                          // cd.c: the read chain's sector count

// FF7_BOOT_MOVIE=<id> plays one movie from FF7_DISC in the field. The game
// switches a new game back to disc 1, so this selects the requested disc after
// the field is ready and restores the original disc when the movie ends.
// The field loop calls this before its event update. The first call lets that
// update run; after that, wait for any script movie and event command to end.
// While the drive owns its command, suspend script updates so PMVIE and MOVIE
// cannot consume its completion states. The game's movie code still runs.
// FF7_BOOT_MOVIE_FAST=1 holds the field script's movie lock (opcode MVLCK)
// from the first call, so the opening movie of NEW GAME ends at once and the
// drive's movie starts about two minutes sooner. The opening is disc 1 id 53
// and has its own run.
s32 NativeDriveMovie(void) {
    enum { INIT, WAIT_FIELD, LOAD, PLAY, DONE };
    static const s32 counts[] = {54, 61, 30};
    static s32 state = INIT;
    static s32 movie;
    static s32 disc;
    static s32 previousDisc;
    static s32 previousLock;
    static s32 previousMovieCamera;
    static s32 mode;
    static s32 frames;
    static s32 playing;
    static u32 lastFrame;
    static u32 decoded;
    const char* value;
    char* end;
    long number;

    if (state == INIT) {
        value = getenv("FF7_BOOT_MOVIE");
        if (!value || !*value) {
            state = DONE;
            return 0;
        }
        number = strtol(value, &end, 10);
        if (*end || number < 0 || number > 60) {
            INFOF("FF7_BOOT_MOVIE: invalid movie id '%s'", value);
            state = DONE;
            return 0;
        }
        movie = number;
        value = getenv("FF7_DISC");
        disc = value && *value ? atoi(value) : 1;
        if (disc < 1 || disc > 3 || movie >= counts[disc - 1]) {
            INFOF("FF7_BOOT_MOVIE: movie %d is not in disc %d's table", movie, disc);
            state = DONE;
            return 0;
        }
        if (NativeMovieSkip()) {
            INFOF("FF7_BOOT_MOVIE: movies are skipped; set FF7_MOVIE_SKIP=0");
            state = DONE;
            return 0;
        }
        state = WAIT_FIELD;
        value = getenv("FF7_BOOT_MOVIE_FAST");
        if (value && atoi(value) > 0) {
            NativeMovieHold(1); // MVLCK keeps the lock until the drive's movie
            g_MovieLock = 1;
            INFOF("FF7_BOOT_MOVIE: the field's own movies end at once (FF7_BOOT_MOVIE_FAST)");
        }
        return 0;
    }
    if (state == DONE) {
        return 0;
    }
    if (state == WAIT_FIELD) {
        if (g_FieldState.eventCmd != EVTCMD_NONE || g_FieldMoviePlayed || g_FieldMovieJustStarted) {
            return 0;
        }
        if (g_IsFieldLoading) {
            StopFieldMapPreload();
        }
        if (D_80071A60) {
            return 0;
        }
        previousDisc = D_80071A64;
        NativeInsertDisc(disc);
        if (D_80071A64 != disc) {
            INFOF("FF7_BOOT_MOVIE: could not select disc %d", disc);
            state = DONE;
            return 0;
        }
        frames = D_8009A1F4[movie * 5 + 4] & 0xFFFF;
        mode = D_8009A1F4[movie * 5 + 4] >> 16;
        if (!frames || (mode != 0 && mode != 2 && mode != 3)) {
            INFOF(
                "FF7_BOOT_MOVIE: movie %d on disc %d is not playable (mode %d, frames %d)", movie, disc, mode, frames);
            NativeInsertDisc(previousDisc);
            state = DONE;
            return 0;
        }
        previousLock = g_MovieLock;
        previousMovieCamera = g_FieldState.movieCamDisabled;
        if (mode != 0) {
            // Memory movies have no movie camera to assign in this field.
            g_FieldState.movieCamDisabled = 1;
        }
        NativeMovieHold(0);
        g_MovieLock = 0;
        g_FieldState.eventCmd = EVTCMD_LOAD_MOVIE;
        g_FieldState.eventCmdParam = movie;
        g_FieldState.movieCommandState = MOVCMD_IDLE;
        INFOF("FF7_BOOT_MOVIE: loading movie %d on disc %d (mode %d, %d frames)", movie, disc, mode, frames);
        state = LOAD;
        return 1;
    }
    if (state == LOAD) {
        if (g_FieldState.movieCommandState == MOVCMD_DONE) {
            g_FieldState.eventCmd = EVTCMD_PLAY_MOVIE;
            g_FieldState.movieCommandState = MOVCMD_IDLE;
            state = PLAY;
        }
        return 1;
    }
    if (g_FieldState.movieCommandState == MOVCMD_ACTIVE && !playing) {
        playing = 1;
        lastFrame = D_8006E110;
        decoded = 1; // func_800354CC decoded the first in-memory frame
        INFOF("FF7_BOOT_MOVIE: playback starts movie %d on disc %d (mode %d)", movie, disc, mode);
    } else if (playing && mode != 0 && D_8006E110 != lastFrame) {
        if (D_8006E110 < lastFrame) {
            decoded += frames + 1 - lastFrame + D_8006E110;
            if (mode == 2) {
                // Mode 2 loops forever in the game. End the test after one loop.
                SysMovieAbortPlay();
            }
        } else {
            decoded += D_8006E110 - lastFrame;
        }
        lastFrame = D_8006E110;
    }
    if (g_FieldState.movieCommandState == MOVCMD_DONE) {
        INFOF("FF7_BOOT_MOVIE: playback stops movie %d on disc %d (mode %d, %u memory frames)", movie, disc, mode,
              mode == 0 ? 0 : decoded);
        g_FieldState.eventCmd = EVTCMD_NONE;
        g_FieldState.movieCommandState = MOVCMD_IDLE;
        g_MovieLock = previousLock;
        g_FieldState.movieCamDisabled = previousMovieCamera;
        NativeInsertDisc(previousDisc);
        state = DONE;
    }
    return 1;
}

// FF7_HOLD_TIMER=1 stops a countdown at the value its script set. The walker
// finds its way back through a field more slowly than a player: on the
// reactor escape it spent 8 of the 10 minutes in field 123, and the countdown
// ended the drive in GAME OVER (2026-10-28). A timer that counts up, or a
// countdown set again higher, follows the script.
static void NativeDriveHoldTimer(void) {
    static s32 hold = -1;
    static u32 held;
    u32 seconds;

    if (hold < 0) {
        hold = getenv("FF7_HOLD_TIMER") && atoi(getenv("FF7_HOLD_TIMER")) > 0;
    }
    if (!hold) {
        return;
    }
    seconds = Savemap.countdown_timer_seconds;
    if (seconds == 0 || seconds > held) {
        held = seconds;
    } else if (seconds < held) {
        Savemap.countdown_timer_seconds = held;
    }
}

// FF7_WORLD_ENCOUNTERS=1 lets the world map's random battles start in a
// drive that reached the world map by FF7_BOOT_EVENT. The world checks for a
// random battle only while the field's BTLON switch is off and the world
// script's switch is on (world.c func_800B832C). The opening field (116)
// turns random battles off, and the world keeps that switch: a jump from it
// met no battle in 7 minutes of walking (2026-10-28). The world calls this
// before its check.
void NativeDriveWorldEncounters(void) {
    static s32 on = -1;
    extern s32 D_80116280; // world.h

    if (on < 0) {
        on = getenv("FF7_WORLD_ENCOUNTERS") && atoi(getenv("FF7_WORLD_ENCOUNTERS")) > 0;
    }
    if (on) {
        g_FieldState.battlesDisabled = 0;
        D_80116280 = 1;
    }
}

// FF7_WORLD_VEHICLE=<model id> starts the first world entry as a saved-world
// entry. The world script creates the actor and func_800B76A8 boards it.
// The positions are triangle interiors in WM0.MAP near the Midgar exit.
static s32 s_WorldVehicle;

void NativeDriveWorldVehicle(s32* exitAction, s32* fieldId) {
    static s32 used;
    const char* value;
    char* end;
    long model;
    u32 x;
    u32 z;
    u32 slot;
    u32* actors;
    u32 sum;
    s32 i;

    if (used) {
        return;
    }
    used = 1;
    value = getenv("FF7_WORLD_VEHICLE");
    if (!value || !*value) {
        return;
    }
    model = strtol(value, &end, 0);
    if (*end || (model != 3 && model != 5 && model != 6 && model != 13 && model != 19)) {
        INFOF("FF7_WORLD_VEHICLE: invalid model id '%s'", value);
        return;
    }

    // func_800B717C selects set 0 below 1000, and set 1 or 2 at 1000.
    // Set 0 has the Buggy and Tiny Bronco; sets 1 and 2 have the other three.
    *(u16*)Savemap.memory_bank_1 = model == 5 || model == 6 ? 0 : 1000;
    // World script 0 tests these bits when it creates vehicle actors.
    Savemap.memory_bank_1[0x7F] &= ~0x15; // Buggy, Tiny Bronco, Highwind
    Savemap.memory_bank_1[0x7E] &= ~0x7F; // chocobo ownership and colour
    Savemap.memory_bank_4[0x50] &= ~0x08; // alternate submarine
    Savemap.memory_bank_4[0x52] &= ~0x04; // submarine
    // Cloud's init script (model 0, function 0) shows the first-visit world
    // map tutorial while this bit is clear: control off, the window, control
    // on. With a vehicle boarded it never reached the control-on step, and
    // no vehicle took the pad. In the game the tutorial runs on foot, before
    // any vehicle.
    Savemap.memory_bank_4[0x85] |= 0x08;
    x = 185636;
    z = 123325;
    switch (model) {
    case 3:
        Savemap.memory_bank_1[0x7F] |= 0x10;
        x = 178812; // terrain 0, where the Highwind can land
        z = 123807;
        slot = 3;
        break;
    case 5:
        Savemap.memory_bank_1[0x7F] |= 0x04;
        x = 184384; // terrain 5, shallow water for the Tiny Bronco
        z = 137120;
        slot = 2;
        break;
    case 6:
        Savemap.memory_bank_1[0x7F] |= 0x01;
        Savemap.memory_bank_4[0x85] |= 0x20; // Buggy init script: its introduction already ran
        slot = 3;
        break;
    case 13:
        Savemap.memory_bank_4[0x52] |= 0x04;
        x = 174376; // terrain 3 on both maps, for diving and surfacing
        z = 135416;
        slot = 4;
        break;
    default: // 19, a normal coloured chocobo
        Savemap.memory_bank_1[0x7E] |= 0x04;
        slot = 2;
        break;
    }

    // WmRestoreEntityPosAndDirFromSavemap reads six 8-byte actor records.
    // The first is Cloud; D_800C6748 assigns each vehicle its own slot.
    actors = (u32*)&Savemap.memory_bank_4[0xB8];
    actors[0] = x;
    actors[1] = z;
    actors[slot * 2] = x | ((u32)model << 19);
    actors[slot * 2 + 1] = z;
    *(u16*)&Savemap.memory_bank_4[0xF8] = 0; // WmReadSavemap: camera view, mode and rotation
    Savemap.memory_bank_4[0xFD] = model;     // func_800B76A8: actor to board
    Savemap.memory_bank_4[0xFE] = 0;         // func_800B7218: surface world map
    // WmReadSavemap checks the sum of bank 4 bytes 0x80 through 0xFF.
    sum = 0;
    for (i = 0x80; i < 0xFF; i++) {
        sum += Savemap.memory_bank_4[i];
    }
    Savemap.memory_bank_4[0xFF] = -sum;
    *exitAction = 1; // WORLD_Main selects the saved-map path and boards the actor.
    *fieldId = 0;
    s_WorldVehicle = model;
    INFOF("FF7_WORLD_VEHICLE: model %ld at %u %u, progress %u", model, x, z, *(u16*)Savemap.memory_bank_1);
}

void NativeDriveWorldVehicleCheck(s32 actual, s32 map) {
    if (s_WorldVehicle) {
        if (actual != s_WorldVehicle) {
            WARNF("FF7_WORLD_VEHICLE: expected model %d, got %d on map %d", s_WorldVehicle, actual, map);
        } else {
            INFOF("FF7_WORLD_VEHICLE: boarded model %d on map %d", actual, map);
        }
        s_WorldVehicle = 0;
    }
}

// FF7_BOOT_ACTIONS=<action>[,...] queues one action at a time through the
// menu's own queue (func_800A4350): tools/native/native-effects.sh runs MAGIC
// files this way that the walker never reaches. An action is
//
//     <command>:<attack>[=[<effect command>.]<effect>][@<actor>][/<targets>]
//
// Command 2 is Magic, 3 Summon, 13 Enemy Skill, 20 Limit, 32 Enemy attack
// (battle_private.h); numbers take a 0x prefix for hex. The actor is party
// member 0 unless @ names another (4 to 9 are the enemies). The targets
// default to every enemy present for a party actor, to the party for an
// enemy, and to the party for a limit whose record starts on the party row.
// For command 20 the attack can be s<slot>, the actor's limit in that slot of
// the limit table (0 to 11, 3 a level); an empty slot is skipped. For command
// 32 an attack of -1 takes the actor's first attack in the scene that has an
// effect (an enemy must own the attack it uses).
//
// =<effect> gives the action another effect id when it starts
// (NativeDriveActionStarts, called by BattleQueue1InitPlayAnim), and
// <effect command>. another effect table: 32:-1=4.12@4 makes an enemy run
// item effect 12 (ECHOES.BIN). The effect table and the overlay file follow
// the effect id, while the attack's own record still decides damage,
// targets and the camera. The id holds for that actor until the next action
// is queued.
//
// The next action is queued 10 s (FF7_BOOT_ACTION_SECONDS) after the last
// one started, or 60 s after it was queued if it never did. While actions are
// left, the party's MP stays at 999 and a living enemy's HP and maximum HP at
// 1,000,000, above any blow (9,999 a hit), so the battle lasts. Death still
// ends it. The log names each action it queues and each action that starts.
static s32 s_ActionsOn = -1;
static s32 s_ForceActor = -1;
static s32 s_ForceCommand = -1;
static s32 s_ForceEffect = -1;
static s32 s_WaitActor = -1;

// the actor's attack id of command 32 for an attack of -1
static s32 NativeDriveOwnAttack(s32 actor) {
    s32 fallback = -1;
    s32 i;
    s32 k;

    if (actor >= START_ENEMY) {
        SceneEnemy* enemy = &g_BattleSceneContext.enemy[g_BattleState.combatant[actor].actorId];

        for (i = 0; i < LEN(enemy->attackID); i++) {
            if (enemy->attackID[i] == 0xFFFF) {
                continue;
            }
            for (k = 0; k < LEN(g_BattleSceneContext.attackIDs); k++) {
                if (g_BattleSceneContext.attackIDs[k] == enemy->attackID[i]) {
                    break;
                }
            }
            if (k < LEN(g_BattleSceneContext.attackIDs) && g_BattleSceneContext.attacks[k].attackEffectID != 0xFF) {
                return enemy->attackID[i];
            }
            if (fallback < 0) {
                fallback = enemy->attackID[i];
            }
        }
        return fallback;
    }
    for (k = 0; k < LEN(g_BattleSceneContext.attackIDs); k++) {
        if (g_BattleSceneContext.attackIDs[k] == 0xFFFF) {
            continue;
        }
        if (g_BattleSceneContext.attacks[k].attackEffectID != 0xFF) {
            return g_BattleSceneContext.attackIDs[k];
        }
        if (fallback < 0) {
            fallback = g_BattleSceneContext.attackIDs[k];
        }
    }
    return fallback;
}

void NativeDriveActionStarts(s32 actor) {
    BattleModel* model = &g_BattleModels[actor];

    if (s_ActionsOn <= 0) {
        return;
    }
    if (actor == s_ForceActor) {
        if (s_ForceCommand >= 0) {
            model->currentActionId = s_ForceCommand;
        }
        model->attackEffectId = s_ForceEffect;
    }
    if (actor == s_WaitActor) {
        s_WaitActor = -1;
    }
    INFOF(
        "FF7_BOOT_ACTIONS: actor %d starts command %d effect %d", actor, model->currentActionId, model->attackEffectId);
}

static void NativeDriveActions(void) {
    static const char* next;
    static s32 frames;
    static s32 queuedAt;
    static s32 startedAt;
    static s32 finished;
    static s32 gap = 600;
    s32 command;
    s32 attack;
    s32 actor;
    s32 targets;
    s32 effect;
    s32 effectCommand;
    s32 slot;
    char* end;
    s32 i;

    if (s_ActionsOn < 0) {
        next = getenv("FF7_BOOT_ACTIONS");
        s_ActionsOn = next && *next;
        if (!next) {
            next = "";
        }
        if (getenv("FF7_BOOT_ACTION_SECONDS") && atoi(getenv("FF7_BOOT_ACTION_SECONDS")) > 0) {
            gap = atoi(getenv("FF7_BOOT_ACTION_SECONDS")) * 60;
        }
    }
    if (!s_ActionsOn || finished || g_GameState != GAMESTATE_BATTLE) {
        frames = 0;
        queuedAt = startedAt = -1;
        s_WaitActor = -1;
        return;
    }
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleUnit* unit = &g_BattleState.combatant[i];
        if (i < NUM_PARTY && unit->maxMP) {
            unit->curMP = 999; // a summon costs more than an early party has
        }
        if (i >= START_ENEMY && unit->maxHP && unit->curHP) {
            // the battle's HP tick clamps HP to the maximum every frame,
            // before an action's damage lands
            unit->maxHP = unit->curHP = 1000000;
        }
    }
    frames++;
    if (queuedAt >= 0 && s_WaitActor < 0 && startedAt < queuedAt) {
        startedAt = frames;
    }
    if (queuedAt < 0) {
        if (frames < 300) {
            return; // the first action 5 s into the battle
        }
    } else if (s_WaitActor >= 0) {
        if (frames - queuedAt < 3600) {
            return;
        }
        INFOF("FF7_BOOT_ACTIONS: the action of actor %d did not start in 60 s", s_WaitActor);
        s_WaitActor = -1;
    } else if (frames - startedAt < gap) {
        return;
    }
    if (!*next) {
        INFOF("FF7_BOOT_ACTIONS: list done");
        finished = 1;
        return;
    }
    command = strtol(next, &end, 0);
    slot = -1;
    attack = 0;
    if (*end == ':') {
        if (end[1] == 's') {
            slot = strtol(end + 2, &end, 0);
        } else {
            attack = strtol(end + 1, &end, 0);
        }
    }
    effect = effectCommand = -1;
    if (*end == '=') {
        effect = strtol(end + 1, &end, 0);
        if (*end == '.') {
            effectCommand = effect;
            effect = strtol(end + 1, &end, 0);
        }
    }
    actor = *end == '@' ? strtol(end + 1, &end, 0) : 0;
    targets = -1;
    if (*end == '/') {
        targets = strtol(end + 1, &end, 0);
    }
    next = *end == ',' ? end + 1 : "";
    if (actor < 0 || actor >= NUM_BATTLE_ACTOR || !(g_BattleState.presentMask & (1 << actor))) {
        INFOF("FF7_BOOT_ACTIONS: command %d attack %d skipped, actor %d is not present, %s left", command, attack,
              actor, *next ? next : "none");
        queuedAt = startedAt = frames - gap; // the next one at once
        return;
    }
    if (slot >= 0) {
        attack = actor < NUM_PARTY ? SysGetLimitCmdId(g_BattleData.actors[actor].charId, slot) : 0x7F;
        if (attack == 0x7F) {
            INFOF("FF7_BOOT_ACTIONS: command %d slot %d skipped, empty for actor %d, %s left", command, slot, actor,
                  *next ? next : "none");
            queuedAt = startedAt = frames - gap;
            return;
        }
        attack += 0x80;
    }
    if (command == 0x20 && attack < 0) { // CMD_ENEMY_ATTACK
        attack = NativeDriveOwnAttack(actor);
    }
    if (targets < 0) {
        targets = g_BattleState.presentMask & (actor < NUM_PARTY ? 0x3F0 : 0xF);
        // a limit that starts on the party's row (Healing Wind) targets the party
        for (i = 0; command == 0x14 && actor < NUM_PARTY && i < 3; i++) { // CMD_LIMIT
            if (g_ActiveCharacters[actor].limits.limitId[i] + 0x80 == attack &&
                !(g_ActiveCharacters[actor].limits.limitData[i].targetFlags & 2)) {
                targets = g_BattleState.presentMask & 0xF;
            }
        }
    }
    s_ForceActor = effect >= 0 ? actor : -1;
    s_ForceCommand = effectCommand;
    s_ForceEffect = effect;
    s_WaitActor = actor;
    queuedAt = frames;
    INFOF("FF7_BOOT_ACTIONS: command %d attack %d (0x%X) effect %d.%d actor %d targets 0x%X, %s left", command, attack,
          attack, effectCommand, effect, actor, targets, *next ? next : "none");
    func_800A4350(actor, command, attack, targets);
}

// FF7_BOOT_PARTY=<char>,<char>,<char> (character ids, 255 for an empty slot)
// and FF7_LIMIT_LEVEL=<1-4>: the party and every member's limit level for the
// boot battle (src/pc/main.c), with all limits learned and full HP and MP.
// FF7_LIMIT_CHARGE=<0-255> sets every member's limit gauge (255 is full): in
// field 137 Cloud met battle scene 329 with a full gauge, and no command
// menu opened (run p2-walk61).
// They are written as the battle is asked for, and the party is marked as
// changed by a field script, so GameMain loads the stats and the limits
// (func_80026090) before the battle starts.
static void NativeDriveParty(void) {
    static s32 done;
    const char* party = getenv("FF7_BOOT_PARTY");
    const char* level = getenv("FF7_LIMIT_LEVEL");
    const char* charge = getenv("FF7_LIMIT_CHARGE");
    SavePartyMember* member;
    char* end;
    s32 i;

    if (done || g_GameState != GAMESTATE_FIELD || g_FieldState.eventCmd != EVTCMD_ENTERING_BATTLE) {
        return;
    }
    done = 1;
    if ((!party || !*party) && (!level || !*level) && (!charge || !*charge)) {
        return;
    }
    for (i = 0; i < NUM_PARTY && party && *party; i++) {
        Savemap.partyID[i] = strtol(party, &end, 0);
        party = *end == ',' ? end + 1 : "";
    }
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] == 0xFF) {
            continue;
        }
        member = &Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]];
        member->char_id = Savemap.partyID[i];
        if (level && atoi(level) >= 1 && atoi(level) <= 4) {
            member->limit_level = atoi(level);
        }
        if (charge && *charge) {
            member->limit_charge = atoi(charge);
        }
        member->limit_learn = 0xFFF;
        member->curHP = member->hp_max;
        member->curMP = member->mp_max;
        INFOF("FF7_BOOT_PARTY: slot %d character %d level %d limit level %d charge %d HP %d", i, Savemap.partyID[i],
              member->level, member->limit_level, member->limit_charge, member->curHP);
    }
    g_PartyUpdatedByFieldScript = 1;
}

// With FF7_TRACE, main.c calls this at each VSync of a battle. It logs the
// battle's turn state when it changes: the cycle flags, the action queue
// state, the units whose turn is ready and the action that runs. In field 137
// a battle with the Sector 8 soldiers (scene 329) opened no command menu in
// 18 minutes after a 40-minute drive, while a boot battle of the same scene
// ended in 36 s (run p2-walk61); these lines show where such a battle stops.
void NativeTraceBattle(s32 frame) {
    static u16 last[12];
    BattleSceneContext* ctx = &g_BattleSceneContext;
    BattleActionEntry* a = &ctx->currentAction;
    u16 now[12];
    s32 i;

    now[0] = g_BattleState.cycleFlags;
    now[1] = ctx->isQueueExecuting;
    now[2] = ctx->currentQueuePriority;
    now[3] = ctx->turnReadyUnitMask;
    now[4] = ctx->disabledUnitMask;
    now[5] = ctx->activeUnitCmdMask;
    now[6] = ctx->activeScriptMask;
    now[7] = (u8)a->unitID << 8 | a->actionType;
    now[8] = a->attackIndex;
    now[9] = ctx->pendingActionPriority;
    now[10] = g_BattleState.playerUnitMask;
    now[11] = g_BattleState.presentMask;
    for (i = 0; i < 12 && now[i] == last[i]; i++) {
    }
    if (i == 12) {
        return;
    }
    INFOF("TRACE frame %d battle cycle %x queue %d priority %d ready %x disabled %x command %x script %x action "
          "unit %d type %d attack %d pending %d players %x present %x",
          frame, now[0], now[1], now[2], now[3], now[4], now[5], now[6], (s8)a->unitID, a->actionType, a->attackIndex,
          (s16)now[9], now[10], now[11]);
    for (i = 0; i < 12; i++) {
        last[i] = now[i];
    }
}

// With FF7_TRACE, main.c calls this at each VSync of a battle, after
// NativeTraceBattle. It logs D_800F7DE4 (BattleUpdateRender sets it when every
// model is ready and no effect runs; the action queue waits for it) and the
// ready flags of the ten battle models, as a mask, and the effect count, when
// any of them changes.
void NativeTraceBattleReady(s32 frame) {
    static s32 last = -1;
    s32 now, mask, i;

    for (mask = 0, i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (g_BattleModels[i].ready) {
            mask |= 1 << i;
        }
    }
    now = g_BattleEffectCount << 17 | D_800F7DE4 << 16 | mask;
    if (now == last) {
        return;
    }
    INFOF("TRACE frame %d battle flag %d ready %x effects %d", frame, D_800F7DE4, mask, g_BattleEffectCount);
    last = now;
}

// With FF7_TRACE, main.c calls this at each VSync of a battle, after
// NativeTraceBattleReady. It logs each slot of the 0x64 effect queue that
// starts or ends (BattleEffectRegister fills a slot, BattleEffectUpdate frees
// it), with the callback as an offset from BattleEffectRegister (resolve it
// with nm on the build), and each change of the CD read chain's state
// (D_80071A60, src/main/cd.c) with its sector and sector count. A battle that
// loads a file while it runs waits VSyncs for the read; these lines show how
// many.
void NativeTraceBattleEffects(s32 frame) {
    static void (*last[100])(void);
    static u32 lastCd = ~0U;
    s32 i;

    for (i = 0; i < 100; i++) {
        void (*cb)(void) = g_BattleEffectCallbacks[i];
        if (cb == last[i]) {
            continue;
        }
        if (last[i]) {
            INFOF("TRACE frame %d battle effect end slot %d fn %x", frame, i,
                  (u32)((char*)last[i] - (char*)BattleEffectRegister));
        }
        if (cb) {
            INFOF("TRACE frame %d battle effect start slot %d fn %x", frame, i,
                  (u32)((char*)cb - (char*)BattleEffectRegister));
        }
        last[i] = cb;
    }
    if (D_80071A60 != lastCd) {
        INFOF("TRACE frame %d battle cd op %d sector %d count %d", frame, D_80071A60, CdPosToInt(&D_80071A68),
              (s32)D_80071A6C);
        lastCd = D_80071A60;
    }
}

// With FF7_TRACE, main.c calls this at each VSync of a battle, after
// NativeTraceBattleEffects. It logs each battle model's animation, action,
// script position and script wait when any of them changes: where a unit's
// animation script waits (an animation that plays out, a read, an effect).
void NativeTraceBattleModels(s32 frame) {
    static unsigned long long last[NUM_BATTLE_ACTOR];
    s32 i;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleModel* m = &g_BattleModels[i];
        unsigned long long now = (unsigned long long)(u16)m->animId << 32 | (u32)m->currentActionId << 16 |
                                 (u32)m->scriptPc << 8 | m->scriptWaitFrames;
        if (now == last[i]) {
            continue;
        }
        INFOF("TRACE frame %d battle model %d anim %d action %d pc %d wait %d", frame, i, m->animId, m->currentActionId,
              m->scriptPc, m->scriptWaitFrames);
        last[i] = now;
    }
}

// FF7_PARTY_HP=1 sets the party's HP to its maximum at every VSync of a
// battle. The walker only attacks, and attacking the reactor boss while its
// tail is up draws a counter each time: the drive ended in GAME OVER in
// field 125 (2026-10-28). A blow larger than the full HP still kills.
void NativeDriveOnVSync(void) {
    static s32 partyHp = -1;
    s32 i;

    NativeDriveHoldTimer();
    NativeDriveParty();
    NativeDriveActions();
    if (partyHp < 0) {
        partyHp = getenv("FF7_PARTY_HP") && atoi(getenv("FF7_PARTY_HP")) > 0;
    }
    if (!partyHp || g_GameState != GAMESTATE_BATTLE) {
        return;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        BattleUnit* unit = &g_BattleState.combatant[i];
        if (unit->maxHP && unit->curHP) {
            unit->curHP = unit->maxHP;
        }
        if (g_BattleWork.party[i].maxHP && g_BattleWork.party[i].curHP) {
            g_BattleWork.party[i].curHP = g_BattleWork.party[i].maxHP;
        }
    }
}
