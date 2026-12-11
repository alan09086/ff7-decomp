#!/usr/bin/env python3
"""Drive a running native build by the state it logs (FF7_TRACE=1).

    tools/native/native-walk.py <step> [<step> ...]

Start the game first with FF7_TRACE=1 (tools/native/native-trace.sh does). The
steps run in order. Every step of tools/native/native-drive.sh works here too
(<button>[:frames], wait:<s>, shot:<name>, frames). The new steps read the
TRACE lines of the game log (src/pc/main.c, TraceOnVSync):

    walk:<buttons>:map=<id>[:max=<s>]          press in short bursts until the
                                               field map changes to <id>
    walk:<buttons>:to=<x>,<y>,<r>[:max=<s>]    press in short bursts until the
                                               player is within <r> of (x, y)
    walk:<buttons>:until=<regex>[:max=<s>]     press in short bursts until a
                                               TRACE line matches
    gate:<map id>[:max=<s>][:through=1]        walk to the middle of the gateway
                                               to that map until the map changes;
                                               with no gateway to it, try the
                                               models and lines as gate:next does;
                                               with through=1 a scene that moves
                                               the player to another map does not
                                               end the step
    gate:next[:max=<s>]                        the same, to the unvisited map with
                                               the smallest id above this one; with
                                               no such gateway, talk to each model,
                                               then walk into each active line with
                                               circle, then walk into each dead end
                                               of the walkmesh and press circle,
                                               until a script moves the player to a
                                               new map (an elevator)
    goto:<x>,<y>,<r>[:max=<s>]                 walk until within <r> of (x, y)
    until:<regex>[:max=<s>]                    wait for a TRACE line to match;
                                               the lines logged since the last
                                               walk, until or press step count
    press:<buttons>:until=<regex>[:max=<s>]    press once a second until a
                                               TRACE line matches (dialogs)
    talk:<model id>[:max=<s>][:try=1]          walk to that model of this field,
                                               face it and press circle until a
                                               dialog opens, then answer it
                                               (Jessie's stuck leg on the
                                               reactor escape); with try=1 a
                                               talk with no dialog goes on
    ask:<text>                                 from now on, answer a choice
                                               with the row that holds <text>
                                               (any case); the field logs each
                                               dialog page and the pointer row
                                               of a choice (FF7_TRACE=1), and
                                               drive.log shows each page

gate, goto and talk hold cross to run (four times the walk speed) while the
player is more than 120 units from the goal and 40 from the next waypoint
(NATIVE_WALK_RUN=0 walks). A burst is 4 frames, so a key is not held across a map change: the field
moves the player on the frame it arrives, and a held key can walk him back
over the gateway he came through. <buttons> joins two with a comma
(up,left). max defaults to 30 seconds (60 for gate and goto). gate and goto
plan a path over the walkmesh the trace logs (shortest by triangle centres,
away from the other gateways), steer to the middle of each shared edge with
the d-pad direction the field's control direction gives. When the player
stops moving they talk to the nearest model within 300 units (then any), not
past a gateway line and not talked to
at its place in this step (walk into its talk range, face it, circle), then
turn. They press circle while a dialog window is open or a
battle runs (Attack on the first target), start and circle in turn while a
menu the field opened runs (name entry takes the default name), and wait while a script holds the
player (lock 1); that time does not count against max. A map change to another map
fails the step. A step that runs out of time prints
FAIL and the script exits 1 without running the rest.
"""
import heapq
import math
import os
import re
import subprocess
import sys
import time
import urllib.request

URL = "http://127.0.0.1:8081"
LOG = os.path.join(os.environ.get("XDG_CACHE_HOME", os.path.expanduser("~/.cache")), "ff7-decomp/native/run.log")
DRIVE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "native-drive.sh")
BURST = 4
# NATIVE_WALK_SHOTS=<prefix>: gate and goto take a shot six seconds into each
# battle and one second into each menu they wait through, named
# <prefix>-battle-<n>, <prefix>-menu-<n>, and one two seconds into each field,
# named <prefix>-map-<id>. A battle shot one second in showed the black of the
# battle's load (run p2-walk51).
SHOTS = os.environ.get("NATIVE_WALK_SHOTS")
MAP_SHOTS = {}  # map id -> time of its shot, 0 once taken (NATIVE_WALK_SHOTS)
# gate, goto and talk run: they hold cross with the d-pad, as the game's
# tutorial in field 117 says. The field moves a running player four times as
# far a frame (field_entity.c: scale << 12 >> 9 against scale << 10 >> 9),
# about 40 units a burst, so they walk the last RUN_NEAR units to a goal and
# the last 40 to a waypoint. NATIVE_WALK_RUN=0 walks all the way.
RUN = os.environ.get("NATIVE_WALK_RUN", "1") != "0"
RUN_NEAR = 120


def stride(keys, goal_dist, step_dist=None):
    """keys with cross added when the player is far enough from the goal and the next waypoint to run."""
    if RUN and goal_dist > RUN_NEAR and (step_dist is None or step_dist > 40):
        return keys + ",cross"
    return keys


