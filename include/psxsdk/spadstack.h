#ifndef SPADSTACK_H
#define SPADSTACK_H

// Moves the stack into the scratchpad and back. From the PSY-Q sample
// SEMINAR/ADVANCED/SOURCE/GRAPHICS/GTE/PROGRAM/MAINRDIV.C; src/mini/chocobo/chocobo.c
// has its own copy. The MAGIC renderers pass 0x1F8003FC, the last word of the
// scratchpad.
#ifndef PLATFORM_PSYZ
#define SetSpadStack(addr)                                                                                             \
    {                                                                                                                  \
        __asm__ volatile("move $8,%0" ::"r"(addr) : "$8", "memory");                                                   \
        __asm__ volatile("sw $sp,0($8)" ::: "$8", "memory");                                                           \
        __asm__ volatile("addiu $8,$8,-4" ::: "$8", "memory");                                                         \
        __asm__ volatile("move $sp,$8" ::: "$8", "$sp", "memory");                                                     \
    }
#define ResetSpadStack()                                                                                               \
    {                                                                                                                  \
        __asm__ volatile("addiu $sp,$sp,4" ::: "$sp", "memory");                                                       \
        __asm__ volatile("lw $sp,0($sp)" ::: "$sp", "memory");                                                         \
    }
#else
// The native build keeps its own stack.
#define SetSpadStack(addr)
#define ResetSpadStack()
#endif

#endif
