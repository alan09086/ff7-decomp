# Differential test of the hand-written functions

Some functions were hand-written assembly in the original. C can never match
them, so the PS1 build keeps their `INCLUDE_ASM` line, and the native build
compiles an equivalent body under `#ifdef NON_MATCHINGS` instead. No SHA-1
check proves such a body; this differential test checks them instead. Since 2026-10-23 unmatched compiled
rows may also keep equivalent C under `NON_MATCHINGS` after a differential test passes,
including callers once their calls have stubs.

The test runs the original MIPS bytes of one function in an interpreter, runs
the C body natively on the same inputs, and compares the results.

## Build and run

    tools/native/difftest/run.sh                    every case, 2000 trials each
    tools/native/difftest/run.sh func_800D32B4      one function (all its cases)
    tools/native/difftest/run.sh -n 10000 -s 7 func_8001C3CC:overlap
    tools/native/difftest/run.sh -t 3967 -s 2 -v func_800A3534    one trial, verbose
    tools/native/difftest/run.sh -T                 the interpreter's own checks
    tools/native/difftest/run.sh -M                 the mutants (see below)

From a second checkout, give its slot and tree, and the first checkout's
`dk.sh` (a second checkout without submodules borrows them):

    export FF7_SLOT=<name> FF7_TREE=<second checkout>
    FF7_DK=<first checkout>/tools/native/dk.sh tools/native/difftest/run.sh

`run.sh` runs in the `ff7-build:m32` image through `dk.sh`. It needs a matching
build in the slot first (`build/us/*.exe` in the slot's build volume). It builds
everything into `build/difftest/` in that volume and runs
`build/difftest/difftest`. A full build and run of 2000 trials per case takes
about 12 s on a 16-thread desktop; 5000 trials per case take about 25 s.

`DIFFTEST_FIX_DPQCOLOR=1 tools/native/difftest/run.sh` links a correct
DpqColor ahead of PSY-Z's (finding 6). With the PSY-Z patch in
`tools/psyz-ff7.patch` applied, PSY-Z's own DpqColor is correct, and the default
gives the same result.

`DIFFTEST_BODY_CFLAGS=-O2 tools/native/difftest/run.sh` builds the C bodies at
`-O2`. The native build compiles them at `-O0` (CMake with no build type), so
`-O0` is the default. A result that changes at `-O2` points at undefined
behaviour in a body. On 2026-10-20 all results were the same at both levels.

## Files

| File | What it does |
|---|---|
| `r3000.c`, `r3000.h` | The interpreter: MIPS I integer instructions, branch and load delay slots, HI/LO, the R3000 results of a division by zero, and the overflow and address error exceptions. A call (`jal`, `jalr`, `bltzal`, `bgezal`) runs the original callee when the case allows its address range, and stops the run otherwise unless the case names a call stub. |
| `gte_glue.c` | COP2 for the interpreter: the PSY-Z GTE (`Psyz_GteDataRead/Write`, `Psyz_GteCtrlRead/Write`, `Psyz_GteCommand`), plus data registers 28 to 31 (IRGB, ORGB, LZCS, LZCR) and the SXYP push, which PSY-Z's register endpoints do not have. |
| `harness.c` | Maps PS1 RAM (2 MB at 0x80000000) and the scratchpad (0x1F800000) with `MAP_FIXED_NOREPLACE`, loads the overlays, runs the trials and prints the results. |
| `cases.c` | One row per case: the function's address, its first word (a check that the right bytes are loaded), the input generator, the native call, and for packet builders the compare of the two packet layouts. |
| `fix_dpqcolor.c` | `DIFFTEST_FIX_DPQCOLOR=1`: DpqColor as the PS1 library has it, linked ahead of PSY-Z's (finding 6). |
| `selftest.c` | `-T`: 9193 checks of the interpreter with short instruction sequences (lwl/lwr/swl/swr at every alignment, load delay, HI/LO, division by zero, the trapping add/addi/sub, calls). |
| `calls.c`, `stubs.def`, `redirect.py` | Per-case call streams and logs; generated native recorders and object redirects. |
| `call_fixture.c` | A synthetic caller with a deliberately wrong same-file callee, used to verify the redirect and the call mutants. |
| `calling_cases.inc`, `condor_frame_cases.inc`, `condor_input_cases.inc`, `magic_calling_cases.inc`, `magic2_calling_cases.inc`, `menu_cases.inc`, `reward_menu_cases.inc`, `deadsef_cases.inc`, `submar_cases.inc`, `layout_*.inc` | Question-29 caller cases, packet and local rectangle comparisons, and native layout offsets compiled with their bodies. |
| `extract.py` | Writes the guarded bodies of a file that the native compiler cannot build whole (submar.c has MIPS inline assembly in other functions). |
| `run.sh` | Builds and runs it. |

Where the C bodies come from. `run.sh` passes each source file through
`tools/str` and compiles it with the native build's flags (`CMakeLists.txt`,
`ff7_configure`) plus `-ffunction-sections`, and the link keeps only the
functions under test (`--gc-sections`). `battle2.c`, `1C0EC.c`, `world.c`, `world2.c`,
`field_model.c`, `chocobo_model.c`, `highway_model_gte.c` and
`src/pc/gte_native.c` (`GteNativeLdsxy3`), `14C70.c` and `field_kawai_char_model.c` compile whole.
For `submar.c`, `condor.c`, `hmoon.c`, `satan.c`, `nanntoka.c`, `lgirl.c`, `phoenix.c`, `tifa.c`, `deadsef.c`, `1F6B4.c` and `mgicmenu.c`, `extract.py` writes the file's prelude
(every line before its first function) and the selected guarded bodies. The caller overlays need
extraction because other overlays define the same function names.
It also includes directly referenced static inline helpers and simple extern declarations from later in the file.
It leaves out `psxsdk/libc.h`; the native headers supply the host libc prototypes. The bodies are never
copied by hand. Data that a body reads (`LIBGTE_RATAN_ratan_tbl`,
`D_800AD40C`, `D_800AE8D0`, ...) is linked at its PS1 address with `--defsym`,
from `config/symbols.*.txt` or from a `D_<address>` or `func_<address>` name. The latter supplies the callback address passed to `BattleEffectRegister`; it does not execute the callback. The loaded overlay
has the original bytes there.

## What one trial does

1. Restore the loaded image: `main.exe` at 0x80010000 and the function's
   overlay at its `vram_start`, both from `build/us/` (their SHA-1 is checked by
   the matching build).
2. Fill the inputs from the trial's seed: the argument registers, the memory
   the function reads (in a test area at 0x80180000, the overlay's own data, or
   the scratchpad), and all 64 GTE registers. The other CPU registers get random
   values, so a function that reads a register it did not set gets garbage.
   Some generators run edge values first (the zero vector, every pair of 14
   edge values for ratan2).
3. Save the input state: RAM, scratchpad, GTE.
4. Run the original from its address with `$ra` at one sentinel address and
   `$at` at another, until the pc reaches a sentinel. The four clip tests
   leave through `jr $at`; their result is 1 for that exit and 0 for `jr $ra`,
   which is what their C bodies return.
5. Save the result, restore the input state.
6. Call the C body with the same arguments, under a SIGSEGV/SIGFPE/SIGBUS/SIGILL
   guard.