class Log:
    """The TRACE lines added to the game log since the last read, and the field state they give."""

    def __init__(self, path):
        self.path = path
        self.pos = 0
        self.map = None  # the map whose gateways and control direction are known
        self.current = None  # the map the game changed to last; its data comes when it starts
        self.visited = set()
        self.control = 0
        self.gates = {}  # target map id -> (x1, y1, x2, y2)
        self.tris = {}  # triangle id -> ((x, y) corners, (access1, access2, access3))
        self.tri_z = {}  # triangle id -> mean z of its corners (None from an older trace)
        self.gate_z = {}  # target map id -> z of the gateway line
        self.pc = None
        self.pc_tri = None
        self.pc_z = None
        self.lock = 0
        self.smode, self.arg = 0, 0  # the player's scriptedMoveMode and ActionArg (4, 5: on a ladder)
        self.state = None  # g_GameState: 1 field, 2 battle, 5 menu
        self.state_count = 0  # state changes so far, to name shots
        self.game_over = False  # GameMain showed the game over screen (src/main/110B8.c)
        self.name = None  # name entry: None when shut, else (side, row) of its cursor (namemenu.c)
        self.windows = [0, 0, 0, 0]  # WindowData.state of the four dialog windows
        self.texts = {}  # window -> the text of its page that waits for circle, rows split by |
        self.choice = {}  # window -> the pointer row of the choice it shows (ask)
        self.choice_first = {}  # window -> the pointer row the choice opened on: its first choice row
        self.frame = 0  # the frame of the newest TRACE line
        self.text_at = {}  # window -> the frame its page text was logged
        self.window_at = [0, 0, 0, 0]  # the frame of each window's last state change
        self.models = {}  # model id -> position, talk flag and ranges of the other field models
        self.lines = {}  # line id -> ((x1, y1), (x2, y2)) of the active field lines
        self.line_z = {}  # line id -> z of its first end
        self.new_lines()  # the state so far; the lines before now do not count as new

    def new_lines(self):
        if not os.path.exists(self.path):
            return []
        with open(self.path, "rb") as f:
            f.seek(self.pos)
            data = f.read()
        # keep a partial last line for the next read
        cut = data.rfind(b"\n") + 1
        self.pos += cut
        text = data[:cut].decode(errors="replace")
        lines = [l[l.index("TRACE"):] for l in text.splitlines() if "TRACE" in l]
        for line in lines:
            m = re.match(r"TRACE frame (\d+) ", line)
            if m:
                self.frame = int(m.group(1))
            m = re.match(r"TRACE frame \d+ state -?\d+ -> (-?\d+)", line)
            if m:
                self.state = int(m.group(1))
                self.state_count += 1
            if re.match(r"TRACE frame \d+ game over", line):
                self.game_over = True
            m = re.match(r"TRACE frame \d+ name (open|shut)", line)
            if m:
                self.name = (-1, -1) if m.group(1) == "open" else None
            m = re.match(r"TRACE frame \d+ name side (-?\d+) row (-?\d+)", line)
            if m and self.name is not None:
                self.name = (int(m.group(1)), int(m.group(2)))
            m = re.match(r"TRACE frame \d+ map -?\d+ -> (\d+)", line)
            if m:
                self.current = int(m.group(1))
                self.visited.add(self.current)
            m = re.match(r"TRACE map (\d+) control (\d+)", line)
            if m:
                self.map, self.control, self.gates, self.tris = int(m.group(1)), int(m.group(2)), {}, {}
                self.tri_z, self.gate_z = {}, {}
                self.models, self.lines, self.line_z = {}, {}, {}
                # the position lines before this one are from the previous field
                self.pc = self.pc_tri = None
            m = re.match(r"TRACE gateway \d+ to (\d+) line (-?\d+) (-?\d+) (-?\d+) - (-?\d+) (-?\d+) ", line)
            if m:
                v = [int(x) for x in m.groups()]
                self.gates[v[0]] = (v[1], v[2], v[4], v[5])
                self.gate_z[v[0]] = v[3]
            m = re.match(r"TRACE tri (\d+) " + " ".join([r"(-?\d+)"] * 9) + r"(?: z (-?\d+))?$", line)
            if m:
                v = [int(x) if x is not None else None for x in m.groups()]
                self.tris[v[0]] = (((v[1], v[2]), (v[3], v[4]), (v[5], v[6])), (v[7], v[8], v[9]))
                self.tri_z[v[0]] = v[10]
            m = re.match(r"TRACE frame \d+ pc (-?\d+) (-?\d+) (-?\d+) tri (\d+) dir \d+ lock (\d+)"
                         r"(?: smode (\d+) arg (\d+))?", line)
            if m:
                self.pc = (int(m.group(1)), int(m.group(2)))
                self.pc_z = int(m.group(3))
                self.pc_tri = int(m.group(4))
                self.lock = int(m.group(5))
                if m.group(6) is not None:
                    self.smode, self.arg = int(m.group(6)), int(m.group(7))
            m = re.match(r"TRACE frame \d+ model (\d+) (-?\d+) (-?\d+) (-?\d+) talkoff (\d+) talk (\d+) solid (\d+) "
                         r"visible (\d+)", line)
            if m:
                v = [int(x) for x in m.groups()]
                self.models[v[0]] = {"pos": (v[1], v[2]), "z": v[3], "talkoff": v[4], "talk": v[5], "solid": v[6],
                                     "visible": v[7]}
            m = re.match(r"TRACE frame \d+ line (\d+) (-?\d+) (-?\d+) (-?\d+) - (-?\d+) (-?\d+) -?\d+ active (\d+)", line)
            if m:
                v = [int(x) for x in m.groups()]
                if v[6]:
                    self.lines[v[0]] = ((v[1], v[2]), (v[4], v[5]))
                    self.line_z[v[0]] = v[3]
                else:
                    self.lines.pop(v[0], None)
            m = re.match(r"TRACE frame \d+ window (\d) state -?\d+ -> (-?\d+)(?: num (\d+))?", line)
            if m:
                # a clock window (num 1, the countdown after the reactor boss)
                # stays open and takes no OK: it is no dialog
                clock = m.group(3) == "1"
                self.windows[int(m.group(1))] = 0 if clock else int(m.group(2))
                self.window_at[int(m.group(1))] = self.frame
                if int(m.group(2)) == 0:
                    self.texts.pop(int(m.group(1)), None)
                self.choice.pop(int(m.group(1)), None)
                self.choice_first.pop(int(m.group(1)), None)
            m = re.match(r"TRACE frame \d+ window (\d) text (.*)", line)
            if m:
                self.texts[int(m.group(1))] = m.group(2)
                self.text_at[int(m.group(1))] = self.frame
                print("dialog: map %s window %s: %s" % (self.current, m.group(1), m.group(2)))
            m = re.match(r"TRACE frame \d+ window (\d) choice row (-?\d+)", line)
            if m:
                self.choice_first.setdefault(int(m.group(1)), int(m.group(2)))
                self.choice[int(m.group(1))] = int(m.group(2))
        return lines


# Window states (enum WindowState): 0 is a closed window, 7 a closing one.
# Every other state shows a dialog, and the states that wait take circle
# (WSTATE_TXT_DONE, WSTATE_WAIT_NEXT_WINDOW and the PAUSE states).
WINDOW_SHUT = {0, 7}
WINDOW_WAIT = {3, 6, 11, 13, 14}  # PAUSE_TXT, TXT_DONE, the two PAUSE_..._UNTIL_OK, WAIT_NEXT_WINDOW


def dialog_open(log):
    return any(w not in WINDOW_SHUT for w in log.windows)


ASKS = []  # the answers that ask steps named, tried in order on each choice
CHOICE_WAIT = 8  # VSyncs: the choice row line comes 2 after the page text (run p2-walk61)


