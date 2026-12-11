// Native build only: the data of the world map overlay (WORLD.BIN, loaded at
// 0x800A0000) that is still assembly on the PS1, its bss, and the fixed RAM
// areas above the bss that the world code names. Drafted from a failed link
// by a local script, then edited by hand. One definition per line, sorted by
// address. When a name here gets a definition in C, delete its line.
#include <game.h>
#include "../world/world.h"
#include "magic_native.h"

// An array that the C declares with no size gets the room it has on the PS1:
// the distance to the next symbol.
#define PS1_COUNT(type, bytes) (((bytes) + sizeof(type) - 1) / sizeof(type))

// Where the data lives. main decompresses WORLD.BIN to 0x800A0000 natively
// too, into the PSX RAM that src/pc/main.c maps. In the 32-bit build AT_PS1
// binds a name to its PS1 address: the initialised data has its values from
// the file, and the bss (0x800C80C0 to 0x800E5A38) and the RAM areas above it
// keep their PS1 places and neighbours. The 64-bit build is a link check
// only: there AT_PS1 is the plain definition, with zero for every value.
// Names that only world.c or world2.c declare get twice their PS1 room there.
#if __SIZEOF_POINTER__ == 4
#define AT_PS1(decl, name, addr) __asm__(".globl " #name "\n.set " #name ", " #addr)
// NATIVE_AT binds a name to a byte offset in a native object (32-bit only)
#define NATIVE_AT(name, base, off) __asm__(".globl " #name "\n.set " #name ", " #base " + " #off)
#else
#define AT_PS1(decl, name, addr) decl
#endif

