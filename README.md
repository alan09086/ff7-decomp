# Final Fantasy VII decomp (PS1)

A C decompilation of *Final Fantasy VII* for the PlayStation (USA,
`SCUS-94163`, three discs), and a native Linux build of that C. Every
executable and overlay on the three discs rebuilds byte for byte from this
source, and the same C runs the game natively through PSY-Z.

This is a fork of the community project
[Xeeynamo/ff7-decomp](https://github.com/Xeeynamo/ff7-decomp). It is not part
of the upstream project.

- **What the fork adds.** The fork branched from upstream at commit
  `afa3ee39` (2026-10-13). It adds nine menus, three minigames, the rest of
  the 289 battle effect files of `MAGIC/` and the disc 3 boss file to the
  matching build, and replaces most of the remaining assembly with C (8,034
  of the 8,063 game functions are C). It also adds a native Linux build of
  the same C on PSY-Z, with scripted checks and a differential test.
- **How the work was done.** The fork's own work was written by AI coding
  assistants and checked by the byte match and by native runs. See
  [How the work was done](#how-the-work-was-done).
- **No game data.** This repository holds no data from the game discs: no
  executable, overlay, texture, model, sound, movie or text dump. A build
  needs your own copies of the three discs.
- **No pull request to upstream.** Upstream's rules say that a pull request
  must not be generated autonomously by a coding agent. The code in this fork
  was written by agents, so it is not offered to upstream.
- **Licence.** AGPL-3.0, the licence of the upstream project. See
  [License](#license).

This repository is one snapshot commit on top of upstream commit `afa3ee39`.
The fork's own commit history is not published.

## Contents

- [How the work was done](#how-the-work-was-done)
- [State](#state)
- [Install](#install)
- [Usage](#usage)
- [Repository layout](#repository-layout)
- [Documentation](#documentation)
- [Contributing](#contributing)
- [License](#license)

## How the work was done

The fork's own work, from 2026-09-27 on, was written by AI coding
assistants (large language model agents) under the direction of the fork's
owner. No change was taken on the word of the model that wrote it. Two
checks decide:

- **The byte match.** A function counts as matched only when the whole
  executable or overlay that holds it rebuilds to the SHA-1 of the original
  file. The build prints one `<name>.exe: OK` line per file.
- **Native runs.** The native build was checked by scripted runs of the game
  with screenshots: the story drive, the field sweep, battles, menus, the
  world map, the minigames and the movies (see [State](#state)). The
  hand-written functions were also checked by the differential test.

Upstream's contribution rules (`CONTRIBUTING.md`) allow help from coding
tools. They also say that pull requests and commit messages must not be
generated autonomously by an LLM or coding agent. The code in this fork was
written by agents. For that reason it is published as a separate fork and is
not offered upstream as a pull request.

## State

**Matching build.** 319 executables and overlays rebuild to the same SHA-1 as
the originals: the main executable, the field, battle and world modules, all
13 menus, the 7 minigames, the 289 battle effect files of `MAGIC/` and the
disc 3 boss file `SNOVA/LASBOSS3.BIN`. 8,034 of the 8,063 game functions are
C (99% of the instructions).

The 29 functions left in assembly were written by hand. No C compiles to
their bytes: they use trapping `add`, hand-placed GTE register moves, or
stack frames that GCC does not emit. Each has an equivalent C body under
`NON_MATCHINGS` for the native build. A differential test runs the original
instructions in an R3000 interpreter and the C body natively on the same
seeded inputs (`docs/native/difftest.md`).

Not counted above, and kept as assembly on purpose: the Psy-Q SDK code
linked into the main executable (184 segments, about 422 functions; the
native build uses PSY-Z in its place) and five small hand-written segments
that hold data in `.text`.

**Native build.** The C runs as a 32-bit Linux program on
[PSY-Z](https://github.com/Xeeynamo/psyz), which implements the PlayStation
libraries on SDL and OpenGL. 32-bit, because the game's data files hold
32-bit pointers that the code uses in place. Checked by scripted runs:

- New game through the Mako reactor, Sector 8, the train, the Sector 7
  slums, the bar and the Nibelheim flashback, driven by a walker that reads
  the field state (`tools/native/native-walk.py`).
- Every loadable field map (a sweep of all field ids; 20 ids are
  placeholders the PS1 cannot load either).
- Battles, the battle menu, limit breaks, and 288 of the 289 `MAGIC/`
  effect files on disc 1. `LASBOSS2.BIN` is loaded by no code;
  `LASBOSS3.BIN` runs from disc 3.
- Every menu overlay is in the native program; the item, magic, equip and
  status menus and name entry were checked by screenshots.
- The world map at all 64 entry points, world battles, and the five
  vehicles (Buggy, Tiny Bronco, Highwind, submarine, chocobo).
- The seven minigames.
- Full-motion video: the MDEC stream is decoded natively.

The field runs at 30 frames a second as on the PS1. Music and movie audio
go through PSY-Z and were not checked.

PSY-Z needs four patches for this game (drawing offset sign, `VSync(n)`,
`DpqColor`, texture page of textured polygons). They are in
`tools/psyz-ff7.patch`. The `tools/psyz` submodule points at the upstream
PSY-Z commit the patch applies to.

## Install

Clone with submodules:

```shell
git clone --recursive <this repository>
cd ff7-decomp
git -C tools/psyz apply ../psyz-ff7.patch   # for the native build
```

The toolchain runs in Docker. Build the image with the script, not with
`docker build .` (the script adds the packages the lint and native builds
need, and keeps `disks/` out of the build context):

```shell
tools/native/build-image.sh       # ff7-build:latest
tools/native/build-image-m32.sh   # ff7-build:m32, adds a 32-bit compiler
```

The build needs your own copies of the three discs. Put the three Redump
images of the US release in `disks/`:

```
disks/Final Fantasy VII (USA) (Disc 1).bin   SHA-1 1f890164ac4daeba07def64bb5b636bfaa1d3ab9
disks/Final Fantasy VII (USA) (Disc 2).bin   SHA-1 9b8456c661722b032e24f2596840b06ea5cbdd46
disks/Final Fantasy VII (USA) (Disc 3).bin   SHA-1 0d9614fcd1288bbff2c53e690c6f626d3ac28fd0
```

plus their `.cue` files. Then extract the data files:

```shell
tools/native/dk.sh "make disks"
tools/native/disc3-files.sh       # the disc 3 file the build also needs
```

## Usage

Matching build, lint and format, inside the container:

```shell
tools/native/dk.sh "make build"     # ends with one "<name>.exe: OK" line per overlay
tools/native/dk.sh "make lint"
tools/native/dk.sh "make format"
```

`dk.sh` is upstream's `tools/docker-build.sh` with `build/` and `expected/`
in Docker volumes, which makes a no-change build take seconds.

Native build and play:

```shell
tools/native/native32.sh            # builds build/psyz32
tools/native/play-native.sh         # plays it in a window, with sound
```

A DualSense or DualShock 4 works by position (Options is START, Create is
SELECT). On the keyboard: arrows, D circle, X cross, S triangle, Z square,
Enter START. F4 is full screen, Escape quits. `FF7_DISC=2` or `3` boots
another disc.

Debug options read by the native build (`src/pc/main.c`, `src/pc/drive.c`):

| Variable | Effect |
|---|---|
| `FF7_TRACE=1` | Logs game state, map, dialogs, player position and battle turns; `2` adds field script instructions, the state each field starts from and each field tick; each battle logs the seed of its random table, its random draws (`rnd`) and the count of libc `rand()` calls before it |
| `FF7_BOOT_BATTLE=<scene>` | Starts a battle from the first field |
| `FF7_BOOT_EVENT=1:1` | Starts on the world map; `12:<field>:<game>` starts a minigame |
| `FF7_BOOT_MAPS=<first>-<last>` | Changes the field map every few seconds (the field sweep) |
| `FF7_MOVIE_SKIP=1` | Skips field movies |
| `FF7_BG_SHOT=<dir>` | Saves each field map's first frame, background alone, with its state (`src/pc/bgshot.c`); `FF7_BG_SHOT_VRAM=1` adds its VRAM, `FF7_BG_SHOT_FULL=1` the same frame with models |

`tools/native/run-native.sh` runs the game offscreen with a debug server on
`127.0.0.1:8081` (`/screenshot`, `/vram`, `/input`, `/metrics`). The
scripted checks drive it: `native-trace.sh` and `native-walk.py` (story
routes), `native-fields.sh` (the field sweep), `native-battle-check.sh`,
`native-menu-check.sh`, `native-effects.sh` (battle effects),
`native-world.sh`, `native-movies.sh` and `boot-event.sh` (minigames).

The differential test of the hand-written functions:

```shell
tools/native/difftest/run.sh
```

## Repository layout

| Path | Holds |
|---|---|
| `src/main`, `src/field`, `src/battle`, `src/world`, `src/menu`, `src/magic`, `src/mini`, `src/ending`, `src/brom`, `src/dschange` | The game's C, by module |
| `src/pc` | The native layer: entry point, PS1 address mapping, movie decoder, stubs for Psy-Q functions PSY-Z lacks, generated wrappers that link each `MAGIC/` file and minigame into one program |
| `include` | Types and headers, with the Psy-Q SDK headers in `include/psxsdk` |
| `config` | The splat configuration and symbol lists of each overlay |
| `tools/native` | Build image scripts, the native build, play and run scripts, the scripted checks, the generators of `src/pc/magic` and `src/pc/mini`, the differential test |
| `tools/disc` | The disc inventory and sector table scripts |
| `tools/builder`, `tools/ninja` | The build system (upstream's, with local changes) |
| `tools/psyz` | PSY-Z, the native PlayStation library |

## Documentation

- `docs/SUBSYSTEM_MAP.md`: the source tree by subsystem, with entry points.
- `docs/ASSETS.md`: every data kind on the discs, the code that reads it and
  its C types. `docs/ASSETS_SECTOR_TABLES.md` ties the sector tables to file
  names.
- `docs/DISC_INVENTORY.md`: every code file on the three discs.
- `docs/NON_MATCHINGS_REVIEW.md`, `docs/NON_MATCHINGS_REVIEW_2.md`: reviews
  of the equivalent bodies against their assembly.
- `docs/native/native-forms.md`: code forms that match on the PS1 and fail
  natively, and their fixes.
- `docs/native/native-movies.md`: the native movie path.
- `docs/native/difftest.md`: the differential test and its results.
- `STYLE.md`, `CONTRIBUTING.md`: upstream's code style and contribution notes.

## Contributing

This fork takes no outside changes. It is not offered to upstream as a pull
request (see [How the work was done](#how-the-work-was-done)). To take part
in the decompilation itself, see the upstream project and its
`CONTRIBUTING.md`.

## License

GNU Affero General Public License v3.0 (`LICENSE`). The upstream project
added this licence on 2026-10-19, after the fork's base commit; `LICENSE` is
upstream's file, unchanged. The fork's own changes are under the same
licence.

*Final Fantasy VII* and its data belong to Square Enix. No game data is in
this repository, and the build needs your own disc images.