7. Compare: the return value (when the case has one), RAM from 0x80000000 to
   0x801FF000 (the 4 KB above is the interpreter's stack), the scratchpad, and
   all 64 GTE registers as COP2 reads them, and the recorded call logs.

A case name with a suffix is the same function with other inputs or another
compare: `:nogte` leaves the GTE registers out, `:ctrl` compares the GTE
control registers 0 to 30 only (the matrices, vectors and offsets, not FLAG),
`:overlap`, `:unaligned` and `:negative` use other inputs.

Each line of output:

    PASS func_800D32B4  trials=2000 compared=2000 covered=40/40
    FAIL func_800A3534  trials=2000 compared=2000 covered=48/48 differ=1
         first difference, trial 10: the C body raised signal 8 ...; inputs: y=0 x=-2147483648

- `compared`: the trials that reached the comparison.
- `covered`: the instructions of the original that ran in at least one trial.
- `original-traps`: trials where the original raised an overflow or address
  error exception. The C body cannot trap, so these trials are counted and not
  compared. The line shows the first such input.
- `not-run`: trials the interpreter could not finish (a call, a bus error, an
  unknown instruction). They make the line FAIL: the test proved nothing there.

`-t <trial>` with the same `-s <seed>` runs one trial again; `-v` prints every
trial.

The mutants (`-M`) are fifteen wrong native calls: the wrong column flip, a
stray GTE data write, an inverted clip result, a copy one byte short, ratan2
with the arguments swapped, one packet byte changed, a packet builder that
does nothing, a stray scratchpad write, a field packet payload or link changed,
one wrong argument to a stubbed callee, one skipped call, a Condor sprite payload or ordering-table link changed,
and a wrong native LZCR result or LZCS write. Each must FAIL, at least one for each
kind of comparison. A harness change that makes a mutant PASS has made a hole.
The do-nothing mutant also measures the generator: it differs in 1704 of 2000
trials, so in 1704 trials the original wrote a packet or a global.

## GPU packets

PSY-Z gives a primitive tag 8 bytes (`P_TAG` is `addr` and `len` as two
`u_long`); the PS1 tag is one word, a 24-bit link and an 8-bit length. An
ordering-table entry is a full pointer natively: 4 bytes apart where the body
indexes the table as `u_long*`, 8 bytes apart where it indexes `OT_TYPE*`. So a
body that builds packets writes another layout by design, and the caller's
table has another size.

For such a function the generator lays out the inputs twice: a PS1 table and
packet buffer for the interpreter, a native table and packet buffer for the C
body, with the same content (`gen_packet_buffers`). `check_packets` then
compares them in translation: every table entry (a PS1 link to a packet maps
to the same packet in the native buffer, any other link to its RAM address),
every packet tag (link and length), every payload byte, and the next free
packet that the function returns. It then copies those ranges across, so the
byte compare checks all other memory. The native sizes come from `sizeof` in
`gte_glue.c` (POLY_FT4 and POLY_GT3 are 0x2C in the 32-bit build; the comments
in PSY-Z's `libgpu.h` give the 64-bit sizes for some types).

That compare assumes one packet size per function. For a function that writes
packets of several types into one buffer (func_800D7D3C: POLY_FT3 and POLY_FT4;
func_800D29D4: also POLY_G3 and POLY_G4), `check_packet_walk` walks both
buffers by the tag lengths (a PS1 packet is 4 + 4 * len bytes, a native one
8 + 4 * len) and maps each PS1 packet to its native twin. Both buffers start
filled with one byte value, so a byte that neither side writes is equal in
both layouts.

## Calls

A case can give an address range (`call_lo`, `call_hi`) where calls run in
the interpreter: the original callee runs on its original bytes, and the
native body calls the callee's C body. func_800D7D3C calls the clip tests
func_800D8304 and func_800D83A4, which return through `$at` as they do on the
PS1. func_800D29D4 calls the three flips and two clip tests. A call outside the range needs a case stub; otherwise it stops the run
(`not-run`). Unlisted BIOS addresses and functions that touch hardware cannot
run by accident. A taken `bltzal` or `bgezal` follows the same rule; an untaken
branch links `$ra` but does not invoke a callee.

## Call stubs (2026-10-23)

A case appends `stubs`, `nstubs` and an optional `normalize_call` hook to its
`Case` row. Each `CallStub` names a symbol and PS1 address, its argument word
count (up to 12), whether `$v1` is a return value, and an optional effect.
`stubs.def` names the native source, symbol and argument count for the same
callee. Add a row there when adding a stubbed callee.

After the call delay slot and its pending load, the interpreter records the
callee address and the declared arguments: `$a0` through `$a3`, then words at
`$sp + 0x10` onward. Undeclared argument registers have no C argument and are
ignored. Calls into `call_lo`/`call_hi` take precedence and run original bytes;
keep those callees out of the case's stub list. Unknown calls still stop.

Each trial seeds two identical call streams independently of the input
stream. A call consumes two return words and one effect seed. `$v0` gets the
first word; `$v1` gets the second when requested. A nonzero `return_mask`
restricts the first word, then `return_bias` shifts its domain. The interpreter
fills `$at`, `$a0` through `$a3`, `$t0` through `$t9`, HI and LO with seeded
garbage, and fills `$v1` with garbage when it is not a return. The native
recorder consumes the same stream words. Both sides then return to the caller.

An effect has signature `void effect(const uint32_t* args, uint32_t seed)`.
It runs on both sides and may write through arguments or change the GTE.
Without an effect, the stub writes no game memory. `AddPrim` updates its mode
packet and table link in each layout, so later sprite links depend on it.
`RotAverage4` fills its six
output words with seeded values. Its return stream is masked to a valid table
depth; the `rsin` stream covers -4096 through 4095. These stand-ins test the
caller and its use of outputs; they do not prove the real callee is correct.

Native redirect. `redirect.py` changes each configured symbol on its body
object to `dt_stub_<symbol>` with `objcopy --redefine-sym`, then weakens any
definition of that name. The generated recorder defines that name strongly.
This changes both call relocations and same-file definitions. An extracted
entry point can bypass the redirect in its own object while calls from another
extracted object still use its recorder. Condor's tile-renderer case tests its
real C body this way; the frame-renderer case stubs calls to it. The strong
recorder wins even when the original callee is in the caller's source file.
The body build disables inlining and IPA constant/side-effect inference, so
the compiler retains those call relocations. Other objects, including PSY-Z's
real callees, keep their names. `--wrap` alone would miss same-file definitions.
`calls:control` proves the redirect with a same-file callee whose real return
is deliberately wrong, six argument words, and two successive seeded returns.

The call log comparison checks count, order, callee and every declared argument
before the ordinary comparisons. A failure identifies the first unequal call
and argument, or the first missing call. Overflow of the 4096-record limit
fails the test. `mutant:call-argument` changes an argument without changing the
return stream; `mutant:call-skip` omits the second call. Each fails all 2000
trials. `-M` catches all nineteen mutants. `-T` checks stubbed `jal`, `jalr`, taken
`bltzal`/`bgezal`, an untaken branch, delay slots, stack arguments, seeded
returns/effects, preserved registers, clobbers, and log failures.

GPU pointers need the same translation as the existing packet comparisons.
These two cases supply native buffers in their native layouts. Their call
normalizers map only known packet fields, mode indices and table entries to
PS1 addresses. The effects still receive the actual pointers. Packet tags,
every payload byte, tables, final pointers and all remaining RAM are compared;
only validated translated ranges are hidden from the raw byte comparison.

## What it cannot test yet

- Calls into the BIOS and hardware registers (0x1F801000 and up, a bus error
  now). None of the rows tried makes one.
- The four 168 instruction model routines (FieldModelPrepareRender and its
  copies) still need input generators and case-specific packet-call stubs.
  The call recorder now supports them; their cases are not implemented.
  Running their real packet callees also needs inputs for eight primitive types.
- Stub wrappers support up to twelve 32-bit integer or pointer argument words,
  with an optional two-word integer return. Float, aggregate and variadic ABIs
  need separate wrappers. Stubs test the caller under configured outputs;
  hardware behavior and the real callee remain outside that test.
- The bone generator (`gen_bones`) builds random skeletons and animations
  with valid offsets. It does not use real models from the disc.
- The GTE model. Both sides run PSY-Z's GTE, so a PSY-Z error that both share
  is invisible. GTE timing is not modelled: a command's results are there at
  once. psx-spx says the CPU waits when it reads a result of a command that
  has not ended, so the result should be the same; not checked.
- CPU registers. The C body has none, so only the return value is compared. A
  caller in hand-written code that reads `$v1` or `$t0` after the call is not
  covered. Today every caller of these functions is C in the native build.

## Results (baseline 2026-10-20; leaf additions 2026-10-23)

The baseline covers 29 HAND rows (the hand-written functions of all overlays) and one control case.
Four leaf rows were added on 2026-10-23.
Trial counts are from the default run (seed 1, 2000 trials per case); seeds 2
and 3 at 5000 trials per case gave the same results.

| Row | Overlay | Insns | Result |
|---|---|---|---|
| BattleModelFlipR12R22R32 | battle | 21 | PASS, 1634 compared. 366 trials trap in the original (R12 or R32 is -32768: `add` overflows). |
| BattleModelFlipR13R23R33 | battle | 22 | PASS, 1797 compared. 203 trials trap in the original (R13 or R33 is -32768). |
| BattleModelFlipR11R21R31 (control, not HAND) | battle | 23 | PASS, 2000. |
| func_800D32B4 | battle | 40 | PASS, 2000 (692 of them the `jr $at` exit). |
| func_800D8304 | battle | 40 | PASS, 2000. |
| func_800D3354 | battle | 49 | PASS, 2000. |
| func_800D83A4 | battle | 49 | PASS, 2000. |
| func_800D1530 | battle | 1026 | PASS, 2000 (1024 nops; the body is empty). |
| BattleEffectSpriteAdd | battle | 77 | PASS, 1995 compared, packets in both layouts. 5 trials trap in the original (`add` of the packed corner words overflows for large y). |
| func_800D4D90 | battle | 134 | PASS, 1987 compared, 0 to 6 packets a trial. 13 trials trap in the original (`add` of the packed u/v words, for v from 0x8000 up). |
| func_800D7D3C | battle | 370 | FAIL, 253 of 1878 compared: finding 6 (PSY-Z's DpqColor). PASS, 1878, with `DIFFTEST_FIX_DPQCOLOR=1`. 122 trials trap in the original. The clip tests run as callees; 1344 trials draw at least one packet. |
| func_800D29D4 | battle | 568 | FAIL, 1048 of 1942 compared: finding 6. PASS, 1942, with `DIFFTEST_FIX_DPQCOLOR=1`. 58 trials trap in the original (in the flips, and `add` of packed words). The flips and clip tests run as callees. |
| FieldModelPrepareRender | field | 168 | Not tried: a call, model structures. |
| FieldModelAnimCalcMtrxs | field | 562 | FAIL, 1816 of 2000, on the GTE data registers only: finding 3. PASS, 2000, on the GTE control registers (`:ctrl`). |
| func_8001C3CC | main | 26 | PASS, 2000, buffers that do not overlap. FAIL, 582 of 2000, buffers that overlap: see finding 2. Unaligned buffers: 598 compared PASS, 1402 trap in the original. |
| func_800A3534 | submar | 48 | FAIL, 1 of 2000: finding 1. |
| func_800A9914 | submar | 48 | FAIL, 1 of 2000: finding 1 (the body calls func_800A3534). |
| func_800A35F4 | submar | 64 | FAIL, 2000 of 2000, on the GTE registers only: finding 3. PASS, 2000, without the GTE. |
| func_800A99D4 | submar | 64 | The same as func_800A35F4. |
| func_800A9FD0 | submar | 108 | The same as func_800A35F4. |
| func_800AE534 | chocobo | 168 | Not tried: a call, model structures. |
| func_800AF11C | chocobo | 562 | FAIL, 1787 of 2000, on the GTE data registers only: finding 3. PASS, 2000, on the GTE control registers (`:ctrl`). |
| func_800B12B0 | highway | 168 | Not tried: a call, model structures. |
| func_800B1E98 | highway | 562 | FAIL, 1791 of 2000, on the GTE data registers only: finding 3. PASS, 2000, on the GTE control registers (`:ctrl`). |
| func_800BCA78 | world | 45 | PASS, 2000, nearDepth >= 0. Not run for nearDepth < 0: finding 4. |
| func_800BCB2C | world | 47 | PASS, 2000. |
| func_800BCECC | world | 150 | FAIL, 2000 of 2000, on the GTE registers only: finding 3. PASS, 2000, without the GTE (587 of them inside the triangle). |
| func_800BCBE8 | world | 185 | PASS, 2000, POLY_GT3 packets into an `OT_TYPE` table through D_800BD130. |
| WmUpdateModelPacket2 | world | 168 | Not tried: a call, model structures. |
| WmCalculateBoneMatrixes | world | 562 | FAIL, 1779 of 2000, on the GTE data registers only: finding 3. PASS, 2000, on the GTE control registers (`:ctrl`). |
| func_80015668 | main | 210 | PASS, 2000 seed 1 and 5000 seed 2; 209/210 covered, no traps or not-run. Equivalent body retained. |
| func_801B0060 | deadsef | 865 | FAIL without depth cue: 1176/2000 seed 1 and 2928/5000 seed 2 differ; 809/865 covered. With depth cue: PASS both runs, 849/865 covered. Assembly restored on 2026-10-23; superseded by the zero-initialised form below. |
| KawaiGradientColor | field | 903 | PASS, 2000 seed 1 and 5000 seed 2; 871/903 covered, no traps or not-run. Equivalent body retained. |
| KawaiSetColorToPartPktsBelowLvl | field | 1587 | PASS, 2000 seed 1 and 5000 seed 2; 1587/1587 covered, no traps or not-run. Equivalent body retained. |

Of the baseline, 25 of 29 HAND rows were tried, 4 not tried (the 168 instruction model routines). Every tried case ran every
instruction of its original (`covered` equals the instruction count), except
`func_800BCA78:negative`, which stops at the bus error.

Findings. These are results; no body in `src/` was changed.

1. `func_800A3534` and `func_800A9914` (ratan2), y = 0 and x = -2147483648:
   the C body divides 0 by 0 and the native program stops with SIGFPE. |x|
   stays negative, so the swap makes the divisor |y| = 0. The original's `div`
   has no zero check and gives the R3000 result: it returns 0x600. Only this
   input pair fails.
2. `func_8001C3CC` (copy), destination 4, 8 or 12 bytes after the source: the
   original loads four words and then stores four, so each 16-byte block is
   copied as it was; the C body stores each word before it loads the next, so
   a store overwrites source bytes not yet read. All 582 differences have
   dst - src in {4, 8, 12}. A destination before the source, or 16 or more
   bytes after it, gives the same result. Whether a caller passes such buffers
   is unknown.
3. `func_800A35F4`, `func_800A99D4`, `func_800A9FD0` and `func_800BCECC`
   leave the GTE registers as they were; the originals change them (IR0 to
   IR3, MAC1 to MAC3, LZCS, and for `func_800A9FD0` two rows of the light
   matrix, for `func_800BCECC` the rotation matrix diagonal words R11R12,
   R22R23 and R33). The values in memory and the return values are the same.
   A caller that reads the GTE after the call sees other values natively. For
   `func_800BCECC` that means the rotation matrix: a caller that sets the
   matrix before the call and uses it after gets the old matrix natively and
   a clobbered one on the PS1. The `:ctrl` cases split the two kinds:
   `func_800A35F4` and `func_800A99D4` differ in the data registers and FLAG
   only (PASS on `:ctrl`); `func_800A9FD0` and `func_800BCECC` also differ
   in control registers (FAIL on `:ctrl`). The four 562 bone routines leave
   other values in the data registers (IR0 and others) and the same control
   registers (PASS on `:ctrl`); the bone matrices in the scratchpad and in
   partMatrices are the same.
4. `func_800BCA78` with nearDepth < 0: on the first pass the original reads
   `$t6` before it is set and adjusts the vertex before the first one, at
   0x1F7FFFFA, outside the scratchpad. The interpreter stops there with a bus
   error. The C body skips the first pass (`i != 0`), as its comment says.
5. The flips with -32768 in a flipped entry, `func_8001C3CC` with an
   unaligned buffer of 16 bytes or more, and the two sprite functions with
   packed coordinates that overflow raise an exception in the original
   (overflow, address error). The C bodies return -32768, copy the bytes, or
   wrap.
6. PSY-Z's `DpqColor` (`tools/psyz/psyz/src/psyz/libgte.c`, line 2612 on
   2026-10-20) runs `DPCS(0x1000784A)`. That word is the bytes of the dpcs
   instruction (`10 00 78 4A`) read in the wrong order: it gives sf=0 and
   lm=1. The instruction is 0x4A780010, sf=1 and lm=0, which is what PSY-Z's
   own `Psyz_GteDpcs` passes (`DPCS(0x0780010)`). So natively every DpqColor
   result is not shifted down by 12: MAC1 is 4096 times the PS1 value (trial
   0 of func_800D29D4: original 00018FE8, C 18FE8000) and the colour bytes
   saturate. With a correct DpqColor (`fix_dpqcolor.c`) both model routines
   PASS at seeds 1, 2 and 3. The native battle models with depth cue
   (`MODEL_DEPTH_CUE`) and the fourth colour of every Gouraud quad get wrong
   colours. This is a PSY-Z bug, outside `src/`; the fix is one constant.
   Fixed on 2026-10-28 by a local PSY-Z patch (`tools/psyz-ff7.patch`).

## Leaf bodies (2026-10-23)

Three equivalent bodies now compile under `NON_MATCHINGS`; the PS1 build keeps
all four assembly functions. The two field routines use SDK GTE macros instead
of the drafts' custom MIPS assembly. Their packet colour offsets account for
the native tag's extra word. The EXP routine uses the separately defined native
EXP globals rather than reaching before or after `D_80075D14`.

The field generator covers all eight polygon types, zero to thirty vertices,
all vertex-loop remainders, both packet buffers, active and inactive packets,
random GTE states, bounded transforms, and all eight below-level flag combinations.
The gradient range is nonzero and excludes -1; division traps are outside these
cases. The original gradient span is 903 words (0x800B8CF0–0x800B9B08 inclusive).
The inherited 896/895 draft counts describe an earlier target; they do not count
the adapted C body. The unvisited gradient instructions are division-trap paths.
The EXP generator includes empty and absent party IDs, all character slots,
zero ticks, finish and hide flags, the level cap, equal thresholds, and a
fractional increment that reaches the next threshold. It uses bounded XP values.

The harness binds the three defined EXP control globals and
`g_FieldPrimitiveBufferIndex` to their PS1 addresses with `--defsym`. Otherwise
the C bodies read host globals while the interpreter reads mapped RAM. The
field packet comparison checks both complete buffers, including unchanged
payloads and tags, before normalizing their different layouts. Two added mutants
change a field payload byte and a field link to check this comparison.

`func_801B0060` reads an uninitialized local colour at PS1 stack offset 8 when
`MODEL_DEPTH_CUE` is clear and an FT3 reaches the emission path. The interpreter's
initial stack is zero; native uninitialized stack contents differ. In the 2026-10-23 cases
the restored row had no active case because its candidate body stayed outside `src/`.
Depth-cue passes alone do not prove the no-depth-cue path. The zero-initialised form below
records the approved initialization and activates both cases.

## Estimate for all 29 rows

25 rows have a result now. The 4 left are the 168 instruction model
routines. Low confidence:

| Step | Rows it opens | Estimate | Why |
|---|---|---|---|
| A recorded callee | the four 168 routines (FieldModelPrepareRender, chocobo func_800AE534, highway func_800B12B0, world WmUpdateModelPacket2) | 0.5 session, original estimate | The call infrastructure is implemented as of 2026-10-23. The rows still need part generators, recorder declarations and cases. An effect can also capture GTE control registers in compared memory. |
| The packet functions run as callees | the same four, with their packets | 1 session or more | The callees write eight primitive types; `check_packet_walk` can walk them, but the part generator must build valid vertices, polygons and texture data. The callees are not HAND rows, so this is extra coverage. |

Total: about 0.5 session for the 4 rows, plus 1 session for the callees.
Measured in this session (2026-10-20, one builder, about 60 minutes in
all): the interpreter and the harness came first; each leaf
row with flat inputs took 5 to 15 minutes, the packet compare about 10, each
model renderer with calls and mixed packets about 15, and the bone generator
about 20 for the first routine and 5 for the three copies.

## Caller results (2026-10-23)

Both source bodies remain under `NON_MATCHINGS`; the PS1 build uses the original
assembly. The candidate text counts are 274/274 and 179/179; raw `fdiff` counts
also include relocation records (306/306 and 188/190 respectively).

| Case | Seed 1, 2000 trials | Seed 2, 5000 trials | Scope |
|---|---|---|---|
| func_800A46E4 | PASS; 2000 compared; 271/274 covered; not-run 0; 7250 calls | PASS; 5000 compared; 271/274 covered; not-run 0; 18010 calls | Scroll X 0..255, Y 0..511; the first 512 trials enumerate Y boundaries. AddPrim records mode calls and updates the mode/table links. Sprite and mode links, lengths and payloads compare in the two layouts. |
| func_801B05E8 | PASS; 2000 compared; 179/179 covered; not-run 0; 894000 calls | PASS; 5000 compared; 179/179 covered; not-run 0; 2235000 calls | Zero and signed wave amplitudes; 255 packets per trial; rsin returns signed seeded values; RotAverage4 records ten arguments and fills six output words. |

Condor's uncovered instructions are 0x800A4938, 0x800A4968 and 0x800A4A50.
The wrapped-row limit is `(firstRow & 0xF0) - 0x20`, at most 0xD0, so its
0xE0 clamp and the two wrapped-row 0x1F0 corrections cannot execute.

The baseline 42 cases retain their documented results: 26 PASS and 16 FAIL,
including the known GTE, overlap, ratan2, negative-depth and DpqColor findings.
The three leaf cases, the call control and the five MAGIC and mini-game callers add nine PASS cases.


### Three MAGIC callers

The guarded bodies in `satan.c`, `nanntoka.c` and `lgirl.c` compile natively;
the PS1 build keeps the original assembly. Their candidate/original text counts
are 222/244, 343/343 and 347/345. Counts exclude relocation records. The Satan
body uses the existing `D_801C8468` table address, without a second alias extern.
LGirl keeps the existing variable-length `NightQueue` declaration and uses the
original 0x38-byte allocation stride.

| Case | Seed 1, 2000 trials | Seed 2, 5000 trials | Scope |
|---|---|---|---|
| func_801B4B98 | PASS; 2000 compared; 244/244 covered; not-run 0; 7140 calls | PASS; 5000 compared; 244/244 covered; not-run 0; 17227 calls | Pause and frame boundaries, effect cursors 0..31, initial motion indices 0..7, up to eight motion slots. ApplyMatrixSV, ApplyMatrixLV and VectorNormal fill seeded outputs derived from their inputs. BattleEffectRegister returns slots 32..63; the queue call is recorded. |
| func_801B0240 | PASS; 2000 compared; 331/343 covered; not-run 0; 3456000 calls | PASS; 5000 compared; 331/343 covered; not-run 0; 8640000 calls | All 840 particles and 15 vector offsets. rand covers 0..32767; GetTPage covers 16 bits; ReadGeomScreen covers -32768..32767; ReadGeomOffset writes signed edge coordinates. Every particle field and untouched padding compares. |
| func_801B0270 | PASS; 2000 compared; 345/345 covered; not-run 0; 32946 calls | PASS; 5000 compared; 345/345 covered; not-run 0; 83613 calls | Pause and frame boundaries, two queues, capacities 1..8, empty and populated trails, negative trail indices, signed motion fields and sprite counts 0..255. Matrix stubs fill seeded outputs; queue stubs update valid headers; SetRotMatrix/SetTransMatrix write GTE control registers. Renderer descriptor colors, packet-pointer arguments and the final packet pointer compare. |

Nanntoka's twelve uncovered instructions are the division-by-zero and signed
division overflow paths. Its divisor starts at 144 and increases by 96 for
each vector; it is never zero or -1. The three `break 7` instructions and the
three overflow-check tails cannot execute.

The new callers have local matrix/vector output pointers on the native host
stack. Their normalizers assign logical identities to the known PS1 stack
slots and bind native outputs on their first calls. Reused pointers must keep
that identity. Initialized local inputs and intermediate renderer descriptors
also contribute 32-bit hashes to the call log; vector padding is excluded.
Fixed RAM pointers keep their addresses. LGirl translates only the known
`DB.unk70` ordering-table pointer using the offset compiled with its body.

These cases test callers with stubbed callees. They do not test matrix math,
queue implementation, callbacks or generated GPU packets. Output ranges keep
motion and queue indices valid. The input hashes are 32-bit comparisons, not
collision-free snapshots. Raw RAM, scratchpad and GTE comparisons remain active.

### Condor frame callers

Both bodies remain under `NON_MATCHINGS` in `src/mini/condor/condor.c`.
The PS1 build keeps their original assembly. Fresh object comparisons count
1125/1127 text instructions for `func_800B9668` and 1704/1703 for
`func_800A9B20`. The latter keeps the existing `s16` return declaration;
the supplied 1703-instruction draft used `s32`. Other source declarations and
both earlier guarded bodies remain unchanged. `CondorDrawOffset` names six
commands and their positions inside existing padding without changing the PS1
buffer size.

| Case | Seed 1, 2000 trials | Seed 2, 5000 trials | Scope |
|---|---|---|---|
| func_800B9668 | PASS; 2000 compared; 1127/1127 covered; not-run 0; 49946 calls | PASS; 5000 compared; 1127/1127 covered; not-run 0; 124711 calls | Both buffers, modes 0..4, states 0..16, map modes 0..4, selection sentinels, zero/nonzero unit flags, empty and populated sprite runs, optional origins, all eight marks, six draw offsets and model depths 0..1023. All 16 callees are recorded. |
| func_800A9B20 | PASS; 2000 compared; 1679/1703 covered; not-run 0; 10840 calls | PASS; 5000 compared; 1679/1703 covered; not-run 0; 26960 calls | All four interaction modes, pad masks, press/repeat delays, selection sentinels and unit slots, scroll signs and zero-axis/sub-pixel clamps, acceleration boundaries and menu transitions. All 18 callees are recorded. |

The renderer compares both complete native buffers against translated PS1
ordering tables, 300 sprites, 294 map tiles, six offset records and eight mark
packets. It also compares 64 sprite-run records. Native padding must remain
unchanged. The raw RAM comparison checks all unconverted PS1 fields. The harness
places the expanded native draw buffers at 0x80190000 and sprite-run records at
0x801C0000; their PS1 arrays stay at their original addresses. Only validated
packet starts, offset positions, mode pointers and ordering-table entries map
between layouts. Two additional mutants change a sprite payload byte and a
table link; each fails all 2000 trials.

AddPrim updates packet/table links. SetDrawOffset writes a seeded command
payload and length; the caller's stored positions compare separately. The
model renderer supplies seeded depths for the final offset's table entry.
The input case captures each intermediate sound command's first twelve bytes
and every initialized byte of the local six-byte spawn point. Hit tests return
-1..30 and fill hit counts 0..3. Cursor, action, menu and transition stubs write
seeded outputs used later in the frame. Matrix stubs update the GTE rotation
and translation registers from the supplied matrix.

The input generator enumerates zero-axis and small-delta scrolls in all three
inline scroll blocks before randomized trials. Its 24 unvisited instructions
are six division-by-zero traps and six three-instruction signed-overflow tails.
Absolute coordinate deltas are nonnegative and bounded, so those exceptions
cannot occur in these inputs. Exit values cover -1..4, within the existing
`s16` interface. Tests cover stubbed caller behavior at the native build's
`-O0`; they do not execute real sound, input, spawn, image-transfer or rendering
helpers. The unused second matrix argument stays seeded but is not consumed.

## Menu caller results (2026-10-23)

| Case | Seed 1, 2000 trials | Seed 2, 5000 trials | Disposition |
|---|---|---|---|
| func_80021F58 | FAIL; 2000 compared; 61 differ; 769/769 covered; not-run 0; 124518 calls | FAIL; 5000 compared; 143 differ; 769/769 covered; not-run 0; 310558 calls | Assembly and native stub retained on 2026-10-23. Superseded by the zero-initialised form below. |
| func_801D0490 | PASS; 2000 compared; 2288/2342 covered; not-run 0; 113691 calls | PASS; 5000 compared; 2338/2342 covered; not-run 0; 283288 calls | Equivalent C retained under `NON_MATCHINGS`; 2338 C instructions against 2342 original text instructions. |

`func_80021F58` only initializes `counting` while `D_80062DDA` is set.
The function can set that flag near its end when input skips the opening
transition, then read the uninitialized local to decide whether to play a sound.
The original reads stack offset 0x38, which is zero in these trials. The C body
reads other stack contents and adds a call to `func_8001FA68`.
First failures: seed 1 trial 8 and seed 2 trial 121. Initializing the C local
would assume a value for the original's uninitialized stack word. In the 2026-10-23 cases
the candidate stayed outside `src/` and its case stayed inactive. The zero-initialised form below
authorizes zero initialization and retains the tested body.
Its saved patch needs the accompanying `menu_reward_cases.inc` copied to
`tools/native/difftest/menu_cases.inc` before replay.

The magic-menu generator covers all five screens, occupied and empty party
slots, single and multiple targets, every healing spell ID, MP shortage, dead
and live party combinations, zero support counters, scrolling and both render
buffers. Initial cursor positions stay within the displayed lists. A button
stub changes cursor fields before the caller processes input. HP and MP stubs
write their target fields. `func_801D0378` and the menu-list state return both
zero and one; the string width ranges from zero through 255. Other returns
use the full seeded word.

The 25 callees are recorded, including every argument. Local window and texture
rectangles have identical payload layouts. The normalizer preserves global
pointers, recognizes each local rectangle's stable address, and captures every
payload byte into compared RAM before replacing a local stack address.
It also captures scrollbar payloads. A draw-environment pointer maps only the
second native buffer address to the second PS1 buffer address. No RAM range
is hidden from comparison. Native layout constants compile with the body.

The original contains 2342 text instructions; the order's 2415 count also
counts its 73 jump-table words. Four original text instructions remain unvisited
in seed 2. Real graphics, sound and menu helpers are stubbed, so these results
cover the caller under those outputs, including its memory changes and call
order. They do not validate rendering or real helper behavior.

The question-29 reward-menu failure added no active case. The zero-initialised form below
activates the saved case after the approved initialization.


## Submar results (2026-10-23)

Three equivalent bodies remain under `NON_MATCHINGS`. The PS1 build uses the
original assembly. Their C/original text counts are 128/130, 389/390 and
506/465. These counts exclude relocation records. `submar.c` is outside the
native executable's source list, so no native stub changes are needed.

| Case | Seed 1, 2000 trials | Seed 2, 5000 trials | Disposition |
|---|---|---|---|
| func_800A8124 | PASS; 2000 compared; 130/130 covered; not-run 0 | PASS; 5000 compared; 130/130 covered; not-run 0 | Equivalent rotation body retained. |
| func_800A832C | PASS; 2000 compared; 386/390 covered; not-run 0; 574 stub calls | PASS; 5000 compared; 386/390 covered; not-run 0; 1431 stub calls | Equivalent motion body retained; rotation runs as a real callee; AkaoExec is recorded. |
| func_800AC2FC | PASS; 2000 compared; 465/465 covered; not-run 0; 81133 stub calls | PASS; 5000 compared; 465/465 covered; not-run 0; 198993 stub calls | Equivalent sea-floor body retained; func_800ACA40 is recorded with effects. |
| func_800A36F4 | FAIL; 2000 compared; 1990 differ; 777/794 covered; not-run 0 | FAIL; 5000 compared; 4971 differ; 777/794 covered; not-run 0 | Assembly retained. |

The rotation generator uses signed 16-bit angles, including zero, turn and
quadrant boundaries, and seeded initial output bytes and GTE registers. The
motion generator covers sea-floor and ceiling collisions, pitch correction,
world boundaries, both grid clamps, pickups and four timer states. Its speed
stays between zero and 0x4000. `AkaoExec` takes no arguments and writes no memory
in its stub; command parameters and caller-side score changes compare as RAM.
The four unvisited motion instructions are the division-by-zero `break` and
the signed-division overflow tail. The guarded divisor is a positive sine for
angles 1 through 1023, so neither error path executes.

The sea-floor generator visits both frame buffers, bounded and clipped camera
transforms, depth rejection, both winding directions, grid bounds and every
choice of deepest corner. Grid heights stay in 0..1023. Its near region covers
at most 16 by 16 cells, within the call-log and polygon capacities.
`func_800ACA40` takes three scratchpad vertex pointers. Its effect captures all
36 vertex bytes at every call, advances the polygon cursor by zero or one
primitive, and fills GTE data registers 8 through 27 with seeded values.
This tests the caller's use of callee outputs; it does not test the real
triangle clipper or the packets that clipper emits.

The packet comparison checks every slot of both line and polygon buffers,
including unused slots and the native tag's extra word. It translates only
aligned links inside the known buffers. Other links keep their numeric
address. Every ordering-table word, including its high byte, compares.
Final primitive cursors must be aligned and inside their selected frame.
Their addresses and the line byte count then map to the PS1 layout before
the ordinary RAM and complete scratchpad comparisons. GTE comparisons remain
active. Two added mutants change a line payload byte or an ordering-table
word; the latter alternates low-link and high-byte corruption.

The original's final grid read reaches address 0x800C5F5A, which is the first
line packet's `y1`. Native tags add four bytes, so reading `cell[1].unkE` there
reads another field. The C body names `D_800C5F4C[0][0].y1` for that final read.
This accounts for the longer C body. The scratchpad's final height store also
reaches the low half of its adjacent `clip` word; both executions retain that
store.

`func_800A36F4` uses LZCS/LZCR to reduce squared distances before table lookup.
Before the native repair below, its macros called PSY-Z endpoints that omit
these registers, so LZCR read zero. Seed 1 trial 0 first differs at 0x800B092C: distance 0xB4
in the original, 0x400 in C. Seed 2 trial 0 first differs at 0x800B0AFC:
0xC0 against 0x400. The saved case covers twelve objects, steering wrap,
movement, sinking, valid waypoint cycles, targeting, shot slots and timers.
Those historical runs compare every trial without interpreter errors. The
native repair below makes this body pass both seeds and adds its case to the
active suite.

With the menu, Condor and submar callers the default suite has 57 cases: 41 PASS
and the same 16 known FAILs, so it still exits 1. `-T` passes all 134 interpreter
checks; `-M` exits 0 only when all sixteen wrong bodies fail (2026-10-23).


## Phoenix and Tifa callers (2026-10-23)

Both equivalent bodies remain under `NON_MATCHINGS`. The PS1 build keeps the
original assembly. Fresh object comparisons count 393 C text instructions
against 391 original instructions for Phoenix, and 619 against 621 for Tifa.
These counts exclude relocation records. Neither source is in the native
executable's source list, so no native stub changes are needed.

| Case | Seed 1, 2000 trials | Seed 2, 5000 trials | Scope |
|---|---|---|---|
| func_801B41C0 | PASS; 2000 compared; 389/391 covered; not-run 0; 5967 calls | PASS; 5000 compared; 389/391 covered; not-run 0; 17807 calls | Pause and timeline boundaries, effect cursors 0..31, effect slots 32..63, camera updates, 100 particles, event queues and target-mask cleanup. |
| func_801B7574 | PASS; 2000 compared; 591/621 covered; not-run 0; 23202 calls | PASS; 5000 compared; 591/621 covered; not-run 0; 56128 calls | Pause, signed frame boundaries, ten actors, radius clamps, 18-particle bursts, spark interval endpoints and repeated triggers, part flicker and cleanup. |

The Phoenix case records all fifteen callees. Matrix and vector stubs write
seeded outputs derived from their input values. Rotation and translation
setters update the GTE control registers. `RotTrans` supplies full-width vector
components and a flag, so the caller's camera-coordinate truncation compares.
The event allocator returns aligned records in a seeded buffer. Effect-slot
returns select seeded slots outside the current effect's range. `rand` covers
0..32767, and screen distance covers -32768..32767.

The Tifa case records all ten callees. Part-position calls fill seeded signed
vector components. Sine and cosine returns cover -4096..4095; pan covers
0..127. Slots have seeded initial contents, including the burst's existing
vertical position. The generator includes negative and extreme collision
radii, negative and extreme effect scales, all relevant frame boundaries,
and sorted spark schedules with repeated entries. Each source uses the same
32-bit native and PS1 layouts for these data; neither needs a pointer normalizer.
RAM, scratchpad and all GTE registers remain compared.

Phoenix's two unvisited instructions handle negative `rand` returns, which
the 15-bit return domain excludes. Tifa's thirty unvisited instructions are
twenty division exception instructions, seven negative-radius adjustments
excluded by the clamps, and three negative-`rand` adjustments. The five
variable divisors are positive after clamping. These cases test caller behavior
under the supplied outputs; they do not execute real rendering, sound, matrix
math, callbacks or the effect allocator.

`BattleAkaoCommand` has five declared words in Phoenix's calls and three in
Tifa's call. `redirect.py` now generates a separate recorder for each argument
count when a symbol has multiple counts across files. Unique-count recorders
keep their existing names. Conflicting counts within one source still fail.
The call logs compare every declared argument without reading undeclared
registers or stack words.

After these additions the default suite has 59 cases: 43 PASS and the same
16 documented FAILs; its expected exit remains 1. All 134 interpreter checks
pass, and `-M` catches all sixteen mutants. The format check makes no further
changes; all 297 overlays match, lint exits 0 and the native executable links.


## Native LZCS/LZCR and submar callers (2026-10-23)

`src/pc/gte_native.c` now retains LZCS in `GteNativeLoadLzcs` and reads data
registers 30 and 31 through `GteNativeDataRead`. Register 30 returns the source
word. Register 31 counts leading bits equal to bit 31, as specified for the
GTE in psx-spx: leading zeros for a nonnegative word and leading ones for a
negative word. Both zero and -1 produce 32; 1 produces 31; 0x7FFFFFFF and
0x80000000 produce 1. Other reads delegate to PSY-Z.

Only the `PLATFORM_PSYZ` macros change: `gte_ldlzc`, `gte_stLZCR`,
`gte_readLZCR` and `gte_readLZCR_w` use these helpers. The PS1 macros and the
PSY-Z submodule stay unchanged. No other game C file currently uses these
LZCS/LZCR macros outside submar.c.

The interpreter keeps its own LZCS and count implementation in `gte_glue.c`.
`gte_load` initializes both source words and selects interpreter mode. Before
the native call, the harness selects native mode. In that mode, GTE snapshots
read registers 30 and 31 through the production helpers, and recorded call
effects write native LZCS. This prevents an unchanged interpreter source word
from hiding a wrong native write. No GTE register is removed from comparison.

`-T` now passes 9193 checks. The additions execute `mtc2` and `mfc2` in the
interpreter for the five edge words above and 1000 random words. Each result
compares with all three native LZCR macro spellings. The checks also cover
LZCS reads, read-only LZCR, independent interpreter/native source words, and
trial-state restoration. The synthetic `native:LZCR` case exercises the same
production macros with RAM, scratchpad, return and full GTE comparison.

`mutant:LZCR` alternates a wrong LZCR return with a wrong native LZCS and a
correct return. It fails all 2000 trials. The LZCS/LZCR repair caught all 17
mutants then present, including the earlier sixteen.

| Case | C/original instructions | Seed 1, 2000 trials | Seed 2, 5000 trials |
|---|---|---|---|
| native:LZCR | Synthetic, 7 original instructions | PASS; 2000 compared; 7/7 covered; not-run 0 | PASS; 5000 compared; 7/7 covered; not-run 0 |
| func_800A36F4 | 780/794 | PASS; 2000 compared; 777/794 covered; not-run 0 | PASS; 5000 compared; 777/794 covered; not-run 0 |
| func_800A32C8 | 160/155 | PASS; 2000 compared; 155/155 covered; not-run 0; 77654 calls | PASS; 5000 compared; 155/155 covered; not-run 0; 194270 calls |
| func_800A96C8 | 152/147 | PASS; 2000 compared; 147/147 covered; not-run 0; 275524 calls | PASS; 5000 compared; 147/147 covered; not-run 0; 689726 calls |

The three game bodies remain under `NON_MATCHINGS`; none byte-matches. Their
instruction counts exclude relocation records. Naming the vector, angle and
timer fields in `Unk800B08EC` preserves its 0x74-byte PS1 layout, including the
padding at 0x22. The 36F4 candidate drops matching-only self-stores and empty
branches. Its case has no stubbed calls; seventeen original instructions are
not covered by these inputs.

The orientation cases preserve the earlier saved generators. They seed all
GTE registers, scratchpad, object records, targets, flags and the cross-product
vector. Signed position differences wrap as on the PS1. Normalizer effects
write three seeded vector components and GTE data registers 8..31; their return
range is 0..3. Arctangent returns range from -4096 through 4095. The tests cover
caller behavior under those supplied effects, rather than real normalizer or
arctangent execution. Separate caller objects let their calls use recorders
while the earlier leaf cases still execute the real C bodies.

## Terrain renderer (2026-10-23)

`func_800A1F9C` now has a guarded equivalent body. It draws horizontal faces
and the walls between unequal heights, splitting walls at 64-unit boundaries.
The PS1 build keeps the original assembly. A temporary unconditional compile
with the file's PS1 compiler accepts the body and produces 1026 instructions.
No other function body or existing struct layout changes.

| Case | C/original instructions | Seed 1, 2000 trials | Seed 2, 5000 trials |
|---|---|---|---|
| func_800A1F9C | 1026/952 | PASS; 2000 compared; 933/952 covered; not-run 0 | PASS; 5000 compared; 933/952 covered; not-run 0 |

The generator seeds all 64 GTE registers, the scratchpad, the grid, palette,
camera, light, fog, packet buffers and both ordering tables. Its 24 modes
cover both frames, bounded and random transforms, clipping, depth rejection,
lighting and fog, equal heights, all four wall directions, reversed and
clamped rectangles, negative grid coordinates, zero and small squared
distances, and heights crossing signed-halfword boundaries. The nineteen
unvisited instructions are an unreachable negative test after an unsigned
load, the two instructions of the unreachable side default, and sixteen
instructions in division error paths. The generator keeps the two shading
divisors nonzero and positive.

The body uses `POLY_F4` fields and retains the packed tags used by the other
submar renderers. The harness relocates only its native packet buffer to
0x800D0000 because the larger native packets would overlap the original
ordering tables. Its checker validates both frames, every tag and payload,
unused slots, native tag padding, both ordering tables and the return cursor.
It checks that each execution leaves the other buffer untouched before
normalizing the compared regions. Scratchpad and all GTE registers remain in
the ordinary comparison. Initial table links use the existing harness range
0..0x7FFFC so they cannot be mistaken for relocated packet addresses.

`inline_c.h` adds `gte_ldLR1LR2`, `gte_ldLR3LG1` and `gte_ldLB1LB2`, for
control registers 16, 17 and 19. Each PS1 macro writes one register with
`ctc2`; each native macro calls `Psyz_GteCtrlWrite`. It also adds four
data-register loads: `gte_ldSXY2`, `gte_ldSXYP`, `gte_ldSZ0` and `gte_ldSZ3`
(registers 14, 15, 16 and 19). Their PS1 forms use `mtc2`. The native SXYP form
explicitly advances the screen-coordinate FIFO because PSY-Z's register-15
endpoint does not advance it. A direct endpoint write failed the comparison
before this correction. The interpreter keeps its separate existing FIFO logic.
The worker first wrote the four loads as local macros in `submar.c`; the close
moved them to `inline_c.h`, because the unit rules allow `asm` only there.

`mutant:terrain-payload` changes one packet word. `mutant:terrain-link`
changes one ordering-table link. Both use the same checker as the renderer.
They fail all 2000 trials each. The full mutation run catches all 19 wrong bodies.

The default suite has 64 cases: 48 PASS and the same 16 documented FAILs.
Its expected exit remains 1. The interpreter self-test passes all 9193 checks.
All 297 overlays match, formatting leaves the tracked diff unchanged, lint
exits 0, and the native executable links.
The orchestrator runs the guarded-body check and the native game before merging.


## Uninitialized locals (questions 29 and 30, 2026-10-23)

Zero initialization applies to these two locals only. Each C
body initializes its local at declaration. Paths that originally assign the
local still overwrite it before use. The adjacent comment identifies question
30 and the original unset stack read. The interpreter stack starts zeroed;
these tests establish the selected zero behavior, not equivalence for arbitrary
original stack contents. Both bodies stay under `NON_MATCHINGS`, and the PS1
build retains the original assembly.

| Case | C/original instructions | Seed 1, 2000 trials | Seed 2, 5000 trials |
|---|---|---|---|
| func_801B0060 | 881/865 | PASS; 2000 compared; 849/865 covered; not-run 0 | PASS; 5000 compared; 849/865 covered; not-run 0 |
| func_801B0060:no-depth-cue | 881/865 | PASS; 2000 compared; 809/865 covered; not-run 0 | PASS; 5000 compared; 809/865 covered; not-run 0 |
| func_80021F58 | 770/769 | PASS; 2000 compared; 769/769 covered; not-run 0; 124518 calls | PASS; 5000 compared; 769/769 covered; not-run 0; 310558 calls |

Fresh unconditional PS1 object comparisons supply the C instruction counts;
relocation records are excluded. The final guards select the original bytes.
Every new trial compares RAM, scratchpad and all 64 GTE registers. No new
case traps or leaves a trial unrun. Layout assertions compile with the tested
source bodies.

The deadsef generator preserves both depth-cue cases, including the formerly
failing FT3 emission. It covers empty and nonempty FT3, FT4, G3 and G4 runs,
clipping, signed vertex and offset values, zero and nonzero fades,
semi-transparency and random GTE state with bounded camera transforms.
The existing packet walker compares links, lengths, payloads, ordering-table
entries and the return cursor across the native and PS1 layouts. These inputs
do not cover every instruction: coverage remains 849/865 with depth cue and
809/865 without it. MAGIC sources are outside the native executable list, so
this row needs no native stub change.

The reward generator preserves activation input, which previously failed on
the unset counting flag. It also covers occupied and empty party slots,
level-change timers, both reward scans, active and expired notifications,
HP colors and transition boundaries. Materia scans stay within 16 slots;
limit scans stay within 10 bits. All 769 original instructions execute.
The 18 callees record their declared arguments, call count and call order.
`func_80015668` returns seeded 0 or 1. The window-rectangle stub writes four
argument-derived shorts; other callees write no game memory. The normalizer
captures all eight bytes of each local rectangle before replacing its stack
pointer. No RAM region is excluded. These are caller tests with recorded
helpers; real rendering, sound and reward-helper behavior remain outside scope.

`run.sh` extracts each body from its source. Reward globals defined in the
extracted prelude bind explicitly to their PS1 addresses, including the shared
`g_MenuRenderBufferIndex`. These bindings keep the C body and interpreter on
the same mapped data. Without the buffer-index binding, the existing magic-menu
case reads a host global and fails 999 of 2000 trials. The native executable now uses
the reward body, and its `func_80021F58` stub is removed.


The final default suite has 67 cases: 51 PASS and the same 16 documented FAILs;
its expected exit remains 1. The existing magic-menu case passes again after
the shared-global binding. All 9193 interpreter checks pass, and all 19 mutants
are caught. All 297 overlays match; lint and the native link exit 0.
A repeat format leaves all changed and new files unchanged. The orchestrator
still runs guard-check and the native game before merging.

## Pinned-register rows leave the suite (2026-10-26)

`func_800AC2FC` and `func_800A1F9C` match in C with pinned
registers (`register ... asm("$n")`) and tied `asm` statements. The native
compiler rejects both forms. Their cases, their four mutants (submar line
payload and link, terrain payload and link) and `layout_submar.inc` are
removed. The SHA-1 match proves the two bodies.

`extract.py` now also takes a static helper that another taken helper calls.
The condor `func_800B9668` body calls `CondorDrawMapMarks`, which calls
`CondorScreenDrawOffset`. Since that row matched (`cb6ab8df`, 2026-10-24) the
link had failed on the undefined helper.

The default suite has 65 cases: 52 PASS and 13 FAIL; its expected exit
remains 1. The three submar rows matched on 2026-10-26 (`func_800A35F4`,
`func_800A99D4`, `func_800A9FD0`) pass, with their GTE cases.
`func_800B9668` fails all 2000 trials: at call 17 the matched body passes an
ordering-table address one word below the original (`801243C4` against
`801243C8`). The cause is open. `-M` catches all 15 mutants.

Condor, 2026-10-27: the matched body took the map-mark table slot as
`D_8012C540 + (u_long*)D_80129F34`, then added `0xF0 / 4`: the PS1 offset of
the table (0x70) from the buffer start, plus 32 entries. PSY-Z's `DR_ENV`
has an 8-byte tag, so `DRAWENV` is one word larger natively and the table
starts at 0x74. The slot came out one word low. `412a94a2` counts it from
`unk0070`, and the PS1 code is the same. The case passes: 2000 trials of
seed 1 and 5000 of seed 2, 1127/1127 covered, the same call counts as the
guarded body. A matched form that counts from a struct start with a
PS1 offset breaks natively wherever a PSY-Z type before the field is larger.
The default suite on `412a94a2` has 53 PASS and 12 FAIL, the twelve
explained above; its expected exit remains 1.