AT_PS1(OT_TYPE* D_800BD130, D_800BD130, 0x800BD130);                                                  // world.h
AT_PS1(s32 D_800BD134, D_800BD134, 0x800BD134);                                                       // world.h
AT_PS1(s32 D_800BD138, D_800BD138, 0x800BD138);                                                       // world.h
AT_PS1(u8 D_800BD13C[0x8], D_800BD13C, 0x800BD13C);                                                   // world.c
AT_PS1(u8 D_800BD140[0x8], D_800BD140, 0x800BD140);                                                   // world.c
AT_PS1(s32 D_800BD144, D_800BD144, 0x800BD144);                                                       // world.h
AT_PS1(u32 D_800BD148[512], D_800BD148, 0x800BD148);                                                  // world.h
AT_PS1(WmYuffieEncounter D_800BD948[8], D_800BD948, 0x800BD948);                                      // world.h
AT_PS1(WmChocoboRating D_800BD968[32], D_800BD968, 0x800BD968);                                       // world.h
AT_PS1(WmEncounterSet D_800BD9E8[16][4], D_800BD9E8, 0x800BD9E8);                                     // world.h
AT_PS1(u16 D_800BE1E8[512], D_800BE1E8, 0x800BE1E8);                                                  // world.h
AT_PS1(u8 D_800BE5E8[0x200], D_800BE5E8, 0x800BE5E8);                                                 // world.c
AT_PS1(s16 D_800BE5F0[PS1_COUNT(s16, 0x1000)], D_800BE5F0, 0x800BE5F0);                               // world.h
AT_PS1(u8 D_800BF5F0[PS1_COUNT(u8, 0x600)], D_800BF5F0, 0x800BF5F0);                                  // world.h
AT_PS1(s32 D_800C65EC, D_800C65EC, 0x800C65EC);                                                       // world.h
AT_PS1(u8 D_800C6614[0x200], D_800C6614, 0x800C6614);                                                 // world.c
AT_PS1(s32 D_800C6628[PS1_COUNT(s32, 0x10)], D_800C6628, 0x800C6628);                                 // world.h
AT_PS1(s32 D_800C6638[PS1_COUNT(s32, 0x10)], D_800C6638, 0x800C6638);                                 // world.h
AT_PS1(u8 D_800C6670[0x200], D_800C6670, 0x800C6670);                                                 // world.c
AT_PS1(u8 D_800C6674[0x200], D_800C6674, 0x800C6674);                                                 // world.c
AT_PS1(u8 D_800C6678[PS1_COUNT(u8[8], 0xD0)][8], D_800C6678, 0x800C6678);                             // world.h
AT_PS1(u8 D_800C6748[PS1_COUNT(u8, 0x20)], D_800C6748, 0x800C6748);                                   // world.h
AT_PS1(CVECTOR D_800C6768, D_800C6768, 0x800C6768);                                                   // world.h
AT_PS1(CVECTOR D_800C676C, D_800C676C, 0x800C676C);                                                   // world.h
AT_PS1(MATRIX D_800C6808, D_800C6808, 0x800C6808);                                                    // world.h
AT_PS1(MATRIX D_800C6828, D_800C6828, 0x800C6828);                                                    // world.h
AT_PS1(MATRIX D_800C6848, D_800C6848, 0x800C6848);                                                    // world.h
AT_PS1(u8 D_800C6868[0x200], D_800C6868, 0x800C6868);                                                 // world.c
AT_PS1(u8 D_800C68A8[0x200], D_800C68A8, 0x800C68A8);                                                 // world.c
AT_PS1(WorldSoundArea D_800C68E8[3], D_800C68E8, 0x800C68E8);                                         // world.h
AT_PS1(u8 D_800C6924[0x200], D_800C6924, 0x800C6924);                                                 // world.c
AT_PS1(u8 D_800C6940, D_800C6940, 0x800C6940);                                                        // world.h
AT_PS1(u8 D_800C6A08[0x2], D_800C6A08, 0x800C6A08);                                                   // world.c
AT_PS1(WorldSpriteFrame D_800C6A10[PS1_COUNT(WorldSpriteFrame, 0x6CC)], D_800C6A10, 0x800C6A10);      // world.h
AT_PS1(SVECTOR D_800C70DC[PS1_COUNT(SVECTOR, 0x38)], D_800C70DC, 0x800C70DC);                         // world.h
AT_PS1(u8 D_800C7114[PS1_COUNT(u8[32], 0x1A0)][32], D_800C7114, 0x800C7114);                          // world.h
AT_PS1(u8 D_800C72B4[16][4], D_800C72B4, 0x800C72B4);                                                 // world.h
AT_PS1(u8 D_800C72F4[16], D_800C72F4, 0x800C72F4);                                                    // world.h
AT_PS1(u8 D_800C7304[16], D_800C7304, 0x800C7304);                                                    // world.h
AT_PS1(s32 D_800C73C4[6], D_800C73C4, 0x800C73C4);                                                    // world.h
AT_PS1(u8 D_800C73DC[0xC], D_800C73DC, 0x800C73DC);                                                   // world.c
AT_PS1(Yamada D_800C73E4[PS1_COUNT(Yamada, 0x68)], D_800C73E4, 0x800C73E4);                           // world.h
AT_PS1(Yamada D_800C744C[PS1_COUNT(Yamada, 0x58)], D_800C744C, 0x800C744C);                           // world.h
AT_PS1(u8 D_800C74A4[0x200], D_800C74A4, 0x800C74A4);                                                 // world.c
AT_PS1(s32 D_800C74C4[PS1_COUNT(s32, 0x18)], D_800C74C4, 0x800C74C4);                                 // world.h
AT_PS1(s32 D_800C74DC, D_800C74DC, 0x800C74DC);                                                       // world.h
AT_PS1(s32 D_800C74E0, D_800C74E0, 0x800C74E0);                                                       // world.h
AT_PS1(s32 D_800C74E4[PS1_COUNT(s32[2], 0x48)][2], D_800C74E4, 0x800C74E4);                           // world.h
AT_PS1(u8 D_800C752C, D_800C752C, 0x800C752C);                                                        // world.h
AT_PS1(s8 D_800C752D, D_800C752D, 0x800C752D);                                                        // world.h
AT_PS1(OT_TYPE* D_800C7530, D_800C7530, 0x800C7530);                                                  // world.h
AT_PS1(u8 D_800C7538[0x800], D_800C7538, 0x800C7538);                                                 // world2.c
AT_PS1(u8 D_800C7938[0xF08], D_800C7938, 0x800C7938);                                                 // world2.c
AT_PS1(u8* D_800C80BC, D_800C80BC, 0x800C80BC);                                                       // world.h
AT_PS1(u8 D_800C8100[0x788], D_800C8100, 0x800C8100);                                                 // world2.c
AT_PS1(u8 D_800C84C4[0x8], D_800C84C4, 0x800C84C4);                                                   // world.c
AT_PS1(u8 D_800C84C8[0x8], D_800C84C8, 0x800C84C8);                                                   // world.c
AT_PS1(u8 D_800C84CC[0x4], D_800C84CC, 0x800C84CC);                                                   // world.c
AT_PS1(u8 D_800C84D0[0x4], D_800C84D0, 0x800C84D0);                                                   // world.c
AT_PS1(s32 D_800C84D4, D_800C84D4, 0x800C84D4);                                                       // world.h
AT_PS1(u8 D_800C84D8[0x8], D_800C84D8, 0x800C84D8);                                                   // world.c
AT_PS1(u8 D_800C84DC[0x8], D_800C84DC, 0x800C84DC);                                                   // world.c
AT_PS1(u8 D_800C84E0[0x8], D_800C84E0, 0x800C84E0);                                                   // world.c
AT_PS1(u8 D_800C84E4[0x8], D_800C84E4, 0x800C84E4);                                                   // world.c
AT_PS1(u8 D_800C84E8[0x8], D_800C84E8, 0x800C84E8);                                                   // world.c
AT_PS1(u8 D_800C84EC[0x8], D_800C84EC, 0x800C84EC);                                                   // world.c
AT_PS1(s32 D_800C84F0, D_800C84F0, 0x800C84F0);                                                       // world.h
AT_PS1(u32* D_800D05DC, D_800D05DC, 0x800D05DC);                                                      // world.h
AT_PS1(u32* D_800D05E0, D_800D05E0, 0x800D05E0);                                                      // world.h
AT_PS1(WmDb* D_800D05E4, D_800D05E4, 0x800D05E4);                                                     // world.h
AT_PS1(s32 D_800D05E8, D_800D05E8, 0x800D05E8);                                                       // world.h
AT_PS1(WorldScriptData D_800D05EC, D_800D05EC, 0x800D05EC);                                           // world.h
AT_PS1(u32 D_800D75EC[14336], D_800D75EC, 0x800D75EC);                                                // world.h
AT_PS1(s32 D_800E55EC, D_800E55EC, 0x800E55EC);                                                       // world.h
AT_PS1(s32 D_800E55F0, D_800E55F0, 0x800E55F0);                                                       // world.h
AT_PS1(s32 D_800E55F4, D_800E55F4, 0x800E55F4);                                                       // world.h
AT_PS1(u8 D_800E55F8[0x8], D_800E55F8, 0x800E55F8);                                                   // world.c
AT_PS1(s32 D_800E55FC, D_800E55FC, 0x800E55FC);                                                       // world.h
AT_PS1(s32 D_800E5600, D_800E5600, 0x800E5600);                                                       // world.h
AT_PS1(s32 D_800E5604, D_800E5604, 0x800E5604);                                                       // world.h
AT_PS1(s32 D_800E5608, D_800E5608, 0x800E5608);                                                       // world.h
AT_PS1(s32 D_800E560C, D_800E560C, 0x800E560C);                                                       // world.h
AT_PS1(s32 D_800E5610, D_800E5610, 0x800E5610);                                                       // world.h
AT_PS1(s32 D_800E5614, D_800E5614, 0x800E5614);                                                       // world.h
AT_PS1(s32 D_800E5618, D_800E5618, 0x800E5618);                                                       // world.h
AT_PS1(s32 D_800E561C, D_800E561C, 0x800E561C);                                                       // world.h
AT_PS1(s32 D_800E5620, D_800E5620, 0x800E5620);                                                       // world.h
AT_PS1(s32 D_800E5624, D_800E5624, 0x800E5624);                                                       // world.h
AT_PS1(s32 D_800E5628, D_800E5628, 0x800E5628);                                                       // world.h
AT_PS1(s32 D_800E5630, D_800E5630, 0x800E5630);                                                       // world.h
AT_PS1(s32 D_800E5634, D_800E5634, 0x800E5634);                                                       // world.h
AT_PS1(s32 D_800E5638, D_800E5638, 0x800E5638);                                                       // world.h
AT_PS1(s32 D_800E563C, D_800E563C, 0x800E563C);                                                       // world.h
AT_PS1(s32 D_800E5640, D_800E5640, 0x800E5640);                                                       // world.h
AT_PS1(s32 D_800E5644, D_800E5644, 0x800E5644);                                                       // world.h
AT_PS1(s32 D_800E5648, D_800E5648, 0x800E5648);                                                       // world.h
AT_PS1(s32 D_800E564C, D_800E564C, 0x800E564C);                                                       // world.h
AT_PS1(s32 D_800E5650, D_800E5650, 0x800E5650);                                                       // world.h
AT_PS1(s32 D_800E5654, D_800E5654, 0x800E5654);                                                       // world.h
AT_PS1(s32 D_800E5658, D_800E5658, 0x800E5658);                                                       // world.h
AT_PS1(s32 D_800E565C, D_800E565C, 0x800E565C);                                                       // world.h
AT_PS1(s32 D_800E5660, D_800E5660, 0x800E5660);                                                       // world.h
AT_PS1(s32 D_800E5664, D_800E5664, 0x800E5664);                                                       // world.h
AT_PS1(s32 D_800E5668, D_800E5668, 0x800E5668);                                                       // world.h
AT_PS1(s32 D_800E566C, D_800E566C, 0x800E566C);                                                       // world.h
AT_PS1(s32 D_800E5670, D_800E5670, 0x800E5670);                                                       // world.h
AT_PS1(s32 D_800E5674, D_800E5674, 0x800E5674);                                                       // world.h
AT_PS1(s32 D_800E5678, D_800E5678, 0x800E5678);                                                       // world.h
AT_PS1(u8 D_800E567C[0x8], D_800E567C, 0x800E567C);                                                   // world.c
AT_PS1(MATRIX D_800E5698, D_800E5698, 0x800E5698);                                                    // world.h
AT_PS1(MATRIX D_800E56B8, D_800E56B8, 0x800E56B8);                                                    // world.h
AT_PS1(s16 D_800E56D8, D_800E56D8, 0x800E56D8);                                                       // world.h
AT_PS1(s32 D_800E56F4, D_800E56F4, 0x800E56F4);                                                       // world.h
AT_PS1(s32 D_800E56F8, D_800E56F8, 0x800E56F8);                                                       // world.h
AT_PS1(u8 D_800E56FC[0x20], D_800E56FC, 0x800E56FC);                                                  // world.c
AT_PS1(u8 D_800E570C[0x8], D_800E570C, 0x800E570C);                                                   // world.c
AT_PS1(u8 D_800E5710[0x8], D_800E5710, 0x800E5710);                                                   // world.c
AT_PS1(s32 D_800E5714, D_800E5714, 0x800E5714);                                                       // world.h
AT_PS1(WorldListNode D_800E5718[PS1_COUNT(WorldListNode, 0x48)], D_800E5718, 0x800E5718);             // world.h
AT_PS1(WorldListNode* D_800E5760, D_800E5760, 0x800E5760);                                            // world.h
AT_PS1(WorldListNode* D_800E5764, D_800E5764, 0x800E5764);                                            // world.h
AT_PS1(WorldListNode* D_800E5768, D_800E5768, 0x800E5768);                                            // world.h
AT_PS1(WorldListNode D_800E576C[PS1_COUNT(WorldListNode, 0xA0)], D_800E576C, 0x800E576C);             // world.h
AT_PS1(WorldListNode* D_800E580C, D_800E580C, 0x800E580C);                                            // world.h
AT_PS1(WorldListNode* D_800E5810, D_800E5810, 0x800E5810);                                            // world.h
AT_PS1(s32 D_800E5814, D_800E5814, 0x800E5814);                                                       // world.h
AT_PS1(s32 D_800E5818, D_800E5818, 0x800E5818);                                                       // world.h
AT_PS1(s32 D_800E581C, D_800E581C, 0x800E581C);                                                       // world.h
AT_PS1(s32 D_800E5820, D_800E5820, 0x800E5820);                                                       // world.h
AT_PS1(s32 D_800E5824, D_800E5824, 0x800E5824);                                                       // world.h
AT_PS1(s32 D_800E5828, D_800E5828, 0x800E5828);                                                       // world.h
AT_PS1(WorldChunkNode D_800E582C[64], D_800E582C, 0x800E582C);                                        // world.h
AT_PS1(WorldChunkNode* D_800E5A2C, D_800E5A2C, 0x800E5A2C);                                           // world.h
AT_PS1(WorldChunkNode* D_800E5A30, D_800E5A30, 0x800E5A30);                                           // world.h
AT_PS1(s32 D_800E5A34, D_800E5A34, 0x800E5A34);                                                       // world.h
AT_PS1(u8 D_800E5A38[PS1_COUNT(u8[4608], 0x24000)][4608], D_800E5A38, 0x800E5A38);                    // world.h
AT_PS1(WorldChunkHeader D_80109A38[32], D_80109A38, 0x80109A38);                                      // world.h
AT_PS1(WorldChunkHeader* D_80109D38, D_80109D38, 0x80109D38);                                         // world.h
AT_PS1(WorldChunkHeader* D_80109D3C, D_80109D3C, 0x80109D3C);                                         // world.h
AT_PS1(WorldChunkHeader* D_80109D40, D_80109D40, 0x80109D40);                                         // world.h
AT_PS1(VECTOR D_80109D44, D_80109D44, 0x80109D44);                                                    // world.h
AT_PS1(s32 D_80109D54, D_80109D54, 0x80109D54);                                                       // world.h
AT_PS1(s32 D_80109D58, D_80109D58, 0x80109D58);                                                       // world.h
AT_PS1(u8* D_80109D5C, D_80109D5C, 0x80109D5C);                                                       // world.h
AT_PS1(u8* D_80109D60, D_80109D60, 0x80109D60);                                                       // world.h
AT_PS1(s32 D_80109D64, D_80109D64, 0x80109D64);                                                       // world.h
AT_PS1(s32 D_80109D68, D_80109D68, 0x80109D68);                                                       // world.h
AT_PS1(s32 D_80109D6C, D_80109D6C, 0x80109D6C);                                                       // world.h
AT_PS1(s32 D_80109D70, D_80109D70, 0x80109D70);                                                       // world.h
AT_PS1(WorldActor* D_8010AD34, D_8010AD34, 0x8010AD34);                                               // world.h
AT_PS1(WorldActor* D_8010AD38, D_8010AD38, 0x8010AD38);                                               // world.h
AT_PS1(WorldActor* D_8010AD3C, D_8010AD3C, 0x8010AD3C);                                               // world.h
AT_PS1(WorldActor* D_8010AD40, D_8010AD40, 0x8010AD40);                                               // world.h
AT_PS1(s16 D_8010AD44, D_8010AD44, 0x8010AD44);                                                       // world.h
AT_PS1(s16 D_8010AD48, D_8010AD48, 0x8010AD48);                                                       // world.h
AT_PS1(s16 D_8010AD4C, D_8010AD4C, 0x8010AD4C);                                                       // world.h
AT_PS1(u8* D_8010AD50, D_8010AD50, 0x8010AD50);                                                       // world.h
AT_PS1(s32 D_8010AD54, D_8010AD54, 0x8010AD54);                                                       // world.h
AT_PS1(s32 D_8010AD58, D_8010AD58, 0x8010AD58);                                                       // world.h
AT_PS1(s32 D_8010AD5C, D_8010AD5C, 0x8010AD5C);                                                       // world.h
AT_PS1(s32 D_8010AD60, D_8010AD60, 0x8010AD60);                                                       // world.h
AT_PS1(s32 D_8010AD64, D_8010AD64, 0x8010AD64);                                                       // world.h
AT_PS1(WorldScriptData* D_8010AD68, D_8010AD68, 0x8010AD68);                                          // world.h
AT_PS1(u16* D_8010AD6C, D_8010AD6C, 0x8010AD6C);                                                      // world.h
AT_PS1(Unk8010AD70 D_8010AD70[1], D_8010AD70, 0x8010AD70);                                            // world.h
AT_PS1(Unk8010AD70* D_8010AD90, D_8010AD90, 0x8010AD90);                                              // world.h
AT_PS1(u8* D_8010AD94[4], D_8010AD94, 0x8010AD94);                                                    // world.h
AT_PS1(u8 D_8010ADA4[64], D_8010ADA4, 0x8010ADA4);                                                    // world.h
AT_PS1(WorldActor* D_8010ADE4, D_8010ADE4, 0x8010ADE4);                                               // world.h
AT_PS1(s32 D_8010ADE8, D_8010ADE8, 0x8010ADE8);                                                       // world.h
AT_PS1(s32 D_8010ADEC, D_8010ADEC, 0x8010ADEC);                                                       // world.h
AT_PS1(s16 D_8010ADF0, D_8010ADF0, 0x8010ADF0);                                                       // world.h
AT_PS1(VECTOR D_8010ADF4[3], D_8010ADF4, 0x8010ADF4);                                                 // world.h
AT_PS1(s32 D_8010AE24[2], D_8010AE24, 0x8010AE24);                                                    // world.h
AT_PS1(s32 D_8010AE2C[2], D_8010AE2C, 0x8010AE2C);                                                    // world.h
AT_PS1(VECTOR D_8010AE34, D_8010AE34, 0x8010AE34);                                                    // world.h
AT_PS1(u8 D_8010AE44[0x8], D_8010AE44, 0x8010AE44);                                                   // world.c
AT_PS1(u8 D_8010AE48[0x8], D_8010AE48, 0x8010AE48);                                                   // world.c
AT_PS1(s32 D_8010AE4C, D_8010AE4C, 0x8010AE4C);                                                       // world.h
AT_PS1(s32 D_8010AE50, D_8010AE50, 0x8010AE50);                                                       // world.h
AT_PS1(s32 D_8010AE54, D_8010AE54, 0x8010AE54);                                                       // world.h
AT_PS1(s32 D_8010AE58, D_8010AE58, 0x8010AE58);                                                       // world.h
AT_PS1(u8 D_8010AE5C[521], D_8010AE5C, 0x8010AE5C);                                                   // world.h
AT_PS1(s32 D_8010B080, D_8010B080, 0x8010B080);                                                       // world.h
AT_PS1(s32 D_8010B174, D_8010B174, 0x8010B174);                                                       // world.h
AT_PS1(Unk8010B178 D_8010B178[16], D_8010B178, 0x8010B178);                                           // world.h
AT_PS1(Unk8010B3B8* D_8010B3B8, D_8010B3B8, 0x8010B3B8);                                              // world.h
AT_PS1(s32 D_8010B47C[3], D_8010B47C, 0x8010B47C);                                                    // world.h
AT_PS1(s32 D_8010B488[PS1_COUNT(s32, 0xC)], D_8010B488, 0x8010B488);                                  // world.h
AT_PS1(s32 D_8010B494[PS1_COUNT(s32, 0xC)], D_8010B494, 0x8010B494);                                  // world.h
AT_PS1(s32 D_8010B4A0[PS1_COUNT(s32, 0xC)], D_8010B4A0, 0x8010B4A0);                                  // world.h
AT_PS1(u8 D_8010B4AC[0x1000], D_8010B4AC, 0x8010B4AC);                                                // world.c
AT_PS1(u8 D_8010BCAC[0x800], D_8010BCAC, 0x8010BCAC);                                                 // world.c
AT_PS1(u8 D_8010C0AC[0x400], D_8010C0AC, 0x8010C0AC);                                                 // world.c
AT_PS1(WorldZolomSegment D_8010C2AC[48], D_8010C2AC, 0x8010C2AC);                                     // world.h
AT_PS1(WorldZolomSegment* D_8010C42C, D_8010C42C, 0x8010C42C);                                        // world.h
AT_PS1(s16 D_8010C7F0, D_8010C7F0, 0x8010C7F0);                                                       // world.h
AT_PS1(s16 D_8010C7F4, D_8010C7F4, 0x8010C7F4);                                                       // world.h
AT_PS1(s16 D_8010C7F8, D_8010C7F8, 0x8010C7F8);                                                       // world.h
AT_PS1(s32 D_8010C800, D_8010C800, 0x8010C800);                                                       // world.h
AT_PS1(s32 D_8010C804, D_8010C804, 0x8010C804);                                                       // world.h
AT_PS1(s32 D_8010C808, D_8010C808, 0x8010C808);                                                       // world.h
AT_PS1(WorldStoredTriangle D_8010C80C[PS1_COUNT(WorldStoredTriangle, 0x30)], D_8010C80C, 0x8010C80C); // world.h
AT_PS1(WorldTriangleRef D_8010C83C[PS1_COUNT(WorldTriangleRef, 0x1E0)], D_8010C83C, 0x8010C83C);      // world.h
AT_PS1(WorldTriangleRef* D_8010CA1C, D_8010CA1C, 0x8010CA1C);                                         // world.h
AT_PS1(WorldTriangleRef* D_8010CA20, D_8010CA20, 0x8010CA20);                                         // world.h
AT_PS1(WorldChunkHeader* D_8010CA24[20], D_8010CA24, 0x8010CA24);                                     // world.h
AT_PS1(WorldChunkHeader** D_8010CA74, D_8010CA74, 0x8010CA74);                                        // world.h
AT_PS1(s32 D_8010CA78, D_8010CA78, 0x8010CA78);                                                       // world.h
AT_PS1(u8 D_8010CA7C[0x4], D_8010CA7C, 0x8010CA7C);                                                   // world.c
AT_PS1(u8 D_8010CA80[0x4], D_8010CA80, 0x8010CA80);                                                   // world.c
AT_PS1(u8 D_8010CA84[0x10], D_8010CA84, 0x8010CA84);                                                  // world.c
AT_PS1(s32 D_8010CA8C, D_8010CA8C, 0x8010CA8C);                                                       // world.h
AT_PS1(u8 D_8010CA90[0x60], D_8010CA90, 0x8010CA90);                                                  // world.c
AT_PS1(WorldTriangleRef* D_8010CAC0[3], D_8010CAC0, 0x8010CAC0);                                      // world.h
AT_PS1(s32 D_8010CACC[3], D_8010CACC, 0x8010CACC);                                                    // world.h
AT_PS1(u8 D_8010CAD8[0x18], D_8010CAD8, 0x8010CAD8);                                                  // world.c
AT_PS1(u8 D_8010CAE4[0x18], D_8010CAE4, 0x8010CAE4);                                                  // world.c
AT_PS1(s32 D_8010CAF0, D_8010CAF0, 0x8010CAF0);                                                       // world.h
AT_PS1(s32 D_8010CAF4, D_8010CAF4, 0x8010CAF4);                                                       // world.h
AT_PS1(s32 D_8010CAF8, D_8010CAF8, 0x8010CAF8);                                                       // world.h
AT_PS1(s16 D_8010CAFC, D_8010CAFC, 0x8010CAFC);                                                       // world.h
AT_PS1(s16 D_8010CB00, D_8010CB00, 0x8010CB00);                                                       // world.h
AT_PS1(s16 D_8010CB04, D_8010CB04, 0x8010CB04);                                                       // world.h
AT_PS1(s16 D_8010CB08, D_8010CB08, 0x8010CB08);                                                       // world.h
AT_PS1(s16 D_8010CB0C, D_8010CB0C, 0x8010CB0C);                                                       // world.h
AT_PS1(s16 D_8010CB10, D_8010CB10, 0x8010CB10);                                                       // world.h
AT_PS1(u32 D_8010CB14, D_8010CB14, 0x8010CB14);                                                       // world.h
AT_PS1(s32 D_8010CB18, D_8010CB18, 0x8010CB18);                                                       // world.h
AT_PS1(s32 D_8010CB1C, D_8010CB1C, 0x8010CB1C);                                                       // world.h
AT_PS1(s32 D_8010CB20, D_8010CB20, 0x8010CB20);                                                       // world.h
AT_PS1(u8* D_8010D9A4, D_8010D9A4, 0x8010D9A4);                                                       // world.h
AT_PS1(WorldSprite* D_8010D9A8, D_8010D9A8, 0x8010D9A8);                                              // world.h
AT_PS1(s32 D_8010D9AC, D_8010D9AC, 0x8010D9AC);                                                       // world.h
AT_PS1(s32 D_8010D9B0, D_8010D9B0, 0x8010D9B0);                                                       // world.h
AT_PS1(s32 D_8010D9B4, D_8010D9B4, 0x8010D9B4);                                                       // world.h
AT_PS1(WorldEffectSlot D_8010D9B8[2], D_8010D9B8, 0x8010D9B8);                                        // world.h
AT_PS1(s32 D_8010D9C0[8192], D_8010D9C0, 0x8010D9C0);                                                 // world.h
AT_PS1(s32 D_801159C0[7], D_801159C0, 0x801159C0);                                                    // world.h
AT_PS1(s32 D_801159DC, D_801159DC, 0x801159DC);                                                       // world.h
AT_PS1(s32 D_801159E0, D_801159E0, 0x801159E0);                                                       // world.h
AT_PS1(s8 D_801159E8[PS1_COUNT(s8, 0x2C)], D_801159E8, 0x801159E8);                                   // world.h
AT_PS1(s8 D_80115A14[PS1_COUNT(s8, 0x2C)], D_80115A14, 0x80115A14);                                   // world.h
AT_PS1(WmPackModels* D_80115A40, D_80115A40, 0x80115A40);                                             // world.h
AT_PS1(s32 D_80115A44, D_80115A44, 0x80115A44);                                                       // world.h
AT_PS1(s32 D_80115A48, D_80115A48, 0x80115A48);                                                       // world.h
AT_PS1(s32 D_80115A4C, D_80115A4C, 0x80115A4C);                                                       // world.h
AT_PS1(s32 D_80115A50, D_80115A50, 0x80115A50);                                                       // world.h
AT_PS1(s32 D_80115A54, D_80115A54, 0x80115A54);                                                       // world.h
AT_PS1(s32 D_80115A58, D_80115A58, 0x80115A58);                                                       // world.h
AT_PS1(s32 D_80115A5C, D_80115A5C, 0x80115A5C);                                                       // world.h
AT_PS1(s32 D_80115A60, D_80115A60, 0x80115A60);                                                       // world.h
AT_PS1(s32 D_80115A64, D_80115A64, 0x80115A64);                                                       // world.h
AT_PS1(s32 D_80115A68, D_80115A68, 0x80115A68);                                                       // world.h
AT_PS1(u8 D_80115A6C[PS1_COUNT(u8, 0x800)], D_80115A6C, 0x80115A6C);                                  // world.h
AT_PS1(s32 D_8011626C, D_8011626C, 0x8011626C);                                                       // world.h
AT_PS1(s32 D_80116270, D_80116270, 0x80116270);                                                       // world.h
AT_PS1(s32 D_80116274, D_80116274, 0x80116274);                                                       // world.h
AT_PS1(s32 D_80116278, D_80116278, 0x80116278);                                                       // world.h
AT_PS1(s32 D_8011627C, D_8011627C, 0x8011627C);                                                       // world.h
AT_PS1(s32 D_80116280, D_80116280, 0x80116280);                                                       // world.h
AT_PS1(s32 D_80116284, D_80116284, 0x80116284);                                                       // world.h
AT_PS1(s16 D_80116288, D_80116288, 0x80116288);                                                       // world.h
AT_PS1(s16 D_8011628C, D_8011628C, 0x8011628C);                                                       // world.h
AT_PS1(s16 D_80116290, D_80116290, 0x80116290);                                                       // world.h
AT_PS1(u8* D_80116298, D_80116298, 0x80116298);                                                       // world.h
AT_PS1(s16 D_8011629C[1], D_8011629C, 0x8011629C);                                                    // world.h
AT_PS1(s16 D_801162A0[1], D_801162A0, 0x801162A0);                                                    // world.h
AT_PS1(s16 D_801162A4[1], D_801162A4, 0x801162A4);                                                    // world.h
AT_PS1(s16 D_801162A8[1], D_801162A8, 0x801162A8);                                                    // world.h
AT_PS1(s16 D_801162AC[1], D_801162AC, 0x801162AC);                                                    // world.h
AT_PS1(u8* D_801162B0[1], D_801162B0, 0x801162B0);                                                    // world.h
AT_PS1(u8 D_801162B4[1][256], D_801162B4, 0x801162B4);                                                // world.h
AT_PS1(u8 D_801163B4[1][4], D_801163B4, 0x801163B4);                                                  // world.h
AT_PS1(u16 D_801163B8[1][4], D_801163B8, 0x801163B8);                                                 // world.h
AT_PS1(s16 D_801163C0[1], D_801163C0, 0x801163C0);                                                    // world.h
AT_PS1(s16 D_801163C4[1], D_801163C4, 0x801163C4);                                                    // world.h
AT_PS1(u8 D_801163C8[1][8], D_801163C8, 0x801163C8);                                                  // world.h
AT_PS1(s16 D_801163D0[1], D_801163D0, 0x801163D0);                                                    // world.h
AT_PS1(s32 D_801163D4, D_801163D4, 0x801163D4);                                                       // world.h
AT_PS1(s32 D_801163D8, D_801163D8, 0x801163D8);                                                       // world.h
AT_PS1(s32 D_801163DC, D_801163DC, 0x801163DC);                                                       // world.h
AT_PS1(s8 D_801163E0, D_801163E0, 0x801163E0);                                                        // world.h
AT_PS1(s8* D_801163E8, D_801163E8, 0x801163E8);                                                       // world.h
AT_PS1(s32 D_801163EC, D_801163EC, 0x801163EC);                                                       // world.h
AT_PS1(s32 D_801164F8, D_801164F8, 0x801164F8);                                                       // world.h
AT_PS1(s32 D_801164FC, D_801164FC, 0x801164FC);                                                       // world.h
AT_PS1(s32 D_80116500, D_80116500, 0x80116500);                                                       // world.h
AT_PS1(s32 D_80116508, D_80116508, 0x80116508);                                                       // world.h
AT_PS1(s32 D_8011650C, D_8011650C, 0x8011650C);                                                       // world.h
AT_PS1(s32 D_80116510, D_80116510, 0x80116510);                                                       // world.h
AT_PS1(u8 D_8013A800, D_8013A800, 0x8013A800);                                                        // world.h
AT_PS1(FieldModelEntry* D_8013A804, D_8013A804, 0x8013A804);                                          // world.h
AT_PS1(u32 D_8014A608, D_8014A608, 0x8014A608);                                                       // world.h
AT_PS1(FieldModelEntry* D_8014A610, D_8014A610, 0x8014A610);                                          // world.h

