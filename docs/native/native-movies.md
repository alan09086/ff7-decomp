# Native movies

The movie table is different on each disc. The id is the index in that disc's
`MINT/MOVIE_ID.BIN`, not a global file number. `OpcodeFuncPmvie` in
`src/field/field_opcodes.c` puts the byte operand in `eventCmdParam` and
requests `EVTCMD_LOAD_MOVIE`. `OpcodeFuncMovie` requests
`EVTCMD_PLAY_MOVIE`. `FieldUpdateMovieStream` in `src/field/field_camera.c`
passes the id to `SysMoviePlay` in `src/main/34F3C.c`.

`SysMovieLoadMovieSettings` in `src/main/34F3C.c` reads the current disc's
table. `SysMoviePlay` indexes its 20-byte records: the first word is a disc
sector, offset 0x10 is the frame limit, and offset 0x12 is the mode. Mode 0
streams from that sector; modes 2 and 3 load a file into memory. Mode 2 loops;
mode 3 stops. `CdOpMoviePlay` in the same file handles the modes.
`NativeInsertDisc` in `src/pc/main.c` selects a disc image and reloads its
movie table. File names are not used by `SysMoviePlay`.

## Run a movie

Run these from the repository root. For a second checkout, pass its slot
name to the single-movie script.

```sh
FF7_DISC=2 FF7_BOOT_MOVIE=20 tools/native/native-movie.sh test-20 cx-p2-movies
tools/native/native-movies.sh test-disc-2 2
```

The single-movie script also accepts the id as its fourth argument, after
`label`, `unit`, and an optional time limit in seconds. Without an id it
keeps the opening movie check. With an id it waits for that movie to finish,
takes shots during playback and checks that at least two lit shots differ.
It checks the stream start and stop for mode 0 and the field playback state
for modes 2 and 3. The result includes decoded frames and lost sectors;
lost sectors are `-` for memory movies. The batch builds once, runs the
movies in sequence, and writes a summary table. Each run has its own log and
contact sheet under `~/.cache/ff7-decomp/native/`.

`FF7_BOOT_MOVIE` waits until the field's first script update and any active
movie or event command finish. With `FF7_BOOT_MOVIE_FAST=1`, which
`native-movie.sh` sets with a movie id, the drive holds the field script's
movie lock from its first call, so the opening movie of NEW GAME ends at
once and a run takes about two minutes less. The opening itself is disc 1
id 53; `FF7_BOOT_MOVIE_FAST=0` keeps it before the selected movie. It temporarily stops field script updates
while it owns the movie command. NEW GAME selects disc 1, so the drive
inserts `FF7_DISC` before loading the requested entry and restores the
previous disc after playback. `FF7_MOVIE_SKIP` must be 0 for the drive; the
movie script sets it.

## Host stalls

The simulated drive head moves by the wall clock, at 150 sectors a second,
and only when the game calls the stream library. The ring holds 36 sectors,
240 ms of reading. On the PS1 the drive and the game run in step. Natively
the host can hold the game thread (other load, a slow read of the disc
image over NFS), and the head then filled the ring before the game ran
again: in the disc 1 run SMK.STR (id 25) decoded 32 of 35 frames and lost
7 sectors, and alone it decoded all 35 with none lost. The opening lost 12
and 32 sectors in two runs at a load of 7 to 8.

Two rules in `src/pc/movie_native.c` keep the PS1 timing. A gap of more
than 150 ms between two stream calls pauses the head for the excess. After
a gap of more than 100 ms a sector that finds the ring full waits for the
game instead of being lost. The longest gap in an opening run was 49 to 56
ms with no shots and 99 to 125 ms with a shot every 4 s, so play without a
stall does not reach the rules. The stop line counts the pauses: `S host
stalls, P ms paused, longest gap G ms`. The XA audio comes through PSY-Z's
own file handle, and the pause does not apply to it. Whether picture and
sound stay in step after a stall is not checked.

The rules cover short stalls. A host that runs slower for a long time can
still fill the ring: with another session's game at 300% CPU, EARITHDD.MOV
(disc 1 id 50) logged 104 stalls, 4,349 ms paused and 146 sectors lost, and
a rerun at a load of 3.8 decoded all 1,041 frames with none lost and no
stall. A loss with many stalls in its stop line is the host's; rerun it.