ASK_MOVES = {}  # (window, page frame) -> pointer moves sent toward an ask row


def answer(log):
    """Answer the open dialog: circle, but on a choice first move the pointer to a row an ask step named.

    The field moves the pointer one row for each press of up or down, and
    circle takes the row it is on (FieldDialogAskUpdateStates). With no ask
    match the pointer stays where the script put it.

    No circle goes to a window that is still opening.
    The trace logs a choice's pointer row one field frame after its text.
    So a page newer than CHOICE_WAIT frames with no row yet gets no circle:
    in field 137 a circle sent with the text took the first row of the
    second choice, "Fight them!", and the battle that followed did not end
    (run p2-walk61)."""
    if any(w not in log.choice and log.frame - at < CHOICE_WAIT for w, at in log.text_at.items()
           if log.windows[w] not in WINDOW_SHUT):
        return
    # A circle sent while a window opens lands on its page: in run p2-walk62
    # a circle sent in state 2 took the first row of the second choice 2
    # frames after its text. So circle goes only to a window that waits for
    # it, or to one that has stayed 3 s in another open state. A battle opens
    # no field window, and its circle goes at once: with this test on every
    # circle the first battle of run p2-walk63 took none for 50 minutes.
    if dialog_open(log) and not any(st in WINDOW_WAIT or (st not in WINDOW_SHUT and log.frame - log.window_at[w] > 180)
                                    for w, st in enumerate(log.windows)):
        return
    for w, row in log.choice.items():
        rows = log.texts.get(w, "").split("|")
        # only the rows from the first choice row on: in field 154 the
        # question "Did you fight with Barret?" held the ask text "Fight", and
        # the walker pressed up for 17 minutes toward a row no pointer reaches
        # (run p2-walk75)
        first = log.choice_first.get(w, 0)
        want = next((k for a in ASKS for k, t in enumerate(rows) if k >= first and a.lower() in t.lower()), None)
        key = (w, log.text_at.get(w))
        if want is not None and want != row and ASK_MOVES.get(key, 0) < len(rows):
            ASK_MOVES[key] = ASK_MOVES.get(key, 0) + 1
            press("down" if want > row else "up", 4)
            return
        if want is not None:
            print("ask: window %d row %d: %s" % (w, row, rows[row].strip()))
    press("circle", 4)


# The d-pad directions as the field adds them to the control direction
# (FieldEntityMovementUpdate). A move direction d points along the world angle
# (d - 64) * 360 / 256 degrees in the walkmesh x-y plane: 64 is +x, 128 is +y
# (measured in fields 116 and 117).
PAD = {0: "up", 32: "up,left", 64: "left", 96: "down,left", 128: "down", 160: "down,right", 192: "right",
       224: "up,right"}


def pad_toward(control, dx, dy, turn=0):
    """The d-pad buttons whose move direction is nearest the world vector (dx, dy), turned by turn steps of 32."""
    want = (64 + math.degrees(math.atan2(dy, dx)) * 256 / 360 - control) % 256
    key = (int(round(want / 32)) * 32 + turn * 32) % 256
    return PAD[key]


class GameGone(Exception):
    """The game stopped answering: it exited or stopped drawing frames."""


MISSED = [0]


def press(buttons, frames):
    req = urllib.request.Request("%s/input?port=0&buttons=%s&frames=%d" % (URL, buttons, frames), method="POST")
    try:
        urllib.request.urlopen(req, timeout=5).read()
        MISSED[0] = 0
    except OSError:
        print("press %s: no answer" % buttons)
        MISSED[0] += 1
        # a loaded host can stall the debug server for a minute while the
        # game runs on (run p2-walk71: three presses in 15 s had no answer,
        # IO pressure 11%). Give up after 24 in a row, about two minutes.
        if MISSED[0] >= 24:
            raise GameGone()


def talk_to(log, i):
    """Walk toward model i until the player is in its talk range, face it and press circle.

    The field's talk check (field_entity.c) takes the model whose distance is
    below its talk range plus the player's solid range and whose direction is
    within 64 of the player's facing direction. True when the player got into
    that range: a circle out of it can talk to another model."""
    m = log.models[i]
    near = on_piece(log, m["pos"], m["z"])
    if math.dist(log.pc, m["pos"]) > 300 or not near:
        # far: walk the walkmesh to it first, with no talks of its own. A
        # model on another piece is reached through the lines, toward its
        # height (field 123 on the reactor escape: Jessie stands at the top
        # of the ladder of line 5, run p2-walk57)
        opts = {"to": "%d,%d,%d" % (m["pos"][0], m["pos"][1], m["talk"] + m["solid"] + 40), "max": "60",
                "notalk": "1", "z": str(m["z"])}
        if near:
            opts["noreach"] = "1"
        start_map = log.current
        if not goto(log, opts) and log.current != start_map:
            # a script moved the player to another map on the way (field 139:
            # the train scene goes to 146). The new field's first lines clear
            # the player's position, so the talk ends here; the caller's step
            # decides what the map change means.
            return False
    last = None
    for _ in range(20):
        if log.pc is None or log.current != log.map:
            # the field changed under the talk (see above)
            return False
        dx, dy = m["pos"][0] - log.pc[0], m["pos"][1] - log.pc[1]
        d = math.hypot(dx, dy)
        # a nearer model in its own talk range can take the circle (field
        # 139: Wedge stood 72 units from the player and Jessie 115, and the
        # talk went to Wedge, run p2-walk68b). Go on toward the target until
        # no such model is left, or the player stops moving.
        rival = [j for j, o in log.models.items()
                 if j != i and not o["talkoff"] and o["visible"]
                 and math.dist(log.pc, o["pos"]) < min(d, o["talk"] + o["solid"])]
        if d < m["talk"] + m["solid"] - 8 and (not rival or (last and math.dist(log.pc, last) < 2)):
            break
        last = log.pc
        press(stride(pad_toward(log.control, dx, dy), d - m["talk"] - m["solid"]), BURST)
        time.sleep(BURST / 60 + 0.03)
        log.new_lines()
        m = log.models.get(i, m)
    # one field frame turns the player toward the model: two VSyncs, since
    # the field waits with VSync(2) and reads the pad once a frame
    if log.pc is None:
        return False
    press(pad_toward(log.control, m["pos"][0] - log.pc[0], m["pos"][1] - log.pc[1]), 2)
    time.sleep(0.1)
    press("circle", 4)
    print("talk: model %d at %d %d, player at %d %d" % (i, m["pos"][0], m["pos"][1], *(log.pc or (0, 0))))
    return log.pc is not None and math.dist(log.pc, m["pos"]) < m["talk"] + m["solid"]


