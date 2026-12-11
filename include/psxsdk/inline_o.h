// Fixed GTE work registers. A file built on inline_c.h takes only
// this block: it defines INLINE_O_WORK_ONLY before the include, because the rest of this header
// redefines macros that inline_c.h has.
#ifndef INLINE_O_WORK_H
#define INLINE_O_WORK_H
#ifdef PLATFORM_PSYZ
#define GTE_WORK_LOCAL(type, name, reg) type name
#define GTE_WORK_CLOBBER12()
#define GTE_WORK_LDRT01(r12, r13, r14, r15)                                                                            \
    (Psyz_GteCtrlWrite(0, (r12)), Psyz_GteCtrlWrite(1, ((r13) & 0xFFFF) | ((r14) << 16)),                             \
     Psyz_GteCtrlWrite(2, ((r14) >> 16) | (((r15) & 0xFFFF) << 16)))
#define GTE_WORK_LDRT2(r1) (Psyz_GteCtrlWrite(3, ((unsigned int*)(r1))[4]), Psyz_GteCtrlWrite(4, ((unsigned int*)(r1))[5]))
#define GTE_WORK_LDIRRGB(r1)                                                                                           \
    (Psyz_GteDataWrite(9, (r1) & 0xFF), Psyz_GteDataWrite(10, ((r1) >> 8) & 0xFF),                                    \
     Psyz_GteDataWrite(11, ((r1) >> 16) & 0xFF))