The test: stop the game process for 0.4 s five times, 10 s apart, during
the opening (`kill -STOP`, then `kill -CONT`). With `FF7_MOVIE_REALTIME=1`
(the old head) it decoded 1,774 of 1,789 frames and lost 111 sectors; with
the rules, 1,789 frames, none lost, 5 stalls, 1,310 ms paused (2026-10-29).

## Disc tables

The table below resolves each sector against `disks/manifests/sectors.tsv`.
The 145 records come from the three disc images at sector 126959, raw sector
offset 24. Their table SHA-1 values are, respectively,
`c0c2f59222edacc9fa3c9eba2c78350f6254cb85`,
`04ea4dd70889cf25d17c373331025fc8d4e4ee4c`, and
`548198db89c94ec087fc8012501018829427823b`. The source and previous
sector audit are in `docs/ASSETS_SECTOR_TABLES.md`, section 16. The same rows
are in `tools/native/native-movies.tsv`, which the scripts use for selection
and time limits.

Disc 2 ids 6 to 10 are three-byte `GDUMMY*.HTM` placeholders with a frame
limit of zero. They are table entries, not playable movies. The batch lists
them as skipped. A mode 2 movie loops in the game; the test drive stops it
after one loop. Memory movies do not use the CD stream and have no stream
start or stop line.

A memory movie draws only in the field made for it. In the opening field
the shots of `FSHIP2.BIN` (disc 1 id 0) showed that field's own background
(2026-10-28), so the script does not check a memory movie's picture. It
checks that the drive decoded at least the table's frame count: 45 of 44
for id 0 and 30 of 29 for `OPENMV.BIN` (id 19). Their pictures are still
to be checked in their own fields.

Checked on 2026-10-28: the opening (1,789 frames, 0 sectors lost), disc 2
id 11 (59 frames, 0 lost, 13 of 13 shots different), and disc 1 ids 0 and
19 (decoded only).

Disc 1, 2026-10-29 (`native-movies.sh all-d1 1`): every one of the 54 ids
decoded at least its table frame count with 0 sectors lost. Four needed a
rerun. SMK.STR (id 25), JUNON.STR (37) and EARITHDD.MOV (50) lost sectors
on a loaded host (see "Host stalls"). MONITOR.STR (29) was stopped by
mistake during its run.

Disc 2 (`all-d2`): the 56 playable ids pass; ids 6 to 10 are the
placeholders. RCKTHIT2.MOV (45) needed a rerun: at a load of 61 its run
ended before NEW GAME. JUNSEA.STR (43) decoded 59 of 59 frames with none
lost, and the script exited 3: the sea barely moves, and its check of
80x60 grey shots saw one distinct frame. At full size about 15% of the
pixels change between shots. PARASHOT.MOV (53) decoded 509 frames against
a table limit of 519: the file holds 508 frames (1 to 508), so the limit
lies past its end. It is the only such row on the three discs.

Disc 3 (`all-d3`): the 30 ids pass with no rerun.

So every playable movie on the three discs, 140 in all, decodes each frame
its file holds, up to its table limit, with 0 sectors lost.

