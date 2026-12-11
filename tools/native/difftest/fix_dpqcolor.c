// DpqColor as the PS1 library has it, for `DIFFTEST_FIX_DPQCOLOR=1 run.sh`.
//
// PSY-Z's DpqColor (tools/psyz/psyz/src/psyz/libgte.c) runs DPCS with the
// command word 0x1000784A: the bytes of the dpcs instruction (10 00 78 4A) read
// as a word. That word has sf=0 and lm=1; the instruction, 0x4A780010, has
// sf=1 and lm=0 (as PSY-Z's own Psyz_GteDpcs). With this file linked ahead of
// the weakened PSY-Z symbol, the harness shows what the C bodies give with a
// correct DpqColor. The default build keeps PSY-Z's, which is what the native
// game runs.
#include <libgte.h>
#include <psyz/gte.h>

void DpqColor(CVECTOR* v0, long p, CVECTOR* v1) {
    Psyz_GteDataWrite(6, *(unsigned int*)v0);  // RGBC
    Psyz_GteDataWrite(8, (unsigned int)p);     // IR0
    Psyz_GteCommand(0x0780010);                // dpcs: sf=1, lm=0
    *(unsigned int*)v1 = Psyz_GteDataRead(22); // RGB2
}