#else
// A local that the original keeps in the fixed work register $<reg> ($12 to $15)
#define GTE_WORK_LOCAL(type, name, reg) register type name __asm__("$" #reg)
// A point where the original keeps no value in $12; the asm clobbers it, uses nothing
#define GTE_WORK_CLOBBER12() __asm__ volatile("" : : : "$12")
// Rows 0 and 1 of the rotation matrix from two short vectors whose four words wait
// in $12 to $15 (r12 to r15 are GTE_WORK_LOCAL variables in those registers): R11 R12 R13 from
// the first vector, R21 R22 R23 from the second.
#define GTE_WORK_LDRT01(r12, r13, r14, r15)                                                                            \
    {                                                                                                                  \
        __asm__ volatile("ctc2  $12,$0" : : "r"(r12), "r"(r13), "r"(r14), "r"(r15) : "memory");                        \
        __asm__ volatile("andi  $13,$13,0xFFFF" : : : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("sll   $12,$14,16" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("or    $13,$13,$12" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("ctc2  $13,$1" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("srl   $13,$14,16" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("andi  $12,$15,0xFFFF" : : : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("sll   $12,$12,16" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("or    $14,$13,$12" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("ctc2  $14,$2" : : : "$12", "$13", "$14", "$15", "memory");                                   \
    }
// Row 2 of the rotation matrix (R31 R32 R33) from words 4 and 5 of r1, the third short vector;
// then word 2 of r1 into $14, as the original does.
#define GTE_WORK_LDRT2(r1)                                                                                             \
    {                                                                                                                  \
        __asm__ volatile("lw    $12,%0" : : "m"(((unsigned int*)(r1))[4]) : "$12", "$13", "$14", "$15", "memory");     \
        __asm__ volatile("lw    $13,%0" : : "m"(((unsigned int*)(r1))[5]) : "$12", "$13", "$14", "$15", "memory");     \
        __asm__ volatile("ctc2  $12,$3" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("ctc2  $13,$4" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("lw    $14,%0" : : "m"(((unsigned int*)(r1))[2]) : "$12", "$13", "$14", "$15", "memory");     \
    }
// IR1, IR2 and IR3 from the low three bytes of the word r1, each through $12
#define GTE_WORK_LDIRRGB(r1)                                                                                           \
    {                                                                                                                  \
        __asm__ volatile("andi  $12,%0,0xFF;mtc2  $12,$9" : : "r"(r1) : "$12", "memory");                              \
        __asm__ volatile("srl   $12,%0,8;andi  $12,$12,0xFF;mtc2  $12,$10" : : "r"(r1) : "$12", "memory");             \
        __asm__ volatile("srl   $12,%0,16;andi  $12,$12,0xFF;mtc2  $12,$11" : : "r"(r1) : "$12", "memory");            \
    }
#endif
#endif

#if !defined(INLINE_O_H) && !defined(INLINE_O_WORK_ONLY)
#define INLINE_O_H

#ifdef PLATFORM_PSYZ
#include <libgte.h>
#include <psyz/gte.h>

// PSY-Z has no gte_stsxy2. It is the SXY2 store, as gte_stsxy.
#ifndef gte_stsxy2
#define gte_stsxy2(r1) (*(unsigned int*)(r1) = Psyz_GteDataRead(14))
#endif

// Every macro below that this branch leaves to PSY-Z. A name PSY-Z drops must stop the build here.
#if !defined(gte_ldrgb3) || !defined(gte_lddp) || !defined(gte_ldsz3) || !defined(gte_SetFarColor) ||                 \
    !defined(gte_avsz3) || !defined(gte_strgb3) || !defined(gte_stsz3c) || !defined(gte_stotz)
#error "PSY-Z <libgte.h> lacks a gte_* macro that inline_o.h takes from it"
#endif

// src/pc/gte_native.c
void GteNativeLdsxy3(unsigned int sxy0, unsigned int sxy1, unsigned int sxy2);

// PSY-Z has no gte_ldsxy3: SXY0, SXY1 and SXY2 from three words
#ifndef gte_ldsxy3
#define gte_ldsxy3(r1, r2, r3) GteNativeLdsxy3((unsigned int)(r1), (unsigned int)(r2), (unsigned int)(r3))
#endif

// PSY-Z has no gte_dpct: the DPCT command, a depth cue of the three colours of the FIFO
#ifndef gte_dpct
#define gte_dpct() Psyz_GteCommand(0x00F8002A)
#endif

// PSY-Z has no gte_rtv0tr: the MVMVA command V0 * RT + TR (inline_c.h has the same name)
#ifndef gte_rtv0tr
#define gte_rtv0tr() Psyz_GteCommand(0x00480012)
#endif

// PSY-Z has no gte_stdp: the IR0 store
#ifndef gte_stdp
#define gte_stdp(r1) (*(unsigned int*)(r1) = Psyz_GteDataRead(8))
#endif

// inline_c.h has the same store under the same name
#ifndef gte_stsv
#define gte_stsv(r1) \
    do { \
        VECTOR result; \
        SVECTOR* vector = (SVECTOR*)(r1); \
        gte_stlvl(&result); \
        vector->vx = result.vx; \
        vector->vy = result.vy; \
        vector->vz = result.vz; \
    } while (0)
#endif
// Rotation-matrix control registers 0, 1 and 3, read and written one word at a time
// (BattleModelFlipR11R21R31)
#ifndef gte_readR11R12
#define gte_readR11R12(r0) ((r0) = Psyz_GteCtrlRead(0))
#endif
#ifndef gte_readR13R21
#define gte_readR13R21(r0) ((r0) = Psyz_GteCtrlRead(1))
#endif
#ifndef gte_readR31R32
#define gte_readR31R32(r0) ((r0) = Psyz_GteCtrlRead(3))
#endif
#ifndef gte_ldR11R12
#define gte_ldR11R12(r0) Psyz_GteCtrlWrite(0, r0)
#endif
#ifndef gte_ldR13R21
#define gte_ldR13R21(r0) Psyz_GteCtrlWrite(1, r0)
#endif
#ifndef gte_ldR31R32
#define gte_ldR31R32(r0) Psyz_GteCtrlWrite(3, r0)
#endif
#else
/*
 * Type 1 functions
 */

#define gte_ldv0(r1)                                                                                                   \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lwc2  $0,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("lwc2  $1,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
    }

#define gte_ldv3(r1, r2, r3)                                                                                           \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lwc2  $0,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("lwc2  $1,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("lwc2  $2,0($13)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("lwc2  $3,4($13)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("lwc2  $4,0($14)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("lwc2  $5,4($14)" : : : "$12", "$13", "$14", "$15", "memory");                                \
    }

#define gte_SetGeomScreen(r1)                                                                                          \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("ctc2  $12,$26" : : : "$12", "$13", "$14", "$15", "memory");                                  \
    }

#define gte_SetRotMatrix(r1)                                                                                           \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lw    $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lw    $14,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("ctc2  $13,$0" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("ctc2  $14,$1" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("lw    $13,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lw    $14,12($12)" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("lw    $15,16($12)" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("ctc2  $13,$2" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("ctc2  $14,$3" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("ctc2  $15,$4" : : : "$12", "$13", "$14", "$15", "memory");                                   \
    }

#define gte_SetTransMatrix(r1)                                                                                         \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lw    $13,20($12)" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("lw    $14,24($12)" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("ctc2  $13,$5" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("lw    $15,28($12)" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("ctc2  $14,$6" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("ctc2  $15,$7" : : : "$12", "$13", "$14", "$15", "memory");                                   \
    }

#define gte_ldrgb3(r1, r2, r3)                                                                                         \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lwc2  $20,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lwc2  $21,0($13)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lwc2  $22,0($14)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lwc2  $6,0($14)" : : : "$12", "$13", "$14", "$15", "memory");                                \
    }

#define gte_ldrgb(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lwc2  $6,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
    }

#define gte_lddp(r1)                                                                                                   \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("mtc2  $12,$8" : : : "$12", "$13", "$14", "$15", "memory");                                   \
    }

#define gte_ldsxy3(r1, r2, r3)                                                                                         \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("mtc2  $12,$12" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("mtc2  $14,$14" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("mtc2  $13,$13" : : : "$12", "$13", "$14", "$15", "memory");                                  \
    }

#define gte_ldsz3(r1, r2, r3)                                                                                          \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("mtc2  $12,$17" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("mtc2  $13,$18" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("mtc2  $14,$19" : : : "$12", "$13", "$14", "$15", "memory");                                  \
    }