// Natively larger, so not bound: every name below holds GPU primitives, and a
// PSY-Z primitive tag has 8 bytes (docs/native/native-forms.md). These get
// native storage. D_8010B068 is one too: world.h declares it u8, and the C
// steps through it by sizeof(DR_MODE).
SPRT D_800C6648[2];
POLY_G4 D_800C6770[2];
POLY_FT4 D_800C67B8[2];
POLY_FT4 D_800C7314[2];
SPRT D_800C7364[2];
POLY_G3 D_800C738C[2];
WmDb D_800C84F4[2];
DR_MODE D_800E5680[2];
DR_MODE D_800E56DC[2];
POLY_FT4 D_8010B084[2][3];
SPRT D_8010B3BC[2][3];
DR_MODE D_8010B434[2][3];
POLY_FT4 D_8010C430[2][12];
SPRT_8 D_801163F0[2][6];
DR_MODE D_801164B0[2];
DR_MODE D_801164C8[2];
DR_MODE D_801164E0[2];
static DR_MODE s_WmSkyboxDrawModes[2] __attribute__((used));
__asm__(".globl D_8010B068\n.set D_8010B068, s_WmSkyboxDrawModes");

// The actors are one array on the PS1, and WmInitAllEntityStructs links the
// free pool through it: D_8010AC54 is the entry after D_80109F34[14]. The
// effect sprites are 32 entries of a pool that InitEffectPool links by their
// size; D_8010D930 is the last one. Both pools keep that order natively.
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(WorldActor) == 232, "the NATIVE_AT offsets below");
_Static_assert(sizeof(WorldSprite) == 124, "the NATIVE_AT offset below");
static WorldActor s_WmActors[18] __attribute__((used));
NATIVE_AT(D_80109D74, s_WmActors, 0);
NATIVE_AT(D_80109E54, s_WmActors, 232);
NATIVE_AT(D_80109F34, s_WmActors, 464);
NATIVE_AT(D_8010AC54, s_WmActors, 3944);
static WorldSprite s_WmEffectSprites[32] __attribute__((used));
NATIVE_AT(D_8010CB24, s_WmEffectSprites, 0);
NATIVE_AT(D_8010D930, s_WmEffectSprites, 3844);
#else
WorldActor D_80109D74;
WorldActor D_80109E54;
WorldActor D_80109F34[15];
WorldActor D_8010AC54;
u8 D_8010CB24[32 * sizeof(WorldSprite)];
s32 D_8010D930;
#endif