# The key that climbs a ladder to its far end, by the player's scriptedMoveMode
# (4 vertical, 5 horizontal) and ActionArg (FieldEntity ladder update,
# field_entity.c). The other key goes back to where the player got on.
LADDER_KEYS = {4: {0: "down", 1: "up"}, 5: {0: "right", 1: "left"}}


def line_front(log, i):
    """The point 30 units in front of the middle of line i, on the player's side."""
    a, b = log.lines[i]
    mid = ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2)
    n = (-(b[1] - a[1]), b[0] - a[0])
    length = math.hypot(*n) or 1
    n = (n[0] / length, n[1] / length)
    if (log.pc[0] - mid[0]) * n[0] + (log.pc[1] - mid[1]) * n[1] < 0:
        n = (-n[0], -n[1])
    return (mid[0] + 30 * n[0], mid[1] + 30 * n[1])


def nearest_on(p, a, b):
    """The point of segment a-b nearest to p."""
    dx, dy = b[0] - a[0], b[1] - a[1]
    t = 0 if dx == dy == 0 else max(0, min(1, ((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / (dx * dx + dy * dy)))
    return (a[0] + t * dx, a[1] + t * dy)


def shown(opts):
    """The step options for a FAIL line, without the triangle set and line of a line push."""
    return {k: v for k, v in opts.items() if k not in ("home", "line")}


def piece(log, start):
    """The triangles that the walkmesh joins to triangle start."""
    seen, todo = {start}, [start]
    while todo:
        for j in log.tris.get(todo.pop(), ((), ()))[1]:
            if j >= 0 and j in log.tris and j not in seen:
                seen.add(j)
                todo.append(j)
    return seen


def dead_ends(log):
    """The triangles of the player's walkmesh piece with two open edges, away from gateways.

    Each comes with its centre and the direction out of the end. A player who
    finds no new gateway, model or line walks to the end of each path and
    presses circle there (field 125)."""
    ends = []
    for j in piece(log, log.pc_tri):
        corners, access = log.tris[j]
        inner = [a for a in access if a >= 0 and a in log.tris]
        if len(inner) != 1:
            continue
        c = (sum(p[0] for p in corners) / 3, sum(p[1] for p in corners) / 3)
        if any(seg_dist(c, g[:2], g[2:]) < 100 for g in log.gates.values()):
            continue
        n = log.tris[inner[0]][0]
        nc = (sum(p[0] for p in n) / 3, sum(p[1] for p in n) / 3)
        ends.append((j, c, (c[0] - nc[0], c[1] - nc[1])))
    return ends


def visit_end(log, end):
    """Walk to a dead end, walk on into it, then press circle (see dead_ends)."""
    j, c, out = end
    goto(log, {"to": "%d,%d,25" % c, "max": "40", "noreach": "1", "home": piece(log, log.pc_tri)})
    press(pad_toward(log.control, *out), BURST * 4)
    time.sleep(BURST * 4 / 60 + 0.1)
    for _ in range(2):
        press("circle", 4)
        time.sleep(0.4)
    log.new_lines()
    print("end: triangle %d at %d %d, player at %d %d" % (j, c[0], c[1], *(log.pc or (0, 0))))


def on_piece(log, pos, z):
    """True when pos, at height z, lies on the walkmesh piece the player is on.

    A model on another piece cannot be reached on foot: walking toward it in
    field 123 crossed a line that jumped the player back over a gap."""
    for j in piece(log, log.pc_tri):
        tz = log.tri_z.get(j)
        if inside(pos, log.tris[j][0]) and (tz is None or abs(tz - z) < 150):
            return True
    return False


def push_line(log, i):
    """Walk into field line i and press circle while moving toward it.

    The field runs a line's talk script when the player is within its solid
    range of the line, moving toward it, and circle goes down (field_entity.c,
    FieldEntityLineInteract). Returns False when a battle or a menu came
    during the push and left the player where he was: the line is not tried
    (p2-walk48, field 123: a battle began at the jump)."""
    a, b = log.lines[i]
    states = log.state_count
    # a walkmesh path to 30 units in front of the middle of the line, on the
    # player's side (a straight walk stopped at a wall in field 121)
    front = line_front(log, i)
    map_before, home = log.current, piece(log, log.pc_tri)
    # the walk to the front can cross the line: a line that runs its script
    # when walked into (field 123: a jump over a gap) moves the player to
    # another piece of the walkmesh, and the walk then stops there
    # the front can lie in the wall margin, where the player never gets
    # (field 123, line 2: 21 units short); 40 units from the line is close enough
    # talks on the way only within 300 units, and 45 s: in field 151 the walk
    # to the bar's door (line 6) stopped to talk to model 7, 700 units off,
    # and ran out of its 20 s, so the door was never pushed (run p2-walk73).
    # In field 123 the walk to line 2 needs a talk to model 1, 67 units off,
    # who stands in the way (runs p2-walk72 and p2-walk74)
    opts = {"to": "%d,%d,15" % front, "max": "45", "noreach": "1", "neartalk": "1", "home": home, "line": (a, b)}
    if log.line_z.get(i) is not None:
        opts["z"] = str(log.line_z[i])
    goto(log, opts)
    if log.current != map_before or log.pc_tri not in home:
        print("line: %d moved the player to %d %d" % (i, *(log.pc or (0, 0))))
        return True
    # press toward the line until the map changes, a script takes the
    # player, or he stops moving (two bursts reached 19 of 35 units in
    # field 121, and its line runs only when the player is on it)
    last, still = log.pc, 0
    # aim at the inner half of the line: from near an end the nearest point
    # is the end itself, and the player stopped past the span of line 3 in
    # field 123, the ladder to the exit, with its script not run (run p2-walk69)
    a_in = (a[0] + (b[0] - a[0]) / 4, a[1] + (b[1] - a[1]) / 4)
    b_in = (a[0] + (b[0] - a[0]) * 3 / 4, a[1] + (b[1] - a[1]) * 3 / 4)
    for _ in range(20):
        q = nearest_on(log.pc, a_in, b_in)
        press(pad_toward(log.control, q[0] - log.pc[0], q[1] - log.pc[1]) + ",circle", BURST)
        time.sleep(BURST / 60 + 0.03)
        log.new_lines()
        if log.current != map_before or log.lock or log.pc_tri not in home:
            break
        still = still + 1 if math.dist(log.pc, last) < 1 else 0
        if still >= 3:
            break
        last = log.pc
    # a script that holds the player (a jump) moves him to the other piece
    # only when it ends: wait for that, unless it opens a dialog (goto answers it)
    until_t = time.time() + 8
    while log.lock and log.current == map_before and not dialog_open(log) and time.time() < until_t:
        time.sleep(0.1)
        log.new_lines()
    # a map change can leave no position until the new field starts (run p2-walk77)
    pc = log.pc or (0, 0)
    print("line: %d from %d %d to %d %d, player at %d %d" % (i, a[0], a[1], b[0], b[1], pc[0], pc[1]))
    return log.state_count == states or log.current != map_before or log.pc_tri not in home


def options(parts):
    opts = {}
    for p in parts:
        k, _, v = p.partition("=")
        opts[k] = v
    return opts


def walk(log, buttons, opts):
    limit = time.time() + float(opts.get("max", 30))
    target = None
    if "to" in opts:
        x, y, r = (int(v) for v in opts["to"].split(","))
        target = (x, y, r)
    rx = re.compile(opts["until"]) if "until" in opts else None
    last = None
    while time.time() < limit:
        press(buttons, BURST)
        time.sleep(BURST / 60 + 0.03)
        for line in log.new_lines():
            if rx and rx.search(line):
                print("walk %s: %s" % (buttons, line))
                return True
            m = re.match(r"TRACE frame \d+ map -?\d+ -> (\d+)", line)
            if m and "map" in opts and int(m.group(1)) == int(opts["map"]):
                print("walk %s: map %s (%s)" % (buttons, m.group(1), line))
                return True
            m = re.match(r"TRACE frame \d+ pc (-?\d+) (-?\d+) ", line)
            if m:
                last = (int(m.group(1)), int(m.group(2)))
                if target and (last[0] - target[0]) ** 2 + (last[1] - target[1]) ** 2 <= target[2] ** 2:
                    print("walk %s: at %d %d" % (buttons, last[0], last[1]))
                    return True
    print("FAIL walk %s %s: time out, last position %s" % (buttons, opts, last))
    return False


def seg_dist(p, a, b):
    """The distance from point p to the segment a-b."""
    ax, ay = a
    bx, by = b
    dx, dy = bx - ax, by - ay
    t = 0 if dx == dy == 0 else max(0, min(1, ((p[0] - ax) * dx + (p[1] - ay) * dy) / (dx * dx + dy * dy)))
    return math.hypot(p[0] - ax - t * dx, p[1] - ay - t * dy)


def crosses(p, q, a, b):
    """True when the segment p-q crosses the segment a-b."""

    def side(o, s, t):
        return (s[0] - o[0]) * (t[1] - o[1]) - (s[1] - o[1]) * (t[0] - o[0])

    return side(p, q, a) * side(p, q, b) < 0 and side(a, b, p) * side(a, b, q) < 0


def past_gate(log, pos):
    """True when the straight way from the player to pos crosses a gateway.

    A model can stand on the walkmesh past a gateway line. In field 137 two
    soldiers stand past the gateway back to field 135, and the press that
    turned the player to one of them took him over the line (run p2-walk60)."""
    return any(crosses(log.pc, pos, (g[0], g[1]), (g[2], g[3])) for g in log.gates.values())


def inside(p, corners):
    """True when p is in the triangle (either winding)."""
    s = []
    for i in range(3):
        a, b = corners[i], corners[(i + 1) % 3]
        s.append((b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]))
    return all(v >= 0 for v in s) or all(v <= 0 for v in s)


def plan(log, start, goal, avoid, goal_z=None, blocked=()):
    """Waypoints from triangle start to point goal over the walkmesh, one past each shared edge.

    A triangle within 60 units of a gateway in avoid costs 10000 more, so the
    path does not cross a gateway to another map. A triangle in blocked costs
    5000 more: the walker could not get into it (a closed door). The goal triangle is one
    that holds the goal point, near goal_z when it is given (field 123 stacks
    walkmesh levels in x and y), and that the path reaches. None when no path
    exists.
    """
    tris = log.tris
    if start not in tris:
        return None
    centre = {i: (sum(c[0] for c in t[0]) / 3, sum(c[1] for c in t[0]) / 3) for i, t in tris.items()}

    def near_z(i):
        z = log.tri_z.get(i)
        return goal_z is None or z is None or abs(z - goal_z) < 150

    candidates = [i for i, t in tris.items() if inside(goal, t[0]) and near_z(i)]
    if not candidates:
        candidates = [min((i for i in tris if near_z(i)), key=lambda i: math.dist(centre[i], goal), default=None)]
        candidates = [i for i in candidates if i is not None]
    penalty = {i: (10000 if any(seg_dist(centre[i], g[:2], g[2:]) < 60 for g in avoid) else 0)
               + (5000 if i in blocked else 0) for i in tris}
    dist, prev, todo = {start: 0}, {}, [(0, start)]
    while todo:
        d, i = heapq.heappop(todo)
        if d > dist[i]:
            continue
        corners, access = tris[i]
        for k, j in enumerate(access):
            if j < 0 or j not in tris:
                continue
            nd = d + math.dist(centre[i], centre[j]) + penalty[j]
            if nd < dist.get(j, float("inf")):
                dist[j], prev[j] = nd, (i, k)
                heapq.heappush(todo, (nd, j))
    reached = [i for i in candidates if i in dist]
    if not reached:
        return None
    goal_tri = min(reached, key=lambda i: dist[i])
    path, i = [], goal_tri
    while i != start:
        p, k = prev[i]
        a, b = tris[p][0][k], tris[p][0][(k + 1) % 3]
        # a point past the middle of the shared edge, a third of the way to
        # the next triangle's centre: aiming at the edge itself overshoots it
        # along the edge without crossing
        mx, my = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2
        path.append((i, (mx + (centre[i][0] - mx) / 3, my + (centre[i][1] - my) / 3)))
        i = p
    path.reverse()
    return path + [(goal_tri, goal)]


def goto(log, opts):
    """Walk to (x, y) (to=x,y,r) or through the gateway to a map (gate=<id>) along a walkmesh path."""
    limit = time.time() + float(opts.get("max", 60))
    want_map = None
    if "gate" in opts:
        want_map = "next" if opts["gate"] == "next" else int(opts["gate"])
    path, progress, stuck_since, turn, waits = None, None, time.time(), 0, 0
    menu_key_at = 0  # when the next key may go to a menu the field opened
    waits_in, shot_at = None, None
    talked = {}  # model id -> its position when the player talked to it in this step
    cur_piece = None  # the walkmesh piece the player is on (field 123 has six)
    locked_since = None  # when a script began to hold the player with no dialog open
    ladder = None  # (key, time) of the ladder the player is on: one key per climb
    blocked = set()  # triangles the player could not get into in this step (a closed door)
    want_z = int(opts["z"]) if "z" in opts else None  # the goal height: of the gateway, or the z option
    start_map = log.current
    known = set(log.visited)  # gate:next with no new gateway takes any map not in this set
    explore, quiet_since = False, None
    held_at = 0  # when a dialog, a battle, a menu or a script last held the player
    pushed_at = 0  # when a line push of gate:next's exploring last ended
    while time.time() < limit:
        if log.smode not in LADDER_KEYS:
            ladder = None
        if start_map is None:
            # the game has not reached a field yet
            start_map = log.current
        elif log.current != start_map:
            # a gateway, or a script that moved the player to another map
            if want_map is not None and log.current == want_map:
                print("gate %d: map %d -> %d" % (want_map, start_map, log.current))
                return True
            if "through" in opts and opts.get("gate") not in (None, "next"):
                # gate:<id>:through=1: a scene moved the player to another map
                # on the way. Go on toward the gateway from there (field 156
                # plays a scene in 157 on the first visit, then goes back to
                # 156, run p2-walk67). A map without the gateway waits for the
                # scene or tries its models and lines, as gate:<id> does.
                print("gate %s: map %d -> %d (a script); going on" % (opts["gate"], start_map, log.current))
                start_map, want_map = log.current, int(opts["gate"])
                path, progress, stuck_since, turn = None, None, time.time(), 0
                cur_piece, ladder, blocked, talked = None, None, set(), {}
                explore, quiet_since = False, None
                continue
            if (explore or opts.get("gate") == "next") and log.current not in known:
                # a script took the player to a new map: gate:next is done
                # (field 119 on the reactor escape: the scene that leads to
                # map 136 starts before the gateway, run p2-walk59)
                print("gate next: map %d -> %d (a script)" % (start_map, log.current))
                return True
            if (explore or opts.get("gate") == "next") and time.time() - held_at < 5:
                # a scene moved the party to a map it has seen, right after a
                # dialog or a script hold: the train in field 143 goes back to
                # 139 after Jessie's ID sensor talk (run p2-walk66)
                print("gate next: map %d -> %d (a script, a map seen before)" % (start_map, log.current))
                return True
            if explore and opts.get("gate") == "next" and time.time() - pushed_at < 10:
                # a line that the exploring pushed led to a map seen before: in
                # field 155 the hideout's elevator takes Cloud up to 154, where
                # Tifa stops him (run p2-walk76). The next step goes on from there.
                print("gate next: map %d -> %d (a line, a map seen before)" % (start_map, log.current))
                return True
            if "home" in opts:
                # a line push: the line's script changed the map
                return True
            print("FAIL goto %s: the map changed from %s to %s" % (shown(opts), start_map, log.current))
            return False
        if log.map is None or log.map != log.current or not log.tris or log.pc_tri is None:
            # the new field has not started yet
            time.sleep(0.1)
            log.new_lines()
            continue
        if log.game_over:
            print("FAIL goto %s: game over in map %s" % (shown(opts), log.map))
            return False
        held = log.state == 1 and log.lock and not dialog_open(log) and log.smode not in LADDER_KEYS
        locked_since = (locked_since or time.time()) if held else None
        if locked_since and time.time() - locked_since > 120:
            print("FAIL goto %s: a script held the player for 120 s in map %s at %s" % (shown(opts), log.map, log.pc))
            return False
        if log.state != 1 or dialog_open(log) or log.lock:
            held_at = time.time()
        if log.state != 1 or dialog_open(log) or log.lock or log.smode in LADDER_KEYS:
            # a battle, a menu, a dialog that waits for OK, or a script that
            # holds the player. Attack in a battle (circle on the first
            # command, then on the first target), confirm a menu, answer a
            # dialog, and wait for a script. None of this counts against the
            # time limit or as a stop.
            kind = {2: "battle", 5: "menu"}.get(log.state)
            if kind and SHOTS and waits_in != (kind, log.state_count):
                # one shot into each battle and menu (NATIVE_WALK_SHOTS)
                waits_in, shot_at = (kind, log.state_count), time.time() + (6 if kind == "battle" else 1)
            if shot_at and waits_in != (kind, log.state_count):
                # the battle or menu ended before its shot
                shot_at = None
            if shot_at and time.time() >= shot_at:
                shot_at = None
                subprocess.run([DRIVE, "shot:%s-%s-%d" % (SHOTS, waits_in[0], waits_in[1])])
            if log.state == 2 or dialog_open(log):
                answer(log)
            elif log.state == 5:
                # a menu the field opened. Name entry (namemenu.c): start moves
                # the cursor to Select, the third command on the right, and
                # circle there keeps the name. Circle anywhere else types the
                # letter under the cursor: "A" came after Cloud and Barret on
                # 2026-10-28, when a start came before the menu read input.
                # So circle goes only when the trace shows the cursor on Select.
                # Another menu gets start and circle in turn.
                if time.time() >= menu_key_at:
                    if log.name is not None:
                        key = "circle" if log.name == (1, 2) else "start"
                    else:
                        waits += 1
                        key = "start" if waits % 2 else "circle"
                    press(key, 4)
                    menu_key_at = time.time() + (1.5 if key == "circle" else 0.8)
            elif log.smode in LADDER_KEYS and not log.lock:
                # on a ladder: climb to its far end (field_entity.c). On a
                # vertical one, climb toward the goal height instead: up
                # raises z. The touch script of a ladder's foot line can put
                # the player back on the ladder (field 123 after a battle at
                # its foot); down then steps off where he got on. The key is
                # chosen when the player gets on and kept to the end. In field
                # 123 a ladder runs past the goal height, and a key chosen each
                # time moved the player up and down 100 units above the goal
                # for 100 minutes (run p2-walk51).
                if ladder is None:
                    key = LADDER_KEYS[log.smode][log.arg]
                    if log.smode == 4 and want_z is not None and log.pc_z is not None and abs(want_z - log.pc_z) > 100:
                        key = "up" if want_z > log.pc_z else "down"
                    ladder = (key, time.time())
                elif time.time() - ladder[1] > 120:
                    print("FAIL goto %s: on a ladder for 120 s in map %s at %s" % (shown(opts), log.map, log.pc))
                    return False
                press(ladder[0], 8)
            time.sleep(0.3)
            log.new_lines()
            limit += 0.3
            stuck_since = time.time()
            continue
        if SHOTS and log.map not in MAP_SHOTS:
            MAP_SHOTS[log.map] = time.time() + 2
        if SHOTS and MAP_SHOTS[log.map] and time.time() >= MAP_SHOTS[log.map]:
            # one shot two seconds into each field (field 125 drew black)
            MAP_SHOTS[log.map] = 0
            subprocess.run([DRIVE, "shot:%s-map-%d" % (SHOTS, log.map)])
        if "home" in opts and log.pc_tri not in opts["home"]:
            return True
        if cur_piece is None or log.pc_tri not in cur_piece:
            if cur_piece is not None:
                # a jump or a ladder moved the player to another piece of the
                # walkmesh. A line near the landing point leads back (field
                # 123: line 1 jumps back over the gap of line 0, line 3 climbs
                # back up the ladder of line 2)
                for j, (a, b) in log.lines.items():
                    if math.dist(log.pc, nearest_on(log.pc, a, b)) < 60:
                        talked[("line", j)] = True
            cur_piece = piece(log, log.pc_tri)
        if want_map == "next":
            # the unvisited map with the smallest id above this one, else the smallest unvisited
            todo = [m for m in log.gates if m not in log.visited]
            up = [m for m in todo if m > log.map]
            if not todo:
                # no gateway leads to a new map: a script moves the player on
                # (field 121, the elevator). Talk to each model, nearest first.
                print("gate next: no new gateway in map %s (%s); talking to the models" % (log.map, sorted(log.gates)))
                explore, want_map = True, None
            else:
                want_map = min(up) if up else min(todo)
                print("gate next: map %d" % want_map)
        if explore:
            near = [i for i, m in log.models.items()
                    if not m["talkoff"] and m["visible"] and talked.get(i) != m["pos"]
                    and on_piece(log, m["pos"], m["z"]) and not past_gate(log, m["pos"])]
            lines = [i for i in log.lines if ("line", i) not in talked]
            if near:
                i = min(near, key=lambda i: math.dist(log.pc, log.models[i]["pos"]))
                talked[i] = log.models[i]["pos"]
                talk_to(log, i)
                quiet_since = time.time()
            elif lines and (quiet_since is None or time.time() - quiet_since > 3):
                # then each active line, nearest first (the elevator panel in field 121)
                i = min(lines, key=lambda i: math.dist(log.pc, nearest_on(log.pc, *log.lines[i])))
                talked[("line", i)] = True
                if not push_line(log, i):
                    print("line: %d interrupted by a battle or a menu; it stays untried" % i)
                    del talked[("line", i)]
                quiet_since = pushed_at = time.time()
            elif not lines and (quiet_since is None or time.time() - quiet_since > 3) and [
                    e for e in dead_ends(log) if ("end", e[0]) not in talked]:
                # then each dead end of the walkmesh, nearest first
                ends = [e for e in dead_ends(log) if ("end", e[0]) not in talked]
                e = min(ends, key=lambda e: math.dist(log.pc, e[1]))
                talked[("end", e[0])] = True
                visit_end(log, e)
                quiet_since = time.time()
            elif not lines and (quiet_since is None or time.time() - quiet_since > 10):
                print("FAIL gate next: map %s has no new gateway and no model, line or dead end left to try" % log.map)
                return False
            time.sleep(0.3)
            log.new_lines()
            continue
        if want_map is not None:
            if want_map not in log.gates:
                # no gateway leads there: a line does, or a script (field 121,
                # the elevator: once the panel took it up, line 0 leads to
                # field 120). Try the models and lines as gate:next does; the
                # step ends when the map changes to want_map.
                print("gate %d: no gateway to it in map %s (%s); trying the models and lines"
                      % (want_map, log.map, sorted(log.gates)))
                explore = True
                continue
            x1, y1, x2, y2 = log.gates[want_map]
            goal, r = ((x1 + x2) / 2, (y1 + y2) / 2), 0
            want_z = log.gate_z.get(want_map)
            avoid = [g for m, g in log.gates.items() if m != want_map]
        else:
            x, y, r = (int(v) for v in opts["to"].split(","))
            goal, avoid = (x, y), list(log.gates.values())
        if want_map is None and (math.dist(log.pc, goal) <= r or (
                "line" in opts and math.dist(log.pc, nearest_on(log.pc, *opts["line"])) < 40)):
            print("goto: at %d %d" % log.pc)
            return True
        on_path = [k for k, (t, _) in enumerate(path or []) if t == log.pc_tri]
        if path is None or (not on_path and log.pc_tri != path_start):
            path, path_start, progress = plan(log, log.pc_tri, goal, avoid, want_z, blocked), log.pc_tri, None
            if path is None:
                # the walkmesh is in pieces (field 123: ladders). Walk into the
                # nearest line this piece reaches and not tried in this step,
                # then plan again from where its script leaves the player.
                lines = [] if "noreach" in opts else [
                    i for i in log.lines
                    if ("line", i) not in talked
                    and plan(log, log.pc_tri, line_front(log, i), [], log.line_z.get(i)) is not None]
                if not lines:
                    print("FAIL goto %s: no walkmesh path from triangle %s in map %s" % (shown(opts), log.pc_tri, log.map))
                    return False
                i = min(lines, key=lambda i: math.dist(log.pc, line_front(log, i)))
                talked[("line", i)] = True
                print("goto: no walkmesh path from triangle %s; line %d" % (log.pc_tri, i))
                if not push_line(log, i):
                    print("line: %d interrupted by a battle or a menu; it stays untried" % i)
                    del talked[("line", i)]
                path = None
                continue
            on_path = []
        # the next waypoint after the triangle the player is in
        k = on_path[-1] + 1 if on_path else 0
        target = path[min(k, len(path) - 1)][1]
        # progress: a later waypoint, or 10 units closer to this one than the
        # best so far. A player who slides along a wall moves but makes none
        # (p2-walk21, field 120: 2 minutes at the second door).
        d = math.dist(log.pc, target)
        if progress is None or k > progress[0] or (k == progress[0] and d < progress[1] - 10):
            progress, stuck_since, turn = (k, d), time.time(), 0
        elif time.time() - stuck_since > 1.5:
            # stopped: by a model or a blocked edge. First talk to the nearest
            # model not yet talked to at its place in this step (in field 120
            # Jessie walks to each of three doors and opens it), within 300
            # units first, then at any distance (on the reactor escape the
            # walker stood at the closed doors of field 120 for 10 minutes and
            # never talked to models 6 and 2, 350 and 1,370 units away, run
            # p2-walk53), then turn one way, then the other
            untalked = [i for i, m in log.models.items()
                        if not m["talkoff"] and m["visible"] and talked.get(i) != m["pos"]
                        and on_piece(log, m["pos"], m["z"]) and not past_gate(log, m["pos"])]
            near = [i for i in untalked if math.dist(log.pc, log.models[i]["pos"]) < 300] or (
                [] if "neartalk" in opts else untalked)
            if turn == 0 and near and "notalk" not in opts:
                i = min(near, key=lambda i: math.dist(log.pc, log.models[i]["pos"]))
                talked[i] = log.models[i]["pos"]
                talk_to(log, i)
                stuck_since = time.time()
                continue
            turn = {0: 1, 1: -1, -1: 2, 2: -2, -2: 0}[turn]
            if turn == 0 and path and k < len(path) and path[k][0] != log.pc_tri:
                # every turn failed: the way into the next triangle is shut. In
                # field 120 on the reactor escape a closed door held the walker
                # for 15 minutes while a way round it was open (run p2-walk54).
                # Plan again with that triangle costly.
                blocked.add(path[k][0])
                print("goto: blocked at triangle %s; planning around it" % path[k][0])
                path = None
            stuck_since = time.time()
        dx, dy = target[0] - log.pc[0], target[1] - log.pc[1]
        if abs(dx) + abs(dy) < 1:
            dx, dy = goal[0] - log.pc[0], goal[1] - log.pc[1]
        keys = pad_toward(log.control, dx, dy, turn)
        if turn == 0:
            # a turn feels along a wall: walk it
            keys = stride(keys, math.dist(log.pc, goal) - r, d)
        press(keys, BURST)
        time.sleep(BURST / 60 + 0.03)
        log.new_lines()
    print("FAIL goto %s: time out at %s (triangle %s) in map %s" % (shown(opts), log.pc, log.pc_tri, log.map))
    return False

def talk(log, i, opts):
    """Talk to model i of the current field: walk to it, face it, circle. True once a dialog opened and closed."""
    limit = time.time() + float(opts.get("max", 60))
    while time.time() < limit:
        log.new_lines()
        m = log.models.get(i)
        if log.state == 1 and m and m["visible"] and not m["talkoff"] and log.pc and not dialog_open(log):
            log.new_lines()
            reached = talk_to(log, i)
            # a dialog opens: a window that is no clock leaves state 0
            opened = False
            for _ in range(30):
                time.sleep(0.1)
                if any(re.search(r"window \d state 0 -> \d+ num 0", l) for l in log.new_lines()):
                    opened = True
                    break
            if opened:
                # answer the dialog, and any that follow within 3 s
                quiet = time.time()
                while time.time() < limit and time.time() - quiet < 3:
                    if dialog_open(log) or log.state != 1:
                        answer(log)
                        quiet = time.time()
                    time.sleep(0.5)
                    log.new_lines()
                if reached:
                    print("talk: model %d answered" % i)
                    return True
                # another model answered: in field 123 the walk to Jessie
                # stopped at a Potion on the walkway, and the circle picked
                # it up (run p2-walk58). The way may be open now.
                print("talk: model %d: another model answered; walking on" % i)
        elif log.state == 2 or dialog_open(log):
            # a battle or a dialog before the talk
            answer(log)
        time.sleep(0.5)
    if "try" in opts:
        print("talk: model %d: no dialog in map %s; going on" % (i, log.map))
        return True
    print("FAIL talk %d: no dialog in map %s (models %s)" % (i, log.map, sorted(log.models)))
    return False


def until(log, pattern, opts, buttons=None):
    limit = time.time() + float(opts.get("max", 30))
    rx = re.compile(pattern)
    while time.time() < limit:
        if buttons:
            press(buttons, 6)
        for _ in range(10):
            time.sleep(0.1)
            for line in log.new_lines():
                if rx.search(line):
                    print("until %s: %s" % (pattern, line))
                    return True
    print("FAIL until %s: time out" % pattern)
    return False


def main(steps):
    # one line at a time into drive.log, so it shows the step a running drive is on
    sys.stdout.reconfigure(line_buffering=True)
    if not steps:
        print(__doc__.strip(), file=sys.stderr)
        return 2
    try:
        return run(steps)
    except GameGone:
        print("FAIL: the game stopped answering (24 inputs in a row)")
        return 1


def run(steps):
    log = Log(LOG)
    for step in steps:
        kind = step.split(":", 1)[0]
        if kind == "walk":
            _, buttons, *rest = step.split(":")
            ok = walk(log, buttons, options(rest))
        elif kind == "gate":
            ok = goto(log, {"gate": step.split(":")[1], **options(step.split(":")[2:])})
        elif kind == "goto":
            ok = goto(log, {"to": step.split(":")[1], **options(step.split(":")[2:])})
        elif kind == "talk":
            ok = talk(log, int(step.split(":")[1]), options(step.split(":")[2:]))
        elif kind == "ask":
            ASKS.append(step.split(":", 1)[1])
            ok = True
        elif kind == "until":
            _, pattern, *rest = step.split(":")
            ok = until(log, pattern, options(rest))
        elif kind == "press":
            _, buttons, *rest = step.split(":")
            opts = options(rest)
            ok = until(log, opts.get("until", "$^"), opts, buttons)
        else:
            if kind == "wait":
                # keep the log position current across a plain wait
                time.sleep(float(step.split(":", 1)[1]))
                ok = True
            else:
                ok = subprocess.run([DRIVE, step]).returncode == 0
        if not ok:
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