#define gte_SetFarColor(r1, r2, r3)                                                                                    \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("sll   $12,$12,4" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("sll   $13,$13,4" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("sll   $14,$14,4" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("ctc2  $12,$21" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("ctc2  $13,$22" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("ctc2  $14,$23" : : : "$12", "$13", "$14", "$15", "memory");                                  \
    }

/*
 * Type 2 functions
 */

#define gte_rtps()                                                                                                     \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4A180001" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_rtpt()                                                                                                     \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4A280030" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_rt()                                                                                                       \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4A480012" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_rtv0()                                                                                                     \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4A486012" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_rtv0tr()                                                                                                   \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4A480012" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_nclip()                                                                                                    \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4B400006" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_dpcs()                                                                                                     \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4A780010" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_dpct()                                                                                                     \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4AF8002A" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_avsz3()                                                                                                    \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4B58002D" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_avsz4()                                                                                                    \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4B68002E" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

/*
 * Type 3 functions
 */

#define gte_stsxy(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $14,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stsxy3(r1, r2, r3)                                                                                         \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $12,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $13,0($13)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $14,0($14)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stsxy2(r1)                                                                                                 \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $14,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stsz(r1)                                                                                                   \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $19,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stsz3(r1, r2, r3)                                                                                          \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $17,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $18,0($13)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $19,0($14)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_strgb(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $22,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_strgb3(r1, r2, r3)                                                                                         \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $13,%0" : : "r"(r2) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("move  $14,%0" : : "r"(r3) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $20,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $21,0($13)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $22,0($14)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stsz3c(r1)                                                                                                 \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $17,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $18,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $19,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stotz(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $7,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
    }

#define gte_stszotz(r1)                                                                                                \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("mfc2  $13,$19" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("sra   $13,$13,2" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("sw    $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stopz(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $24,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stdp(r1)                                                                                                   \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $8,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
    }

#define gte_stflg(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("cfc2  $13,$31" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("sw    $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stsv(r1)                                                                                                   \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("mfc2  $13,$9" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("mfc2  $14,$10" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("mfc2  $15,$11" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("sh    $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("sh    $14,2($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("sh    $15,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stlvnl(r1)                                                                                                 \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $25,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $26,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $27,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }
#define gte_ldlv0(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lhu   $14,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lhu   $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("sll   $14,$14,16" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("or    $13,$13,$14" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("mtc2  $13,$0" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("lwc2  $1,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
    }