// The terrain primitives of the two render buffers. On the PS1 they fill
// 0x801BD800 and 0x801DE000, 3328 POLY_GT3 each (WmLoadTxzDataAndInit); a
// native POLY_GT3 is 4 bytes larger.
POLY_GT3 g_WmTerrainPrims[2][WM_TERRAIN_PRIMS];

// The model packets that the PS1 builds at 0x80117000 and 0x8014FC00, with
// room for native primitives (world.c, WM_SET_MODEL_PACKETS)
u8 g_WmSetModelPackets[(0x8013A7CC - 0x80117000) * 5 / 4];
u8 g_WmPcModelPackets[(0x80156000 - 0x8014FC00) * 5 / 4];
// The streamed pack starts in map buffer 2; on the PS1 its packets can use
// the rest of the map area. Native packets need up to 5/4 of that space.
u8 g_WmPackModelPackets[(0x801BD800 - 0x8016D000) * 5 / 4] __attribute__((aligned(4)));

// WORLD_Main calls this natively before anything else. The file initialises
// these primitives in PS1 layout (positions, texture coordinates, CLUTs and
// colours), and the code sets only some of their fields.
void NativeWorldInit(void) {
    NativePs1PrimCopy(D_800C6648, sizeof(D_800C6648), sizeof(SPRT), 0x800C6648);
    NativePs1PrimCopy(D_800C6770, sizeof(D_800C6770), sizeof(POLY_G4), 0x800C6770);
    NativePs1PrimCopy(D_800C67B8, sizeof(D_800C67B8), sizeof(POLY_FT4), 0x800C67B8);
    NativePs1PrimCopy(D_800C7314, sizeof(D_800C7314), sizeof(POLY_FT4), 0x800C7314);
    NativePs1PrimCopy(D_800C7364, sizeof(D_800C7364), sizeof(SPRT), 0x800C7364);
    NativePs1PrimCopy(D_800C738C, sizeof(D_800C738C), sizeof(POLY_G3), 0x800C738C);
}