| Disc | ID | File | Sector | Frames | Mode |
|---:|---:|---|---:|---:|---:|
| 1 | 0 | MOVIE/FSHIP2.BIN | 129252 | 44 | 2 |
| 1 | 1 | MOVIE/FSHIP2N.BIN | 129383 | 44 | 2 |
| 1 | 2 | MOVIE/D_ROPEGO.MOV | 129516 | 134 | 0 |
| 1 | 3 | MOVIE/D_ROPEIN.MOV | 131323 | 160 | 0 |
| 1 | 4 | MOVIE/U_ROPEIN.MOV | 133522 | 145 | 0 |
| 1 | 5 | MOVIE/U_ROPEGO.MOV | 135217 | 136 | 0 |
| 1 | 6 | MOVIE/GOLD2.MOV | 136664 | 195 | 0 |
| 1 | 7 | MOVIE/GOLD3.MOV | 138823 | 165 | 0 |
| 1 | 8 | MOVIE/GOLD4.MOV | 140742 | 479 | 0 |
| 1 | 9 | MOVIE/GOLD6.MOV | 146277 | 149 | 0 |
| 1 | 10 | MOVIE/GOLD5.STR | 148164 | 146 | 0 |
| 1 | 11 | MOVIE/BOOGUP.STR | 149654 | 59 | 0 |
| 1 | 12 | MOVIE/BOOGDOWN.STR | 150274 | 59 | 0 |
| 1 | 13 | MOVIE/JUNAIRU.STR | 150894 | 61 | 0 |
| 1 | 14 | MOVIE/JUNAIRD.STR | 151534 | 61 | 0 |
| 1 | 15 | MOVIE/JUNELEIN.STR | 152174 | 93 | 0 |
| 1 | 16 | MOVIE/JUNELEGO.STR | 153134 | 93 | 0 |
| 1 | 17 | MOVIE/JUNIN_IN.STR | 154094 | 108 | 0 |
| 1 | 18 | MOVIE/JUNIN_GO.STR | 155204 | 108 | 0 |
| 1 | 19 | MOVIE/OPENMV.BIN | 156314 | 29 | 3 |
| 1 | 20 | MOVIE/MKUP.STR | 156407 | 132 | 0 |
| 1 | 21 | MOVIE/NORTHMK.MOV | 157757 | 199 | 0 |
| 1 | 22 | MOVIE/MK8.STR | 160212 | 50 | 0 |
| 1 | 23 | MOVIE/ONTRAIN.MOV | 160732 | 189 | 0 |
| 1 | 24 | MOVIE/MAINPLR.MOV | 162667 | 195 | 0 |
| 1 | 25 | MOVIE/SMK.STR | 165026 | 35 | 0 |
| 1 | 26 | MOVIE/SOUTHMK.MOV | 165314 | 240 | 0 |
| 1 | 27 | MOVIE/PLREXP.MOV | 168209 | 228 | 0 |
| 1 | 28 | MOVIE/FALLPL.MOV | 170712 | 797 | 0 |
| 1 | 29 | MOVIE/MONITOR.STR | 178895 | 113 | 0 |
| 1 | 30 | MOVIE/BIKEGET.MOV | 180025 | 748 | 0 |
| 1 | 31 | MOVIE/MTNVL.STR | 187864 | 299 | 0 |
| 1 | 32 | MOVIE/MTNVL2.STR | 190884 | 170 | 0 |
| 1 | 33 | MOVIE/BRGNVL.MOV | 192614 | 199 | 0 |
| 1 | 34 | MOVIE/NVLMK.MOV | 194789 | 316 | 0 |
| 1 | 35 | MOVIE/NIVLSFS.MOV | 198348 | 299 | 0 |
| 1 | 36 | MOVIE/JENOVA_E.MOV | 202339 | 639 | 0 |
| 1 | 37 | MOVIE/JUNON.STR | 209507 | 480 | 0 |
| 1 | 38 | MOVIE/HIWIND0.MOV | 214327 | 282 | 0 |
| 1 | 39 | MOVIE/MTCRL.STR | 217326 | 58 | 0 |
| 1 | 40 | MOVIE/GOLD1.MOV | 217946 | 675 | 0 |
| 1 | 41 | MOVIE/BISKDEAD.STR | 225145 | 137 | 0 |
| 1 | 42 | MOVIE/BOOGDEMO.STR | 226545 | 488 | 0 |
| 1 | 43 | MOVIE/BOOGSTAR.STR | 231465 | 1170 | 0 |
| 1 | 44 | MOVIE/SETO.STR | 243995 | 142 | 0 |
| 1 | 45 | MOVIE/RCKTFAIL.MOV | 245435 | 510 | 0 |
| 1 | 46 | MOVIE/JAIROFLY.MOV | 251858 | 614 | 0 |
| 1 | 47 | MOVIE/JAIROFAL.MOV | 258385 | 227 | 0 |
| 1 | 48 | MOVIE/GOLD7.MOV | 260680 | 288 | 0 |
| 1 | 49 | MOVIE/GOLD7_2.MOV | 264311 | 344 | 0 |
| 1 | 50 | MOVIE/EARITHDD.MOV | 268502 | 1041 | 0 |
| 1 | 51 | MOVIE/FUNERAL.STR | 279413 | 539 | 0 |
| 1 | 52 | MOVIE/CAR_1209.STR | 284833 | 1072 | 0 |
| 1 | 53 | MOVIE/OPENINGE.MOV | 295563 | 1789 | 0 |
| 2 | 0 | MOVIE/FSHIP2.BIN | 129252 | 44 | 2 |
| 2 | 1 | MOVIE/FSHIP2N.BIN | 129383 | 44 | 2 |
| 2 | 2 | MOVIE/D_ROPEGO.MOV | 129516 | 134 | 0 |
| 2 | 3 | MOVIE/D_ROPEIN.MOV | 131323 | 160 | 0 |
| 2 | 4 | MOVIE/U_ROPEIN.MOV | 133522 | 145 | 0 |
| 2 | 5 | MOVIE/U_ROPEGO.MOV | 135217 | 136 | 0 |
| 2 | 6 | MOVIE/GDUMMY0.HTM | 136664 | 0 | 0 |
| 2 | 7 | MOVIE/GDUMMY1.HTM | 136665 | 0 | 0 |
| 2 | 8 | MOVIE/GDUMMY2.HTM | 136666 | 0 | 0 |
| 2 | 9 | MOVIE/GDUMMY3.HTM | 136667 | 0 | 0 |
| 2 | 10 | MOVIE/GDUMMY4.HTM | 136668 | 0 | 0 |
| 2 | 11 | MOVIE/BOOGUP.STR | 136669 | 59 | 0 |
| 2 | 12 | MOVIE/BOOGDOWN.STR | 137289 | 59 | 0 |
| 2 | 13 | MOVIE/JUNAIRU.STR | 137909 | 61 | 0 |
| 2 | 14 | MOVIE/JUNAIRD.STR | 138549 | 61 | 0 |
| 2 | 15 | MOVIE/JUNELEIN.STR | 139189 | 93 | 0 |
| 2 | 16 | MOVIE/JUNELEGO.STR | 140149 | 93 | 0 |
| 2 | 17 | MOVIE/JUNIN_IN.STR | 141109 | 108 | 0 |
| 2 | 18 | MOVIE/JUNIN_GO.STR | 142219 | 108 | 0 |
| 2 | 19 | MOVIE/OPENMV.BIN | 143329 | 29 | 3 |
| 2 | 20 | MOVIE/GREATPIT.MOV | 143422 | 499 | 0 |
| 2 | 21 | MOVIE/C_SCENE1.MOV | 149117 | 209 | 0 |
| 2 | 22 | MOVIE/C_SCENE2.MOV | 151820 | 177 | 0 |
| 2 | 23 | MOVIE/C_SCENE3.MOV | 154187 | 200 | 0 |
| 2 | 24 | MOVIE/FF_DAIKU.MOV | 156682 | 1067 | 0 |
| 2 | 25 | MOVIE/METEOSKY.MOV | 168362 | 258 | 0 |
| 2 | 26 | MOVIE/WEAPON0.MOV | 171849 | 434 | 0 |
| 2 | 27 | MOVIE/WEAPON1.MOV | 176608 | 299 | 0 |
| 2 | 28 | MOVIE/WEAPON2.MOV | 180367 | 374 | 0 |
| 2 | 29 | MOVIE/WEAPON3.MOV | 184742 | 449 | 0 |
| 2 | 30 | MOVIE/WEAPON4.MOV | 189869 | 179 | 0 |
| 2 | 31 | MOVIE/WEAPON5.MOV | 192236 | 659 | 0 |
| 2 | 32 | MOVIE/HWINDFLY.MOV | 199491 | 752 | 0 |
| 2 | 33 | MOVIE/PHOENIX.MOV | 207770 | 389 | 0 |
| 2 | 34 | MOVIE/NRCRL.MOV | 212009 | 282 | 0 |
| 2 | 35 | MOVIE/NRCRLB.MOV | 214842 | 129 | 0 |
| 2 | 36 | MOVIE/DUMCRUSH.MOV | 216897 | 344 | 0 |
| 2 | 37 | MOVIE/ZMIND11.STR | 221016 | 133 | 0 |
| 2 | 38 | MOVIE/ZMIND21.STR | 222366 | 133 | 0 |
| 2 | 39 | MOVIE/ZMIND31.STR | 223716 | 223 | 0 |
| 2 | 40 | MOVIE/GELNICA.MOV | 225966 | 300 | 0 |
| 2 | 41 | MOVIE/RCKTOFF.MOV | 229093 | 819 | 0 |
| 2 | 42 | MOVIE/WHITE2.BIN | 237812 | 29 | 2 |
| 2 | 43 | MOVIE/JUNSEA.STR | 237937 | 59 | 0 |
| 2 | 44 | MOVIE/RCKTHIT.MOV | 238557 | 210 | 0 |
| 2 | 45 | MOVIE/RCKTHIT2.MOV | 241476 | 385 | 0 |
| 2 | 46 | MOVIE/METEOFIX.MOV | 246203 | 369 | 0 |
| 2 | 47 | MOVIE/CANONON.MOV | 250450 | 669 | 0 |
| 2 | 48 | MOVIE/FEELWIN0.MOV | 257809 | 298 | 0 |
| 2 | 49 | MOVIE/FEELWIN1.MOV | 261336 | 163 | 0 |
| 2 | 50 | MOVIE/CANONHT1.MOV | 263535 | 383 | 0 |
| 2 | 51 | MOVIE/CANONHT2.MOV | 268006 | 206 | 0 |
| 2 | 52 | MOVIE/CANONH3F.MOV | 270565 | 275 | 0 |
| 2 | 53 | MOVIE/PARASHOT.MOV | 273948 | 519 | 0 |
| 2 | 54 | MOVIE/HWINDJET.MOV | 279067 | 282 | 0 |
| 2 | 55 | MOVIE/CANONHT0.MOV | 281908 | 211 | 0 |
| 2 | 56 | MOVIE/WH2E2.STR | 284739 | 645 | 0 |
| 2 | 57 | MOVIE/LOSLAKE1.MOV | 291219 | 235 | 0 |
| 2 | 58 | MOVIE/LSLMV.STR | 294178 | 111 | 0 |
| 2 | 59 | MOVIE/CANONH1P.MOV | 295066 | 105 | 0 |
| 2 | 60 | MOVIE/CANON.MOV | 296545 | 1155 | 0 |
| 3 | 0 | MOVIE/FSHIP2.BIN | 129252 | 44 | 2 |
| 3 | 1 | MOVIE/FSHIP2N.BIN | 129383 | 44 | 2 |
| 3 | 2 | MOVIE/D_ROPEGO.MOV | 129516 | 134 | 0 |
| 3 | 3 | MOVIE/D_ROPEIN.MOV | 131323 | 160 | 0 |
| 3 | 4 | MOVIE/U_ROPEIN.MOV | 133522 | 145 | 0 |
| 3 | 5 | MOVIE/U_ROPEGO.MOV | 135217 | 136 | 0 |
| 3 | 6 | MOVIE/GOLD2.MOV | 136664 | 195 | 0 |
| 3 | 7 | MOVIE/GOLD3.MOV | 138823 | 165 | 0 |
| 3 | 8 | MOVIE/GOLD4.MOV | 140742 | 479 | 0 |
| 3 | 9 | MOVIE/GOLD6.MOV | 146277 | 149 | 0 |
| 3 | 10 | MOVIE/GOLD5.STR | 148164 | 146 | 0 |
| 3 | 11 | MOVIE/BOOGUP.STR | 149654 | 59 | 0 |
| 3 | 12 | MOVIE/BOOGDOWN.STR | 150274 | 59 | 0 |
| 3 | 13 | MOVIE/JUNAIRU.STR | 150894 | 61 | 0 |
| 3 | 14 | MOVIE/JUNAIRD.STR | 151534 | 61 | 0 |
| 3 | 15 | MOVIE/JUNELEIN.STR | 152174 | 93 | 0 |
| 3 | 16 | MOVIE/JUNELEGO.STR | 153134 | 93 | 0 |
| 3 | 17 | MOVIE/JUNIN_IN.STR | 154094 | 108 | 0 |
| 3 | 18 | MOVIE/JUNIN_GO.STR | 155204 | 108 | 0 |
| 3 | 19 | MOVIE/OPENMV.BIN | 156314 | 29 | 3 |
| 3 | 20 | MOVIE/LAST4_2.BIN | 156407 | 19 | 2 |
| 3 | 21 | MOVIE/LAST4_3.BIN | 156506 | 19 | 2 |
| 3 | 22 | MOVIE/LAST4_4.MOV | 156629 | 449 | 0 |
| 3 | 23 | MOVIE/LASTMAP.BIN | 161972 | 57 | 2 |
| 3 | 24 | MOVIE/LASTFLOR.MOV | 162081 | 119 | 0 |
| 3 | 25 | MOVIE/ENDING01.MOV | 163608 | 850 | 0 |
| 3 | 26 | MOVIE/ENDING3E.MOV | 172631 | 1319 | 0 |
| 3 | 27 | MOVIE/FCAR.STR | 186367 | 1072 | 0 |
| 3 | 28 | MOVIE/WHITE2.BIN | 197117 | 29 | 2 |
| 3 | 29 | MOVIE/ENDING2E.MOV | 197242 | 7896 | 0 |