#define gte_ldclmv(r1)                                                                                                 \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lhu   $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lhu   $14,6($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lhu   $15,12($12)" : : : "$12", "$13", "$14", "$15", "memory");                              \
        __asm__ volatile("mtc2  $13,$9" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("mtc2  $14,$10" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("mtc2  $15,$11" : : : "$12", "$13", "$14", "$15", "memory");                                  \
    }

#define gte_rtir()                                                                                                     \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4A49E012" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stclmv(r1)                                                                                                 \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("mfc2  $13,$9" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("mfc2  $14,$10" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("mfc2  $15,$11" : : : "$12", "$13", "$14", "$15", "memory");                                  \
        __asm__ volatile("sh    $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("sh    $14,6($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("sh    $15,12($12)" : : : "$12", "$13", "$14", "$15", "memory");                              \
    }

#define gte_stlvl(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $9,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("swc2  $10,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $11,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_stlvl(r1)                                                                                                  \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("swc2  $9,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("swc2  $10,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("swc2  $11,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_ldopv1(r1)                                                                                                 \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lw    $13,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lw    $14,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("ctc2  $13,$0" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("lw    $15,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("ctc2  $14,$2" : : : "$12", "$13", "$14", "$15", "memory");                                   \
        __asm__ volatile("ctc2  $15,$4" : : : "$12", "$13", "$14", "$15", "memory");                                   \
    }

#define gte_ldopv2(r1)                                                                                                 \
    {                                                                                                                  \
        __asm__ volatile("move  $12,%0" : : "r"(r1) : "$12", "$13", "$14", "$15", "memory");                           \
        __asm__ volatile("lwc2  $11,8($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
        __asm__ volatile("lwc2  $9,0($12)" : : : "$12", "$13", "$14", "$15", "memory");                                \
        __asm__ volatile("lwc2  $10,4($12)" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }

#define gte_op12()                                                                                                     \
    {                                                                                                                  \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile("nop   " : : : "$12", "$13", "$14", "$15", "memory");                                         \
        __asm__ volatile(".word 0x4B78000C" : : : "$12", "$13", "$14", "$15", "memory");                               \
    }
// Rotation-matrix control registers 0, 1 and 3, read and written one word at a time
// (BattleModelFlipR11R21R31). A read keeps the nop that the original has after cfc2.
#ifndef gte_readR11R12
#define gte_readR11R12(r0) __asm__ volatile("cfc2  %0,$0;" "nop" : "=r"(r0))
#endif
#ifndef gte_readR13R21
#define gte_readR13R21(r0) __asm__ volatile("cfc2  %0,$1;" "nop" : "=r"(r0))
#endif
#ifndef gte_readR31R32
#define gte_readR31R32(r0) __asm__ volatile("cfc2  %0,$3;" "nop" : "=r"(r0))
#endif
#ifndef gte_ldR11R12
#define gte_ldR11R12(r0) __asm__ volatile("ctc2  %0,$0" : : "r"(r0))
#endif
#ifndef gte_ldR13R21
#define gte_ldR13R21(r0) __asm__ volatile("ctc2  %0,$1" : : "r"(r0))
#endif
#ifndef gte_ldR31R32
#define gte_ldR31R32(r0) __asm__ volatile("ctc2  %0,$3" : : "r"(r0))
#endif
#endif
#endif

// Outside the guards above: field_kawai_char_model.c includes this header with INLINE_O_WORK_ONLY.
#ifndef GTE_KAWAI_LEVEL_MACROS
#define GTE_KAWAI_LEVEL_MACROS
// The vertex loop of KawaiSetColorToPartPktsBelowLvl keeps the next vertex in $12 and $14
// between iterations: one macro loads it, the next puts it into V0.
#ifdef PLATFORM_PSYZ
// field_kawai_char_model.c defines kawaiNextVertex, the preloaded vertex.
#define GTE_KAWAI_PRELOAD_V0(v) (kawaiNextVertex[0] = ((u32*)(v))[0], kawaiNextVertex[1] = ((u32*)(v))[1])
#define GTE_KAWAI_LOAD_PRELOADED_V0() (Psyz_GteDataWrite(0, kawaiNextVertex[0]), Psyz_GteDataWrite(1, kawaiNextVertex[1]))
#define GTE_KAWAI_RTV0TR_B() gte_rtv0tr()
#define GTE_KAWAI_STORE_MAC2(p) (*(s32*)(p) = Psyz_GteDataRead(26))
#define GTE_KAWAI_STORE_MAC3(p) (*(s32*)(p) = Psyz_GteDataRead(27))
#define GTE_KAWAI_LOAD_IR_COLOR(c)                                                                                         \
    (Psyz_GteDataWrite(9, (c) & 0xFF), Psyz_GteDataWrite(10, ((c) >> 8) & 0xFF),                                      \
     Psyz_GteDataWrite(11, ((c) >> 16) & 0xFF))
#define GTE_KAWAI_GPL0_B() gte_gpl0()
#define GTE_KAWAI_GPL0_1() gte_gpl0()
#else
#define GTE_KAWAI_PRELOAD_V0(v) __asm__("lw $12, %0; lw $14, 4+%0" : : "m"(*(SVECTOR*)(v)) : "$12", "$14")
#define GTE_KAWAI_LOAD_PRELOADED_V0()                                                                                      \
    __asm__ volatile("mtc2 $12, $0;"                                                                                   \
                     "mtc2 $14, $1"                                                                                    \
                     :                                                                                                 \
                     :                                                                                                 \
                     : "$12", "$14")
// RT * V0 + TR with no nops before it: the instructions before it cover the wait
#define GTE_KAWAI_RTV0TR_B() __asm__ volatile(".word 0x4A480012")
#define GTE_KAWAI_STORE_MAC2(p) __asm__ volatile("swc2 $26, %0" : "=m"(*(s32*)(p)))
#define GTE_KAWAI_STORE_MAC3(p) __asm__ volatile("swc2 $27, %0" : "=m"(*(s32*)(p)))
// IR1-IR3 from the red, green and blue bytes of a colour word
#define GTE_KAWAI_LOAD_IR_COLOR(c)                                                                                         \
    {                                                                                                                  \
        __asm__ volatile("andi  $12,%0,0xFF" : : "r"(c) : "$12", "memory");                                           \
        __asm__ volatile("mtc2  $12,$9" : : : "$12", "memory");                                                        \
        __asm__ volatile("srl   $12,%0,8" : : "r"(c) : "$12", "memory");                                              \
        __asm__ volatile("andi  $12,$12,0xFF" : : : "$12", "memory");                                                  \
        __asm__ volatile("mtc2  $12,$10" : : : "$12", "memory");                                                       \
        __asm__ volatile("srl   $12,%0,16" : : "r"(c) : "$12", "memory");                                             \
        __asm__ volatile("andi  $12,$12,0xFF" : : : "$12", "memory");                                                  \
        __asm__ volatile("mtc2  $12,$11" : : : "$12", "memory");                                                       \
    }
// GPL with no nops before it, or with one: the instructions before it cover the rest of the wait
#define GTE_KAWAI_GPL0_B() __asm__ volatile(".word 0x4BA0003E")
#define GTE_KAWAI_GPL0_1() __asm__ volatile("nop; .word 0x4BA0003E")
#endif

#ifdef PLATFORM_PSYZ
#define GTE_KAWAI_GPL0_SPLIT() gte_gpl0()
#define GTE_KAWAI_GPL0_SPLIT1() gte_gpl0()
#define GTE_KAWAI_LOAD_COLOR_OFFSETS3(r, g, b) (Psyz_GteDataWrite(25, r), Psyz_GteDataWrite(26, g), Psyz_GteDataWrite(27, b))
#else
#define GTE_KAWAI_GPL0_SPLIT() { __asm__ volatile("nop"); __asm__ volatile("nop"); __asm__ volatile(".word 0x4BA0003E"); }
#define GTE_KAWAI_GPL0_SPLIT1() { __asm__ volatile("nop"); __asm__ volatile(".word 0x4BA0003E"); }
#define GTE_KAWAI_LOAD_COLOR_OFFSETS3(r, g, b) { __asm__ volatile("mtc2 %0, $25" : : "r"(r)); __asm__ volatile("mtc2 %0, $26" : : "r"(g)); __asm__ volatile("mtc2 %0, $27" : : "r"(b)); }
#endif
#endif
