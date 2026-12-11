// clang-format off
#ifndef INLINE_C_H
#define INLINE_C_H
#include <libgte.h>

#ifdef PLATFORM_PSYZ

// PSY-Z has a software GTE. Its <libgte.h>, included above, maps the SDK gte_* macros to Psyz_Gte*
// functions, and <psyz/gte.h> declares them. This branch adds only what PSY-Z lacks. Never define an
// empty macro here: it replaces the working one, and the caller then reads stale results from memory.
#include <psyz/gte.h>

// Every macro of the PS1 branch that this branch leaves to PSY-Z. A name PSY-Z drops must stop the
// build here: the native build allows implicit declarations, and a static library hides the missing symbol.
#if !defined(gte_ldv0) || !defined(gte_ldv3) || !defined(gte_ldv3c) || !defined(gte_ldrgb) ||		\
	!defined(gte_lddp) || !defined(gte_strgb) || !defined(gte_SetGeomScreen) ||			\
	!defined(gte_SetRotMatrix) || !defined(gte_SetTransMatrix) || !defined(gte_SetLightMatrix) ||	\
	!defined(gte_SetColorMatrix) || !defined(gte_rtps) || !defined(gte_rtpt) || !defined(gte_rt) ||	\
	!defined(gte_rtv0) || !defined(gte_nclip) || !defined(gte_nccs) || !defined(gte_stsxy) ||	\
	!defined(gte_stsxy3) || !defined(gte_stsxy3_g3) || !defined(gte_stsz) || !defined(gte_stsz3) ||	\
	!defined(gte_stszotz) || !defined(gte_stflg) || !defined(gte_readflg) || !defined(gte_stopz) ||	\
	!defined(gte_stlvnl) || !defined(gte_dpcs) || !defined(gte_SetFarColor) ||			\
	!defined(gte_ldclmv) || !defined(gte_stclmv) || !defined(gte_ldlv0) || !defined(gte_stlvl) ||	\
	!defined(gte_stotz) || !defined(gte_ldrgb3) || !defined(gte_strgb3)
#error "PSY-Z <libgte.h> lacks a gte_* macro that inline_c.h takes from it"
#endif

// src/pc/gte_native.c
void GteNativeLdcv(const unsigned char* rgb);
void GteNativeLoadLzcs(unsigned int value);
unsigned int GteNativeDataRead(unsigned int reg);
void GteNativeSetBackColorRaw(int rbk, int gbk, int bbk);

void GteNativeLdlvl(const int* vector);
void GteNativeLdsv(const unsigned short* vector);
void GteNativeLdfcdir(int rfc, int gfc, int bfc);

// IR1, IR2 and IR3 from three words
#ifndef gte_ldlvl
#define gte_ldlvl(r0) GteNativeLdlvl((const int*)(r0))
#endif

// IR1, IR2 and IR3 from three halfwords
#ifndef gte_ldsv
#define gte_ldsv(r0) GteNativeLdsv((const unsigned short*)(r0))
#endif

// RFC, GFC and BFC as given. gte_SetFarColor multiplies each value by 16; this one does not.
#ifndef gte_ldfcdir
#define gte_ldfcdir(r0, r1, r2) GteNativeLdfcdir(r0, r1, r2)
#endif

// The GTE commands of the PS1 branch that PSY-Z has no macro for. Each one is the command word without
// the coprocessor bits. A name PSY-Z defines keeps the PSY-Z form.
#ifndef gte_rtv1
#define gte_rtv1() Psyz_GteCommand(0x0048E012)
#endif
#ifndef gte_rtv2
#define gte_rtv2() Psyz_GteCommand(0x00496012)
#endif
#ifndef gte_rtir
#define gte_rtir() Psyz_GteCommand(0x0049E012)
#endif
#ifndef gte_rtir_sf0
#define gte_rtir_sf0() Psyz_GteCommand(0x0041E012)
#endif
#ifndef gte_rtv0tr
#define gte_rtv0tr() Psyz_GteCommand(0x00480012)
#endif
#ifndef gte_rtv1tr
#define gte_rtv1tr() Psyz_GteCommand(0x00488012)
#endif
#ifndef gte_rtv2tr
#define gte_rtv2tr() Psyz_GteCommand(0x00490012)
#endif
#ifndef gte_rtirtr
#define gte_rtirtr() Psyz_GteCommand(0x00498012)
#endif
#ifndef gte_rtv0bk
#define gte_rtv0bk() Psyz_GteCommand(0x00482012)
#endif
#ifndef gte_rtv1bk
#define gte_rtv1bk() Psyz_GteCommand(0x0048A012)
#endif
#ifndef gte_rtv2bk
#define gte_rtv2bk() Psyz_GteCommand(0x00492012)
#endif
#ifndef gte_rtirbk
#define gte_rtirbk() Psyz_GteCommand(0x0049A012)
#endif
#ifndef gte_ll
#define gte_ll() Psyz_GteCommand(0x004A6412)
#endif
#ifndef gte_llv0
#define gte_llv0() Psyz_GteCommand(0x004A6012)
#endif
#ifndef gte_llv1
#define gte_llv1() Psyz_GteCommand(0x004AE012)
#endif
#ifndef gte_llv2
#define gte_llv2() Psyz_GteCommand(0x004B6012)
#endif
#ifndef gte_llir
#define gte_llir() Psyz_GteCommand(0x004BE012)
#endif
#ifndef gte_llv0tr
#define gte_llv0tr() Psyz_GteCommand(0x004A0012)
#endif
#ifndef gte_llv1tr
#define gte_llv1tr() Psyz_GteCommand(0x004A8012)
#endif
#ifndef gte_llv2tr
#define gte_llv2tr() Psyz_GteCommand(0x004B0012)
#endif
#ifndef gte_llirtr
#define gte_llirtr() Psyz_GteCommand(0x004B8012)
#endif
#ifndef gte_llv0bk
#define gte_llv0bk() Psyz_GteCommand(0x004A2012)
#endif
#ifndef gte_llv1bk
#define gte_llv1bk() Psyz_GteCommand(0x004AA012)
#endif
#ifndef gte_llv2bk
#define gte_llv2bk() Psyz_GteCommand(0x004B2012)
#endif
#ifndef gte_llirbk
#define gte_llirbk() Psyz_GteCommand(0x004BA012)
#endif
#ifndef gte_lc
#define gte_lc() Psyz_GteCommand(0x004DA412)
#endif
#ifndef gte_lcv0
#define gte_lcv0() Psyz_GteCommand(0x004C6012)
#endif
#ifndef gte_lcv1
#define gte_lcv1() Psyz_GteCommand(0x004CE012)
#endif
#ifndef gte_lcv2
#define gte_lcv2() Psyz_GteCommand(0x004D6012)
#endif
#ifndef gte_lcir
#define gte_lcir() Psyz_GteCommand(0x004DE012)
#endif
#ifndef gte_lcv0tr
#define gte_lcv0tr() Psyz_GteCommand(0x004C0012)
#endif
#ifndef gte_lcv1tr
#define gte_lcv1tr() Psyz_GteCommand(0x004C8012)
#endif
#ifndef gte_lcv2tr
#define gte_lcv2tr() Psyz_GteCommand(0x004D0012)
#endif
#ifndef gte_lcirtr
#define gte_lcirtr() Psyz_GteCommand(0x004D8012)
#endif
#ifndef gte_lcv0bk
#define gte_lcv0bk() Psyz_GteCommand(0x004C2012)
#endif
#ifndef gte_lcv1bk
#define gte_lcv1bk() Psyz_GteCommand(0x004CA012)
#endif
#ifndef gte_lcv2bk
#define gte_lcv2bk() Psyz_GteCommand(0x004D2012)
#endif
#ifndef gte_lcirbk
#define gte_lcirbk() Psyz_GteCommand(0x004DA012)
#endif
#ifndef gte_dpcl
#define gte_dpcl() Psyz_GteCommand(0x00680029)
#endif
#ifndef gte_dpct
#define gte_dpct() Psyz_GteCommand(0x00F8002A)
#endif
#ifndef gte_intpl
#define gte_intpl() Psyz_GteCommand(0x00980011)
#endif
#ifndef gte_sqr12
#define gte_sqr12() Psyz_GteCommand(0x00A80428)
#endif
#ifndef gte_sqr0
#define gte_sqr0() Psyz_GteCommand(0x00A00428)
#endif
#ifndef gte_ncs
#define gte_ncs() Psyz_GteCommand(0x00C8041E)
#endif
#ifndef gte_nct
#define gte_nct() Psyz_GteCommand(0x00D80420)
#endif
#ifndef gte_ncds
#define gte_ncds() Psyz_GteCommand(0x00E80413)
#endif
#ifndef gte_ncdt
#define gte_ncdt() Psyz_GteCommand(0x00F80416)
#endif
#ifndef gte_ncct
#define gte_ncct() Psyz_GteCommand(0x0118043F)
#endif
#ifndef gte_cdp
#define gte_cdp() Psyz_GteCommand(0x01280414)
#endif
#ifndef gte_cc
#define gte_cc() Psyz_GteCommand(0x0138041C)
#endif
#ifndef gte_avsz3
#define gte_avsz3() Psyz_GteCommand(0x0158002D)
#endif
#ifndef gte_avsz4
#define gte_avsz4() Psyz_GteCommand(0x0168002E)
#endif
#ifndef gte_op12
#define gte_op12() Psyz_GteCommand(0x0178000C)
#endif
#ifndef gte_op0
#define gte_op0() Psyz_GteCommand(0x0170000C)
#endif
#ifndef gte_gpf12
#define gte_gpf12() Psyz_GteCommand(0x0198003D)
#endif
#ifndef gte_gpf0
#define gte_gpf0() Psyz_GteCommand(0x0190003D)
#endif
#ifndef gte_gpl12
#define gte_gpl12() Psyz_GteCommand(0x01A8003E)
#endif

// Register-level access: one GTE data register and one C value. gte_ld* is mtc2, gte_st* and
// gte_read* are mfc2. A name PSY-Z defines keeps the PSY-Z form.
#ifndef gte_ldVXY0
#define gte_ldVXY0(r0) Psyz_GteDataWrite(0, r0)
#endif
#ifndef gte_ldVZ0
#define gte_ldVZ0(r0) Psyz_GteDataWrite(1, r0)
#endif
#ifndef gte_ldVXY1
#define gte_ldVXY1(r0) Psyz_GteDataWrite(2, r0)
#endif
#ifndef gte_ldVZ1
#define gte_ldVZ1(r0) Psyz_GteDataWrite(3, r0)
#endif
#ifndef gte_ldVXY2
#define gte_ldVXY2(r0) Psyz_GteDataWrite(4, r0)
#endif
#ifndef gte_ldVZ2
#define gte_ldVZ2(r0) Psyz_GteDataWrite(5, r0)
#endif
#ifndef gte_ldSXY2
#define gte_ldSXY2(r0) Psyz_GteDataWrite(14, r0)
#endif
// A write to SXYP pushes the screen XY FIFO: SXY0 = SXY1, SXY1 = SXY2, SXY2 = the value.
#ifndef gte_ldSXYP
#define gte_ldSXYP(r0) do {						\
	Psyz_GteDataWrite(12, Psyz_GteDataRead(13));			\
	Psyz_GteDataWrite(13, Psyz_GteDataRead(14));			\
	Psyz_GteDataWrite(14, r0);					\
	Psyz_GteDataWrite(15, r0);					\
} while (0)
#endif
#ifndef gte_ldSZ0
#define gte_ldSZ0(r0) Psyz_GteDataWrite(16, r0)
#endif
#ifndef gte_ldSZ3
#define gte_ldSZ3(r0) Psyz_GteDataWrite(19, r0)
#endif
#ifndef gte_ldIR1
#define gte_ldIR1(r0) Psyz_GteDataWrite(9, r0)
#endif
#ifndef gte_ldIR2
#define gte_ldIR2(r0) Psyz_GteDataWrite(10, r0)
#endif
#ifndef gte_ldIR3
#define gte_ldIR3(r0) Psyz_GteDataWrite(11, r0)
#endif
// The memory-operand forms of the PS1 branch (func_800A32C8 and func_800A96C8 of SUBMAR)
#ifndef gte_ldIR1_m
#define gte_ldIR1_m(r0) Psyz_GteDataWrite(9, r0)
#endif
#ifndef gte_ldIR3_m
#define gte_ldIR3_m(r0) Psyz_GteDataWrite(11, r0)
#endif
#ifndef gte_stlvnl_m
#define gte_stlvnl_m(r0) gte_stlvnl(r0)
#endif
#ifndef gte_ldlvl_3
#define gte_ldlvl_3(r0) gte_ldlvl(r0)
#endif
#ifndef gte_ldMAC1
#define gte_ldMAC1(r0) Psyz_GteDataWrite(25, r0)
#endif
#ifndef gte_ldMAC2
#define gte_ldMAC2(r0) Psyz_GteDataWrite(26, r0)
#endif
#ifndef gte_ldMAC3
#define gte_ldMAC3(r0) Psyz_GteDataWrite(27, r0)
#endif
// IR1, IR2 and IR3 to a short vector. inline_o.h has the fixed-register form under the same name.
#ifndef gte_stsv
#define gte_stsv(r0) do {						\
	SVECTOR* sv_ = (SVECTOR*)(r0);					\
	sv_->vx = Psyz_GteDataRead(9);					\
	sv_->vy = Psyz_GteDataRead(10);					\
	sv_->vz = Psyz_GteDataRead(11);					\
} while (0)
#endif
// Row 0 of the light matrix (L11, L12, L13) from two words
#ifndef gte_ldsvllrow0
#define gte_ldsvllrow0(r0) do {						\
	Psyz_GteCtrlWrite(8, ((unsigned int*)(r0))[0]);			\
	Psyz_GteCtrlWrite(9, ((unsigned int*)(r0))[1]);			\
} while (0)
#endif
// Row 0 of the rotation matrix (R11, R12, R13) from two words
#ifndef gte_ldsvrtrow0
#define gte_ldsvrtrow0(r0) do {						\
	Psyz_GteCtrlWrite(0, ((unsigned int*)(r0))[0]);			\
	Psyz_GteCtrlWrite(1, ((unsigned int*)(r0))[1]);			\
} while (0)
#endif
#ifndef gte_ReadRotMatrix
#define gte_ReadRotMatrix(r0) ReadRotMatrix((MATRIX*)(r0))
#endif
#ifndef gte_ldlzc
#define gte_ldlzc(r0) GteNativeLoadLzcs(r0)
#endif
#ifndef gte_stIR1
#define gte_stIR1(r0) ((r0) = Psyz_GteDataRead(9))
#endif
#ifndef gte_stIR2
#define gte_stIR2(r0) ((r0) = Psyz_GteDataRead(10))
#endif
#ifndef gte_stIR3
#define gte_stIR3(r0) ((r0) = Psyz_GteDataRead(11))
#endif
#ifndef gte_stSXY0
#define gte_stSXY0(r0) ((r0) = Psyz_GteDataRead(12))
#endif
#ifndef gte_stSXY1
#define gte_stSXY1(r0) ((r0) = Psyz_GteDataRead(13))
#endif
#ifndef gte_stSXY2
#define gte_stSXY2(r0) ((r0) = Psyz_GteDataRead(14))
#endif
#ifndef gte_stSZ1
#define gte_stSZ1(r0) ((r0) = Psyz_GteDataRead(17))
#endif
#ifndef gte_stSZ2
#define gte_stSZ2(r0) ((r0) = Psyz_GteDataRead(18))
#endif
#ifndef gte_stSZ3
#define gte_stSZ3(r0) ((r0) = Psyz_GteDataRead(19))
#endif
#ifndef gte_stRGB2
#define gte_stRGB2(r0) ((r0) = Psyz_GteDataRead(22))
#endif
#ifndef gte_stMAC0
#define gte_stMAC0(r0) ((r0) = Psyz_GteDataRead(24))
#endif
#ifndef gte_stMAC1
#define gte_stMAC1(r0) ((r0) = Psyz_GteDataRead(25))
#endif
#ifndef gte_stMAC2
#define gte_stMAC2(r0) ((r0) = Psyz_GteDataRead(26))
#endif
#ifndef gte_stMAC3
#define gte_stMAC3(r0) ((r0) = Psyz_GteDataRead(27))
#endif
#ifndef gte_readIR1
#define gte_readIR1(r0) ((r0) = Psyz_GteDataRead(9))
#endif
#ifndef gte_readIR2
#define gte_readIR2(r0) ((r0) = Psyz_GteDataRead(10))
#endif
#ifndef gte_readIR3
#define gte_readIR3(r0) ((r0) = Psyz_GteDataRead(11))
#endif
#ifndef gte_readSXY0
#define gte_readSXY0(r0) ((r0) = Psyz_GteDataRead(12))
#endif
#ifndef gte_readSXY1
#define gte_readSXY1(r0) ((r0) = Psyz_GteDataRead(13))
#endif
#ifndef gte_readSXY2
#define gte_readSXY2(r0) ((r0) = Psyz_GteDataRead(14))
#endif
#ifndef gte_readSZ1
#define gte_readSZ1(r0) ((r0) = Psyz_GteDataRead(17))
#endif
#ifndef gte_readSZ2
#define gte_readSZ2(r0) ((r0) = Psyz_GteDataRead(18))
#endif
#ifndef gte_readSZ3
#define gte_readSZ3(r0) ((r0) = Psyz_GteDataRead(19))
#endif
#ifndef gte_readRGB2
#define gte_readRGB2(r0) ((r0) = Psyz_GteDataRead(22))
#endif
#ifndef gte_readMAC0
#define gte_readMAC0(r0) ((r0) = Psyz_GteDataRead(24))
#endif
#ifndef gte_readMAC1
#define gte_readMAC1(r0) ((r0) = Psyz_GteDataRead(25))
#endif
#ifndef gte_readMAC2
#define gte_readMAC2(r0) ((r0) = Psyz_GteDataRead(26))
#endif
#ifndef gte_readMAC3
#define gte_readMAC3(r0) ((r0) = Psyz_GteDataRead(27))
#endif
// the FLAG register, as gte_readflg
#ifndef gte_stFLAG
#define gte_stFLAG(r0) ((r0) = Psyz_GteCtrlRead(31))
#endif

// The SDK's _b commands: the command with no nop before it
#ifndef gte_rtpt_b
#define gte_rtpt_b() Psyz_GteCommand(0x00280030)
#endif
#ifndef gte_nclip_b
#define gte_nclip_b() Psyz_GteCommand(0x01400006)
#endif
// LZCR, the leading-zero count of LZCS (data register 31)
#ifndef gte_stLZCR
#define gte_stLZCR(r0) ((r0) = GteNativeDataRead(31))
#endif
#ifndef gte_readLZCR
#define gte_readLZCR(r0) ((r0) = GteNativeDataRead(31))
#endif
#ifndef gte_gpf0_b
#define gte_gpf0_b() Psyz_GteCommand(0x0190003D)
#endif
#ifndef gte_gpf12_b
#define gte_gpf12_b() Psyz_GteCommand(0x0198003D)
#endif
#ifndef gte_rtv0_b
#define gte_rtv0_b() Psyz_GteCommand(0x00486012)
#endif
#ifndef gte_rtv1_b
#define gte_rtv1_b() Psyz_GteCommand(0x0048E012)
#endif
#ifndef gte_rtv2_b
#define gte_rtv2_b() Psyz_GteCommand(0x00496012)
#endif
#ifndef gte_llv0_b
#define gte_llv0_b() Psyz_GteCommand(0x004A6012)
#endif
#ifndef gte_llv1_b
#define gte_llv1_b() Psyz_GteCommand(0x004AE012)
#endif
#ifndef gte_llv2_b
#define gte_llv2_b() Psyz_GteCommand(0x004B6012)
#endif
// one control register of the rotation matrix (0 to 4) or the light matrix (8 to 12) from a value
#ifndef gte_ldR11R12
#define gte_ldR11R12(r0) Psyz_GteCtrlWrite(0, r0)
#endif
#ifndef gte_ldR13R21
#define gte_ldR13R21(r0) Psyz_GteCtrlWrite(1, r0)
#endif
#ifndef gte_ldR22R23
#define gte_ldR22R23(r0) Psyz_GteCtrlWrite(2, r0)
#endif
#ifndef gte_ldR31R32
#define gte_ldR31R32(r0) Psyz_GteCtrlWrite(3, r0)
#endif
#ifndef gte_ldR33
#define gte_ldR33(r0) Psyz_GteCtrlWrite(4, r0)
#endif
#ifndef gte_ldL11L12
#define gte_ldL11L12(r0) Psyz_GteCtrlWrite(8, r0)
#endif
#ifndef gte_ldL13L21
#define gte_ldL13L21(r0) Psyz_GteCtrlWrite(9, r0)
#endif
#ifndef gte_ldL22L23
#define gte_ldL22L23(r0) Psyz_GteCtrlWrite(10, r0)
#endif
#ifndef gte_ldL31L32
#define gte_ldL31L32(r0) Psyz_GteCtrlWrite(11, r0)
#endif
#ifndef gte_ldL33
#define gte_ldL33(r0) Psyz_GteCtrlWrite(12, r0)
#endif
// One packed colour-matrix register from a value.
#ifndef gte_ldLR1LR2
#define gte_ldLR1LR2(r0) Psyz_GteCtrlWrite(16, r0)
#endif
#ifndef gte_ldLR3LG1
#define gte_ldLR3LG1(r0) Psyz_GteCtrlWrite(17, r0)
#endif
#ifndef gte_ldLB1LB2
#define gte_ldLB1LB2(r0) Psyz_GteCtrlWrite(19, r0)
#endif
// a command with a nop after it, before the read of its result
#ifndef gte_llv0_nop
#define gte_llv0_nop() Psyz_GteCommand(0x004A6012)
#endif
#ifndef gte_gpf12_nop
#define gte_gpf12_nop() Psyz_GteCommand(0x0198003D)
#endif
#ifndef gte_rtps_nop
#define gte_rtps_nop() gte_rtps()
#endif
// V1 or V2 from a short vector, as gte_ldv0 does for V0
#ifndef gte_ldv1
#define gte_ldv1(r0) do {						\
	Psyz_GteDataWrite(2, ((const unsigned int*)(r0))[0]);		\
	Psyz_GteDataWrite(3, ((const unsigned int*)(r0))[1]);		\
} while (0)
#endif
#ifndef gte_ldv2
#define gte_ldv2(r0) do {						\
	Psyz_GteDataWrite(4, ((const unsigned int*)(r0))[0]);		\
	Psyz_GteDataWrite(5, ((const unsigned int*)(r0))[1]);		\
} while (0)
#endif
// RGBC from a value; gte_ldrgb loads it from memory
#ifndef gte_ldRGBC
#define gte_ldRGBC(r0) Psyz_GteDataWrite(6, r0)
#endif
// one far-colour register from a value; gte_ldfcdir writes all three
#ifndef gte_ldRFC
#define gte_ldRFC(r0) Psyz_GteCtrlWrite(21, r0)
#endif
#ifndef gte_ldGFC
#define gte_ldGFC(r0) Psyz_GteCtrlWrite(22, r0)
#endif
#ifndef gte_ldBFC
#define gte_ldBFC(r0) Psyz_GteCtrlWrite(23, r0)
#endif
// avsz3 and dpcl with no nop before them, as gte_nclip_b
#ifndef gte_avsz3_b
#define gte_avsz3_b() Psyz_GteCommand(0x0158002D)
#endif
#ifndef gte_dpcl_b
#define gte_dpcl_b() Psyz_GteCommand(0x00680029)
#endif
// OTZ to a register
#ifndef gte_stOTZ
#define gte_stOTZ(r0) ((r0) = Psyz_GteDataRead(7))
#endif
// SXY0, SXY1 and SXY2 to the vertices of a POLY_F3 (or POLY_F4). r0 is a
// typed primitive pointer: natively the vertices sit 4 bytes further in.
#ifndef gte_stsxy3_f3
#define gte_stsxy3_f3(r0) do {						\
	*(unsigned int*)&(r0)->x0 = Psyz_GteDataRead(12);		\
	*(unsigned int*)&(r0)->x1 = Psyz_GteDataRead(13);		\
	*(unsigned int*)&(r0)->x2 = Psyz_GteDataRead(14);		\
} while (0)
#endif
// RGB2 to one word
#ifndef gte_strgb_m
#define gte_strgb_m(r0) (*(unsigned int*)(r0) = Psyz_GteDataRead(22))
#endif
// RGB0 or RGB1 to one word
#ifndef gte_strgb_0
#define gte_strgb_0(r0) (*(unsigned int*)(r0) = Psyz_GteDataRead(20))
#endif
#ifndef gte_strgb_1
#define gte_strgb_1(r0) (*(unsigned int*)(r0) = Psyz_GteDataRead(21))
#endif
// LZCR two instructions after the LZCS write
#ifndef gte_readLZCR_w
#define gte_readLZCR_w(r0) ((r0) = GteNativeDataRead(31))
#endif
// IR0 = 0
#ifndef gte_lddp0
#define gte_lddp0() Psyz_GteDataWrite(8, 0)
#endif
// One control or data register from $zero (n is the register number)
#ifndef gte_ldctl0
#define gte_ldctl0(n) Psyz_GteCtrlWrite(n, 0)
#endif
#ifndef gte_lddat0
#define gte_lddat0(n) Psyz_GteDataWrite(n, 0)
#endif
// V0 from two values: VXY0 and VZ0
#ifndef gte_ldVXY0_VZ0
#define gte_ldVXY0_VZ0(r0, r1) do {					\
	Psyz_GteDataWrite(0, r0);					\
	Psyz_GteDataWrite(1, r1);					\
} while (0)
#endif
// IR1-IR3 as a short vector into data registers xy and z, or as three halfwords at offsets a, b
// and c of r0. The _cmd forms start command cmd (the whole word) after the read.
#ifndef gte_stIR_ldV
#define gte_stIR_ldV(xy, z) do {					\
	unsigned int ir1_ = Psyz_GteDataRead(9);			\
	unsigned int ir2_ = Psyz_GteDataRead(10);			\
	unsigned int ir3_ = Psyz_GteDataRead(11);			\
	Psyz_GteDataWrite(xy, (ir1_ & 0xFFFF) | (ir2_ << 16));		\
	Psyz_GteDataWrite(z, ir3_ & 0xFFFF);				\
} while (0)
#endif
#ifndef gte_stIR_cmd_ldV
#define gte_stIR_cmd_ldV(cmd, xy, z) do {				\
	unsigned int ir1_ = Psyz_GteDataRead(9);			\
	unsigned int ir2_ = Psyz_GteDataRead(10);			\
	unsigned int ir3_ = Psyz_GteDataRead(11);			\
	Psyz_GteCommand((cmd) & 0x01FFFFFF);				\
	Psyz_GteDataWrite(xy, (ir1_ & 0xFFFF) | (ir2_ << 16));		\
	Psyz_GteDataWrite(z, ir3_ & 0xFFFF);				\
} while (0)
#endif
#ifndef gte_stIR_cmd_b_ldV
#define gte_stIR_cmd_b_ldV(cmd, xy, z) gte_stIR_cmd_ldV(cmd, xy, z)
#endif
#ifndef gte_stIR_sh
#define gte_stIR_sh(r0, a, b, c) do {					\
	unsigned char* p_ = (unsigned char*)(r0);			\
	*(short*)(p_ + (a)) = Psyz_GteDataRead(9);			\
	*(short*)(p_ + (b)) = Psyz_GteDataRead(10);			\
	*(short*)(p_ + (c)) = Psyz_GteDataRead(11);			\
} while (0)
#endif
#ifndef gte_stIR_cmd_sh
#define gte_stIR_cmd_sh(cmd, r0, a, b, c) do {				\
	unsigned char* p_ = (unsigned char*)(r0);			\
	unsigned int ir1_ = Psyz_GteDataRead(9);			\
	unsigned int ir2_ = Psyz_GteDataRead(10);			\
	unsigned int ir3_ = Psyz_GteDataRead(11);			\
	Psyz_GteCommand((cmd) & 0x01FFFFFF);				\
	*(short*)(p_ + (a)) = ir1_;					\
	*(short*)(p_ + (b)) = ir2_;					\
	*(short*)(p_ + (c)) = ir3_;					\
} while (0)
#endif
#ifndef gte_stIR_cmd_b_sh
#define gte_stIR_cmd_b_sh(cmd, r0, a, b, c) gte_stIR_cmd_sh(cmd, r0, a, b, c)
#endif
// V1 or V2 from two values, as gte_ldVXY0_VZ0
#ifndef gte_ldVXY1_VZ1
#define gte_ldVXY1_VZ1(r0, r1) do {					\
	Psyz_GteDataWrite(2, r0);					\
	Psyz_GteDataWrite(3, r1);					\
} while (0)
#endif
#ifndef gte_ldVXY2_VZ2
#define gte_ldVXY2_VZ2(r0, r1) do {					\
	Psyz_GteDataWrite(4, r0);					\
	Psyz_GteDataWrite(5, r1);					\
} while (0)
#endif
// IR1-IR3 as three halfwords a, b and c (lvalues). The _cmd form starts command cmd after the read.
#ifndef gte_stIR_shm
#define gte_stIR_shm(a, b, c) do {					\
	unsigned int ir1_ = Psyz_GteDataRead(9);			\
	unsigned int ir2_ = Psyz_GteDataRead(10);			\
	unsigned int ir3_ = Psyz_GteDataRead(11);			\
	(a) = ir1_;							\
	(b) = ir2_;							\
	(c) = ir3_;							\
} while (0)
#endif
#ifndef gte_stIR_cmd_shm
#define gte_stIR_cmd_shm(cmd, a, b, c) do {				\
	unsigned int ir1_ = Psyz_GteDataRead(9);			\
	unsigned int ir2_ = Psyz_GteDataRead(10);			\
	unsigned int ir3_ = Psyz_GteDataRead(11);			\
	Psyz_GteCommand((cmd) & 0x01FFFFFF);				\
	(a) = ir1_;							\
	(b) = ir2_;							\
	(c) = ir3_;							\
} while (0)
#endif
// The SDK's nop between GTE instructions: nothing to wait for here
#ifndef gte_nop
#define gte_nop() ((void)0)
#endif
// MAC1-MAC3 to the translation vector
#ifndef gte_stMAC_ldTR
#define gte_stMAC_ldTR() do {						\
	unsigned int mac1_ = Psyz_GteDataRead(25);			\
	unsigned int mac2_ = Psyz_GteDataRead(26);			\
	unsigned int mac3_ = Psyz_GteDataRead(27);			\
	Psyz_GteCtrlWrite(5, mac1_);					\
	Psyz_GteCtrlWrite(6, mac2_);					\
	Psyz_GteCtrlWrite(7, mac3_);					\
} while (0)
#endif
// SXY0 to a POLY_G3 (PS1 offset 8), or SXY1 and SXY2 (offsets 16 and 24).
// r0 is a typed primitive pointer: natively the vertices sit 4 bytes further in.
#ifndef gte_stsxy0_g3
#define gte_stsxy0_g3(r0) (*(unsigned int*)&(r0)->x0 = Psyz_GteDataRead(12))
#endif
#ifndef gte_stsxy12_g3
#define gte_stsxy12_g3(r0) do {						\
	*(unsigned int*)&(r0)->x1 = Psyz_GteDataRead(13);		\
	*(unsigned int*)&(r0)->x2 = Psyz_GteDataRead(14);		\
} while (0)
#endif
// IR1, IR2 and IR3 all from the word at byte offset a of r0
#ifndef gte_ldIR123_lw
#define gte_ldIR123_lw(r0, a) do {					\
	unsigned int ir_ = *(unsigned int*)((unsigned char*)(r0) + (a));	\
	Psyz_GteDataWrite(9, ir_);					\
	Psyz_GteDataWrite(10, ir_);					\
	Psyz_GteDataWrite(11, ir_);					\
} while (0)
#endif
// VXY0-VZ2 from three vertices at byte offsets a, b and c of r0 (two words each)
#ifndef gte_ldv3_lw
#define gte_ldv3_lw(r0, a, b, c) do {					\
	const unsigned char* base_ = (const unsigned char*)(r0);	\
	Psyz_GteDataWrite(0, *(const unsigned int*)(base_ + (a)));	\
	Psyz_GteDataWrite(1, *(const unsigned int*)(base_ + (a) + 4));	\
	Psyz_GteDataWrite(2, *(const unsigned int*)(base_ + (b)));	\
	Psyz_GteDataWrite(3, *(const unsigned int*)(base_ + (b) + 4));	\
	Psyz_GteDataWrite(4, *(const unsigned int*)(base_ + (c)));	\
	Psyz_GteDataWrite(5, *(const unsigned int*)(base_ + (c) + 4));	\
} while (0)
#endif
// SXY0-SXY2 to the three words at byte offset a of r0
#ifndef gte_stsxy3_sw
#define gte_stsxy3_sw(r0, a) do {					\
	unsigned int* sxy_ = (unsigned int*)((unsigned char*)(r0) + (a));	\
	sxy_[0] = Psyz_GteDataRead(12);					\
	sxy_[1] = Psyz_GteDataRead(13);					\
	sxy_[2] = Psyz_GteDataRead(14);					\
} while (0)
#endif

// Interleaved SXY and SZ words for three eight-byte screen vertices.
// SZ is zero-extended, so each depth store clears the two flag bytes.
#ifndef gte_stsxyz3c
#define gte_stsxyz3c(r0) do { \
    unsigned int* screen_ = (unsigned int*)(r0); \
    screen_[0] = Psyz_GteDataRead(12); \
    screen_[1] = Psyz_GteDataRead(17) & 0xFFFF; \
    screen_[2] = Psyz_GteDataRead(13); \
    screen_[3] = Psyz_GteDataRead(18) & 0xFFFF; \
    screen_[4] = Psyz_GteDataRead(14); \
    screen_[5] = Psyz_GteDataRead(19) & 0xFFFF; \
} while (0)
#endif

// IR1, IR2 and IR3 from three bytes
#define gte_ldcv(r0) GteNativeLdcv((const unsigned char*)(r0))

// GPL with sf = 0: MAC + IR0 * IR, then a push on the colour FIFO
#define gte_gpl0() Psyz_GteCommand(0x01A0003E)

// the SXY2 store, as gte_stsxy
#ifndef gte_stsxy2
#define gte_stsxy2(r0) (*(unsigned int*)(r0) = Psyz_GteDataRead(14))
#endif

// The macro of the PS1 branch loads RBK, GBK and BBK as given. PSY-Z maps this name to SetBackColor,
// which multiplies each value by 16 as the SDK macro does. So the PSY-Z mapping is replaced.
#undef gte_SetBackColor
#define gte_SetBackColor(r0, r1, r2) GteNativeSetBackColorRaw(r0, r1, r2)
#else

/*
 * Type 1 functions
 */

#define gte_ldv0( r0 ) __asm__ volatile (			\
	"lwc2	$0, 0( %0 );"					\
	"lwc2	$1, 4( %0 )"					\
	:							\
	: "r"( r0 ) )

#define gte_ldrgb( r0 ) __asm__ volatile (			\
	"lwc2	$6, 0( %0 )"					\
	:							\
	: "r"( r0 ) )

#define gte_ldrgb3( r0, r1, r2 ) __asm__ volatile (		\
	"lwc2	$20, 0( %0 );"					\
	"lwc2	$21, 0( %1 );"					\
	"lwc2	$22, 0( %2 )"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_ldcv( r0 ) __asm__ volatile (			\
	"lbu	$12, 0( %0 );"					\
	"lbu	$13, 1( %0 );"					\
	"lbu	$14, 2( %0 );"					\
	"mtc2	$12, $9;"					\
	"mtc2	$13, $10;"					\
	"mtc2	$14, $11"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14" )

#define gte_lddp( r0 ) __asm__ volatile (			\
	"mtc2	%0, $8"						\
	:							\
	: "r"( r0 ) )

#define gte_strgb( r0 ) __asm__ volatile (			\
	"swc2	$22, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_strgb3( r0, r1, r2 ) __asm__ volatile (		\
	"swc2	$20, 0( %0 );"					\
	"swc2	$21, 0( %1 );"					\
	"swc2	$22, 0( %2 )"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 )			\
	: "memory" )

#define gte_ldv3( r0, r1, r2 ) __asm__ volatile (		\
	"lwc2	$0, 0( %0 );"					\
	"lwc2	$1, 4( %0 );"					\
	"lwc2	$2, 0( %1 );"					\
	"lwc2	$3, 4( %1 );"					\
	"lwc2	$4, 0( %2 );"					\
	"lwc2	$5, 4( %2 )"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_ldv3c( r0 ) __asm__ volatile (			\
	"lwc2	$0, 0( %0 );"					\
	"lwc2	$1, 4( %0 );"					\
	"lwc2	$2, 8( %0 );"					\
	"lwc2	$3, 12( %0 );"					\
	"lwc2	$4, 16( %0 );"					\
	"lwc2	$5, 20( %0 )"					\
	:							\
	: "r"( r0 ) )

#define gte_SetGeomScreen( r0 ) __asm__ volatile (		\
	"ctc2	%0, $26"					\
	:							\
	: "r"( r0 ) )

#define gte_SetRotMatrix( r0 ) __asm__ volatile (		\
	"lw	$12, 0( %0 );"					\
	"lw	$13, 4( %0 );"					\
	"ctc2	$12, $0;"					\
	"ctc2	$13, $1;"					\
	"lw	$12, 8( %0 );"					\
	"lw	$13, 12( %0 );"					\
	"lw	$14, 16( %0 );"					\
	"ctc2	$12, $2;"					\
	"ctc2	$13, $3;\n\t"					\
	"ctc2	$14, $4"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14" )

#define gte_SetTransMatrix( r0 ) __asm__ volatile (		\
	"lw	$12, 20( %0 );"					\
	"lw	$13, 24( %0 );"					\
	"ctc2	$12, $5;"					\
	"lw	$14, 28( %0 );"					\
	"ctc2	$13, $6;\n\t"				\
	"ctc2	$14, $7"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14" )

#define gte_SetLightMatrix( r0 ) __asm__ volatile (		\
	"lw	$12, 0( %0 );"					\
	"lw	$13, 4( %0 );"					\
	"ctc2	$12, $8;"					\
	"ctc2	$13, $9;"					\
	"lw	$12, 8( %0 );"					\
	"lw	$13, 12( %0 );"					\
	"lw	$14, 16( %0 );"					\
	"ctc2	$12, $10;"					\
	"ctc2	$13, $11;\n\t"					\
	"ctc2	$14, $12"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14" )

#define gte_SetColorMatrix( r0 ) __asm__ volatile (		\
	"lw	$12, 0( %0 );"					\
	"lw	$13, 4( %0 );"					\
	"ctc2	$12, $16;"					\
	"ctc2	$13, $17;"					\
	"lw	$12, 8( %0 );"					\
	"lw	$13, 12( %0 );"					\
	"lw	$14, 16( %0 );"					\
	"ctc2	$12, $18;"					\
	"ctc2	$13, $19;\n\t"					\
	"ctc2	$14, $20"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14" )

#define gte_SetBackColor( r0, r1, r2 ) __asm__ volatile (	\
	"ctc2	%0, $13;"					\
	"ctc2	%1, $14;\n\t"					\
	"ctc2	%2, $15"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_ldlv0( r0 ) __asm__ volatile (			\
	"lhu	$13, 4( %0 );"					\
	"lhu	$12, 0( %0 );"					\
	"sll	$13, $13, 16;"					\
	"or	$12, $12, $13;"					\
	"mtc2	$12, $0;"					\
	"lwc2	$1, 8( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13" )

#define gte_ldlvl( r0 ) __asm__ volatile (			\
	"lwc2	$9, 0( %0 );"					\
	"lwc2	$10, 4( %0 );"					\
	"lwc2	$11, 8( %0 )"					\
	:							\
	: "r"( r0 ) )

// gte_ldlvl as three statements: the pointer is an input three times, so it keeps a register of
// its own (func_800A32C8 and func_800A96C8 of SUBMAR)
#define gte_ldlvl_3( r0 ) {					\
	__asm__ volatile ( "lwc2	$9, 0( %0 )" : : "r"( r0 ) );	\
	__asm__ volatile ( "lwc2	$10, 4( %0 )" : : "r"( r0 ) );	\
	__asm__ volatile ( "lwc2	$11, 8( %0 )" : : "r"( r0 ) );	\
}

#define gte_ldsv( r0 ) __asm__ volatile (			\
	"lhu	$12, 0( %0 );"					\
	"lhu	$13, 2( %0 );"					\
	"lhu	$14, 4( %0 );"					\
	"mtc2	$12, $9;"					\
	"mtc2	$13, $10;"					\
	"mtc2	$14, $11"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14" )

#define gte_ldclmv( r0 ) __asm__ volatile (			\
	"lhu	$12, 0( %0 );"					\
	"lhu	$13, 6( %0 );"					\
	"lhu	$14, 12( %0 );"					\
	"mtc2	$12, $9;"					\
	"mtc2	$13, $10;"					\
	"mtc2	$14, $11"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14" )

#define gte_ldfcdir( r0, r1, r2 ) __asm__ volatile (		\
	"ctc2	%0, $21;"					\
	"ctc2	%1, $22;\n\t"					\
	"ctc2	%2, $23"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_SetFarColor( r0, r1, r2 ) __asm__ volatile (	\
	"sll	$12, %0, 4;"					\
	"sll	$13, %1, 4;"					\
	"sll	$14, %2, 4;"					\
	"ctc2	$12, $21;"					\
	"ctc2	$13, $22;\n\t"					\
	"ctc2	$14, $23"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 )			\
	: "$12", "$13", "$14" )

// Register-level loads: mtc2 of one C value into one data register. gte_lddp above is the one
// for IR0. gte_ldlzc is the SDK macro; the SDK header has no name for the others.
#define gte_ldVXY0( r0 ) __asm__ volatile (			\
	"mtc2	%0, $0"						\
	:							\
	: "r"( r0 ) )

#define gte_ldVZ0( r0 ) __asm__ volatile (			\
	"mtc2	%0, $1"						\
	:							\
	: "r"( r0 ) )

#define gte_ldVXY1( r0 ) __asm__ volatile (			\
	"mtc2	%0, $2"						\
	:							\
	: "r"( r0 ) )

#define gte_ldVZ1( r0 ) __asm__ volatile (			\
	"mtc2	%0, $3"						\
	:							\
	: "r"( r0 ) )

#define gte_ldVXY2( r0 ) __asm__ volatile (			\
	"mtc2	%0, $4"						\
	:							\
	: "r"( r0 ) )

#define gte_ldVZ2( r0 ) __asm__ volatile (			\
	"mtc2	%0, $5"						\
	:							\
	: "r"( r0 ) )

#define gte_ldSXY2( r0 ) __asm__ volatile (			\
	"mtc2	%0, $14"					\
	:							\
	: "r"( r0 ) )

// A write to SXYP pushes the screen XY FIFO.
#define gte_ldSXYP( r0 ) __asm__ volatile (			\
	"mtc2	%0, $15"					\
	:							\
	: "r"( r0 ) )

#define gte_ldSZ0( r0 ) __asm__ volatile (			\
	"mtc2	%0, $16"					\
	:							\
	: "r"( r0 ) )

#define gte_ldSZ3( r0 ) __asm__ volatile (			\
	"mtc2	%0, $19"					\
	:							\
	: "r"( r0 ) )

#define gte_ldIR1( r0 ) __asm__ volatile (			\
	"mtc2	%0, $9"						\
	:							\
	: "r"( r0 ) )

#define gte_ldIR2( r0 ) __asm__ volatile (			\
	"mtc2	%0, $10"					\
	:							\
	: "r"( r0 ) )

#define gte_ldIR3( r0 ) __asm__ volatile (			\
	"mtc2	%0, $11"					\
	:							\
	: "r"( r0 ) )

// IR1 or IR3 from a word in memory, a memory operand: the address is a base register plus an
// offset (func_800A32C8 and func_800A96C8 of SUBMAR)
#define gte_ldIR1_m( r0 ) __asm__ volatile (			\
	"lwc2	$9, %0"						\
	:							\
	: "m"( r0 ) )

#define gte_ldIR3_m( r0 ) __asm__ volatile (			\
	"lwc2	$11, %0"					\
	:							\
	: "m"( r0 ) )

#define gte_ldMAC1( r0 ) __asm__ volatile (			\
	"mtc2	%0, $25"					\
	:							\
	: "r"( r0 ) )

#define gte_ldMAC2( r0 ) __asm__ volatile (			\
	"mtc2	%0, $26"					\
	:							\
	: "r"( r0 ) )

#define gte_ldMAC3( r0 ) __asm__ volatile (			\
	"mtc2	%0, $27"					\
	:							\
	: "r"( r0 ) )

// IR1, IR2 and IR3 to a short vector. inline_o.h has the fixed-register form under the same name.
#ifndef gte_stsv
#define gte_stsv( r0 ) __asm__ volatile (			\
	"mfc2	$12, $9;"					\
	"mfc2	$13, $10;"					\
	"mfc2	$14, $11;"					\
	"sh	$12, 0( %0 );"					\
	"sh	$13, 2( %0 );"					\
	"sh	$14, 4( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14", "memory" )
#endif

// Row 0 of the light matrix (L11, L12, L13) from two words
#define gte_ldsvllrow0( r0 ) __asm__ volatile (			\
	"lw	$12, 0( %0 );"					\
	"lw	$13, 4( %0 );"					\
	"ctc2	$12, $8;"					\
	"ctc2	$13, $9"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13" )

// Row 0 of the rotation matrix (R11, R12, R13) from two words
#define gte_ldsvrtrow0( r0 ) __asm__ volatile (			\
	"lw	$12, 0( %0 );"					\
	"lw	$13, 4( %0 );"					\
	"ctc2	$12, $0;"					\
	"ctc2	$13, $1"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13" )

// The rotation matrix and the translation vector, as ReadRotMatrix
#define gte_ReadRotMatrix( r0 ) __asm__ volatile (		\
	"cfc2	$12, $0;"					\
	"cfc2	$13, $1;"					\
	"sw	$12, 0( %0 );"					\
	"sw	$13, 4( %0 );"					\
	"cfc2	$12, $2;"					\
	"cfc2	$13, $3;"					\
	"cfc2	$14, $4;"					\
	"sw	$12, 8( %0 );"					\
	"sw	$13, 12( %0 );"					\
	"sw	$14, 16( %0 );"					\
	"cfc2	$12, $5;"					\
	"cfc2	$13, $6;"					\
	"cfc2	$14, $7;"					\
	"sw	$12, 20( %0 );"					\
	"sw	$13, 24( %0 );"					\
	"sw	$14, 28( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14", "memory" )

#define gte_ldlzc( r0 ) __asm__ volatile (			\
	"mtc2	%0, $30"					\
	:							\
	: "r"( r0 ) )

/*
 * Type 2 functions
 */

#define gte_rtps() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A180001" )

#define gte_rtpt() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A280030" )

#define gte_rt() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A480012" )

#define gte_rtv0() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A486012" )

#define gte_nclip() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B400006" )

#define gte_nccs() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B08041B" )

#define gte_gpl0() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4BA0003E" )

#define gte_dpcs() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A780010" )

#define gte_rtv1() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A48E012" )

#define gte_rtv2() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A496012" )

#define gte_rtir() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A49E012" )

#define gte_rtir_sf0() __asm__ volatile (			\
	"nop;"							\
	"nop;"							\
	".word 0x4A41E012" )

#define gte_rtv0tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A480012" )

#define gte_rtv1tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A488012" )

#define gte_rtv2tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A490012" )

#define gte_rtirtr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A498012" )

#define gte_rtv0bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A482012" )

#define gte_rtv1bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A48A012" )

#define gte_rtv2bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A492012" )

#define gte_rtirbk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A49A012" )

#define gte_ll() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4A6412" )

#define gte_llv0() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4A6012" )

#define gte_llv1() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4AE012" )

#define gte_llv2() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4B6012" )

#define gte_llir() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4BE012" )

#define gte_llv0tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4A0012" )

#define gte_llv1tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4A8012" )

#define gte_llv2tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4B0012" )

#define gte_llirtr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4B8012" )

#define gte_llv0bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4A2012" )

#define gte_llv1bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4AA012" )

#define gte_llv2bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4B2012" )

#define gte_llirbk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4BA012" )

#define gte_lc() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4DA412" )

#define gte_lcv0() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4C6012" )

#define gte_lcv1() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4CE012" )

#define gte_lcv2() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4D6012" )

#define gte_lcir() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4DE012" )

#define gte_lcv0tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4C0012" )

#define gte_lcv1tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4C8012" )

#define gte_lcv2tr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4D0012" )

#define gte_lcirtr() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4D8012" )

#define gte_lcv0bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4C2012" )

#define gte_lcv1bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4CA012" )

#define gte_lcv2bk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4D2012" )

#define gte_lcirbk() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A4DA012" )

#define gte_dpcl() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A680029" )

#define gte_dpct() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4AF8002A" )

#define gte_intpl() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4A980011" )

#define gte_sqr12() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4AA80428" )

#define gte_sqr0() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4AA00428" )

#define gte_ncs() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4AC8041E" )

#define gte_nct() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4AD80420" )

#define gte_ncds() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4AE80413" )

#define gte_ncdt() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4AF80416" )

#define gte_ncct() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B18043F" )

#define gte_cdp() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B280414" )

#define gte_cc() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B38041C" )

#define gte_avsz3() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B58002D" )

#define gte_avsz4() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B68002E" )

#define gte_op12() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B78000C" )

#define gte_op0() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B70000C" )

#define gte_gpf12() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B98003D" )

#define gte_gpf0() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4B90003D" )

#define gte_gpl12() __asm__ volatile (				\
	"nop;"							\
	"nop;"							\
	".word 0x4BA8003E" )

// The SDK's _b commands: the command alone. The caller leaves two instructions between the last
// GTE load and the command.
#define gte_rtpt_b() __asm__ volatile (				\
	".word 0x4A280030" )

#define gte_nclip_b() __asm__ volatile (			\
	".word 0x4B400006" )

/*
 * Type 3 functions
 */

#define gte_stsxy( r0 ) __asm__ volatile (			\
	"swc2	$14, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stsxy3( r0, r1, r2 ) __asm__ volatile (		\
	"swc2	$12, 0( %0 );"					\
	"swc2	$13, 0( %1 );"					\
	"swc2	$14, 0( %2 )"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 )			\
	: "memory" )

#define gte_stsxy3_g3( r0 ) __asm__ volatile (		\
	"swc2	$12, 8( %0 );"					\
	"swc2	$13, 16( %0 );"					\
	"swc2	$14, 24( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stsxy2( r0 ) __asm__ volatile (			\
	"swc2	$14, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stsz( r0 ) __asm__ volatile (			\
	"swc2	$19, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stotz( r0 ) __asm__ volatile (			\
	"swc2	$7, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stsz3( r0, r1, r2 ) __asm__ volatile (		\
	"swc2	$17, 0( %0 );"					\
	"swc2	$18, 0( %1 );"					\
	"swc2	$19, 0( %2 )"					\
	:							\
	: "r"( r0 ), "r"( r1 ), "r"( r2 )			\
	: "memory" )

#define gte_stszotz( r0 ) __asm__ volatile (			\
	"mfc2	$12, $19;"					\
	"nop;"							\
	"sra	$12, $12, 2;"					\
	"sw	$12, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "$12", "memory" )

#define gte_stflg( r0 ) __asm__ volatile (			\
	"cfc2	$12, $31;"					\
	"nop;"							\
	"sw	$12, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "$12", "memory" )

// reads the GTE FLAG register into a variable; bit 31 is set on any error
#define gte_readflg( r0 ) __asm__ volatile (			\
	"cfc2	%0, $31;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_stopz( r0 ) __asm__ volatile (			\
	"swc2	$24, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stlvl( r0 ) __asm__ volatile (			\
	"swc2	$9, 0( %0 );"					\
	"swc2	$10, 4( %0 );"					\
	"swc2	$11, 8( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stlvnl( r0 ) __asm__ volatile (			\
	"swc2	$25, 0( %0 );"					\
	"swc2	$26, 4( %0 );"					\
	"swc2	$27, 8( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

// gte_stlvnl to the three words of a VECTOR as memory operands: each address is a base register
// plus an offset (func_800A32C8 and func_800A96C8 of SUBMAR)
#define gte_stlvnl_m( r0 ) __asm__ volatile (			\
	"swc2	$25, %0;"					\
	"swc2	$26, %1;"					\
	"swc2	$27, %2"					\
	: "=m"( ( r0 )->vx ), "=m"( ( r0 )->vy ), "=m"( ( r0 )->vz ) )

#define gte_stclmv( r0 ) __asm__ volatile (			\
	"mfc2	$12, $9;"					\
	"mfc2	$13, $10;"					\
	"mfc2	$14, $11;"					\
	"sh	$12, 0( %0 );"					\
	"sh	$13, 6( %0 );"					\
	"sh	$14, 12( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14", "memory" )

// Register-level reads: mfc2 of one data register into a C variable, with no nop after it. The
// SDK header has no name for these.
#define gte_stIR1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $9"						\
	: "=r"( r0 ) )

#define gte_stIR2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $10"					\
	: "=r"( r0 ) )

#define gte_stIR3( r0 ) __asm__ volatile (			\
	"mfc2	%0, $11"					\
	: "=r"( r0 ) )

#define gte_stSXY0( r0 ) __asm__ volatile (			\
	"mfc2	%0, $12"					\
	: "=r"( r0 ) )

#define gte_stSXY1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $13"					\
	: "=r"( r0 ) )

#define gte_stSXY2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $14"					\
	: "=r"( r0 ) )

#define gte_stSZ1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $17"					\
	: "=r"( r0 ) )

#define gte_stSZ2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $18"					\
	: "=r"( r0 ) )

#define gte_stSZ3( r0 ) __asm__ volatile (			\
	"mfc2	%0, $19"					\
	: "=r"( r0 ) )

#define gte_stRGB2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $22"					\
	: "=r"( r0 ) )

#define gte_stMAC0( r0 ) __asm__ volatile (			\
	"mfc2	%0, $24"					\
	: "=r"( r0 ) )

#define gte_stMAC1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $25"					\
	: "=r"( r0 ) )

#define gte_stMAC2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $26"					\
	: "=r"( r0 ) )

#define gte_stMAC3( r0 ) __asm__ volatile (			\
	"mfc2	%0, $27"					\
	: "=r"( r0 ) )

// The same reads with a nop in the macro, as gte_readflg has. The original assembler put a nop
// after mfc2 and cfc2 when the next instruction used the register. The assembler of this build
// does not, so the C says where one stands: gte_read* where retail has the nop, gte_st* where
// it has none. Retail also has the nop at two reads whose next instruction does not use the
// register (func_800A4914, func_800A9CB0 of SUBMAR).
#define gte_readIR1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $9;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readIR2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $10;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readIR3( r0 ) __asm__ volatile (			\
	"mfc2	%0, $11;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readSXY0( r0 ) __asm__ volatile (			\
	"mfc2	%0, $12;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readSXY1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $13;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readSXY2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $14;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readSZ1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $17;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readSZ2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $18;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readSZ3( r0 ) __asm__ volatile (			\
	"mfc2	%0, $19;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readRGB2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $22;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readMAC0( r0 ) __asm__ volatile (			\
	"mfc2	%0, $24;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readMAC1( r0 ) __asm__ volatile (			\
	"mfc2	%0, $25;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readMAC2( r0 ) __asm__ volatile (			\
	"mfc2	%0, $26;"					\
	"nop"							\
	: "=r"( r0 ) )

#define gte_readMAC3( r0 ) __asm__ volatile (			\
	"mfc2	%0, $27;"					\
	"nop"							\
	: "=r"( r0 ) )

// gte_readflg without its nop
#define gte_stFLAG( r0 ) __asm__ volatile (			\
	"cfc2	%0, $31"					\
	: "=r"( r0 ) )

// LZCR, the leading-zero count of LZCS: gte_stLZCR with no nop, gte_readLZCR with the nop that the
// original assembler put after a read whose register the next instruction uses (see gte_stIR1)
#define gte_stLZCR( r0 ) __asm__ volatile (			\
	"mfc2	%0, $31"					\
	: "=r"( r0 ) )

#define gte_readLZCR( r0 ) __asm__ volatile (			\
	"mfc2	%0, $31;"					\
	"nop"							\
	: "=r"( r0 ) )

// More _b commands: the command alone, as gte_rtpt_b. The caller leaves two instructions between the
// last GTE load and the command.
#define gte_gpf0_b() __asm__ volatile (			\
	".word 0x4B90003D" )

#define gte_gpf12_b() __asm__ volatile (			\
	".word 0x4B98003D" )

#define gte_rtv0_b() __asm__ volatile (			\
	".word 0x4A486012" )

#define gte_rtv1_b() __asm__ volatile (			\
	".word 0x4A48E012" )

#define gte_rtv2_b() __asm__ volatile (			\
	".word 0x4A496012" )

#define gte_llv0_b() __asm__ volatile (			\
	".word 0x4A4A6012" )

#define gte_llv1_b() __asm__ volatile (			\
	".word 0x4A4AE012" )

#define gte_llv2_b() __asm__ volatile (			\
	".word 0x4A4B6012" )

// One control register of the rotation matrix (0 to 4) or the light matrix (8 to 12) from a value
// in any register. gte_SetRotMatrix and gte_SetLightMatrix load all five words from memory.
#define gte_ldR11R12( r0 ) __asm__ volatile (			\
	"ctc2	%0, $0"					\
	:							\
	: "r"( r0 ) )

#define gte_ldR13R21( r0 ) __asm__ volatile (			\
	"ctc2	%0, $1"					\
	:							\
	: "r"( r0 ) )

#define gte_ldR22R23( r0 ) __asm__ volatile (			\
	"ctc2	%0, $2"					\
	:							\
	: "r"( r0 ) )

#define gte_ldR31R32( r0 ) __asm__ volatile (			\
	"ctc2	%0, $3"					\
	:							\
	: "r"( r0 ) )

#define gte_ldR33( r0 ) __asm__ volatile (			\
	"ctc2	%0, $4"					\
	:							\
	: "r"( r0 ) )

#define gte_ldL11L12( r0 ) __asm__ volatile (			\
	"ctc2	%0, $8"					\
	:							\
	: "r"( r0 ) )

#define gte_ldL13L21( r0 ) __asm__ volatile (			\
	"ctc2	%0, $9"					\
	:							\
	: "r"( r0 ) )

#define gte_ldL22L23( r0 ) __asm__ volatile (			\
	"ctc2	%0, $10"					\
	:							\
	: "r"( r0 ) )

#define gte_ldL31L32( r0 ) __asm__ volatile (			\
	"ctc2	%0, $11"					\
	:							\
	: "r"( r0 ) )

#define gte_ldL33( r0 ) __asm__ volatile (			\
	"ctc2	%0, $12"					\
	:							\
	: "r"( r0 ) )

// One packed colour-matrix register from a value.
#define gte_ldLR1LR2( r0 ) __asm__ volatile ( \
	"ctc2 %0, $16" \
	: \
	: "r"( r0 ) )

#define gte_ldLR3LG1( r0 ) __asm__ volatile ( \
	"ctc2 %0, $17" \
	: \
	: "r"( r0 ) )

#define gte_ldLB1LB2( r0 ) __asm__ volatile ( \
	"ctc2 %0, $19" \
	: \
	: "r"( r0 ) )

// A command with a nop after it. The assembler of this build puts no nop between a command and a
// mfc2 or cfc2, and retail has none at most such reads, so a nop there was in the source
// (func_800A9CB0 and func_800A832C of SUBMAR).
#define gte_llv0_nop() __asm__ volatile (			\
	"nop;"							\
	"nop;"							\
	".word 0x4A4A6012;"					\
	"nop" )

#define gte_gpf12_nop() __asm__ volatile (			\
	"nop;"							\
	"nop;"							\
	".word 0x4B98003D;"					\
	"nop" )

#define gte_rtps_nop() __asm__ volatile (			\
	"nop;"							\
	"nop;"							\
	".word 0x4A180001;"					\
	"nop" )

// V1 or V2 from a short vector, as gte_ldv0 does for V0. The SDK header has gte_ldv0 and the
// three-vector gte_ldv3 only.
#define gte_ldv1( r0 ) __asm__ volatile (			\
	"lwc2	$2, 0( %0 );"					\
	"lwc2	$3, 4( %0 )"					\
	:							\
	: "r"( r0 ) )

#define gte_ldv2( r0 ) __asm__ volatile (			\
	"lwc2	$4, 0( %0 );"					\
	"lwc2	$5, 4( %0 )"					\
	:							\
	: "r"( r0 ) )

// RGBC from a value in any register; gte_ldrgb loads it from memory
#define gte_ldRGBC( r0 ) __asm__ volatile (			\
	"mtc2	%0, $6"						\
	:							\
	: "r"( r0 ) )

// One far-colour register (RFC, GFC or BFC) from a value. gte_ldfcdir writes all three in one
// statement, so its three values must all be ready first.
#define gte_ldRFC( r0 ) __asm__ volatile (			\
	"ctc2	%0, $21"					\
	:							\
	: "r"( r0 ) )

#define gte_ldGFC( r0 ) __asm__ volatile (			\
	"ctc2	%0, $22"					\
	:							\
	: "r"( r0 ) )

#define gte_ldBFC( r0 ) __asm__ volatile (			\
	"ctc2	%0, $23"					\
	:							\
	: "r"( r0 ) )

// avsz3 and dpcl with no nop before them, as gte_nclip_b. The caller leaves two instructions
// between the last GTE load and the command.
#define gte_avsz3_b() __asm__ volatile (			\
	".word 0x4B58002D" )

#define gte_dpcl_b() __asm__ volatile (			\
	".word 0x4A680029" )

// OTZ to a register, with no nop after it
#define gte_stOTZ( r0 ) __asm__ volatile (			\
	"mfc2	%0, $7"						\
	: "=r"( r0 ) )

// SXY0, SXY1 and SXY2 to the vertices of a POLY_F3 (offsets 8, 12 and 16), as the SDK macro
#define gte_stsxy3_f3( r0 ) __asm__ volatile (			\
	"swc2	$12, 8( %0 );"					\
	"swc2	$13, 12( %0 );"					\
	"swc2	$14, 16( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

// RGB2 to one word through a memory operand: the address keeps the base-and-offset form the
// compiler chose (gte_strgb needs the address in one register).
#define gte_strgb_m( r0 ) __asm__ volatile (			\
	"swc2	$22, %0"					\
	: "=m"( *(unsigned int*)(r0) ) )

// RGB0 or RGB1 to one word, as gte_strgb does for RGB2. The SDK header stores them only together
// with RGB2, in gte_strgb3 (func_800B01B0 of the chocobo model code).
#define gte_strgb_0( r0 ) __asm__ volatile (			\
	"swc2	$20, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_strgb_1( r0 ) __asm__ volatile (			\
	"swc2	$21, 0( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

// LZCR two instructions after the LZCS write (gte_ldlzc), with the nop of gte_readLZCR
#define gte_readLZCR_w( r0 ) __asm__ volatile (			\
	"nop;"							\
	"nop;"							\
	"mfc2	%0, $31;"					\
	"nop"							\
	: "=r"( r0 ) )

// IR0 = 0, from $zero
#define gte_lddp0() __asm__ volatile (				\
	"mtc2	$0, $8" )

// One control register (ctc2) or data register (mtc2) from $zero; n is the register number
#define gte_ldctl0( n ) __asm__ volatile (			\
	"ctc2	$0, $" #n )

#define gte_lddat0( n ) __asm__ volatile (			\
	"mtc2	$0, $" #n )

// V0 from two values in one statement, so both are computed before the first mtc2
#define gte_ldVXY0_VZ0( r0, r1 ) __asm__ volatile (		\
	"mtc2	%0, $0;"					\
	"mtc2	%1, $1"						\
	:							\
	: "r"( r0 ), "r"( r1 ) )

// Matrix products on RT, in the register style of gte_stclmv: IR1-IR3 go to $12-$14, then to a
// short vector in data registers xy and z (gte_stIR_ldV) or to three halfwords at offsets a, b and
// c of r0 (gte_stIR_sh). The _cmd forms start command cmd (the whole word) after the read, with
// the two nops of gte_rtv1; the _cmd_b forms start it with no nops, as gte_rtv1_b.
#define gte_stIR_pack_ldV( xy, z )				\
	"andi	$12, $12, 0xFFFF;"				\
	"sll	$13, $13, 16;"					\
	"or	$12, $12, $13;"					\
	"andi	$14, $14, 0xFFFF;"				\
	"mtc2	$12, $" #xy ";"					\
	"mtc2	$14, $" #z

#define gte_stIR_read						\
	"mfc2	$12, $9;"					\
	"mfc2	$13, $10;"					\
	"mfc2	$14, $11;"

#define gte_stIR_ldV( xy, z ) __asm__ volatile (		\
	gte_stIR_read						\
	gte_stIR_pack_ldV( xy, z )				\
	:							\
	:							\
	: "$12", "$13", "$14" )

#define gte_stIR_cmd_ldV( cmd, xy, z ) __asm__ volatile (	\
	gte_stIR_read						\
	"nop;"							\
	"nop;"							\
	".word " #cmd ";"					\
	gte_stIR_pack_ldV( xy, z )				\
	:							\
	:							\
	: "$12", "$13", "$14" )

#define gte_stIR_cmd_b_ldV( cmd, xy, z ) __asm__ volatile (	\
	gte_stIR_read						\
	".word " #cmd ";"					\
	gte_stIR_pack_ldV( xy, z )				\
	:							\
	:							\
	: "$12", "$13", "$14" )

#define gte_stIR_store_sh( a, b, c )				\
	"sh	$12, " #a "( %0 );"				\
	"sh	$13, " #b "( %0 );"				\
	"sh	$14, " #c "( %0 )"

#define gte_stIR_sh( r0, a, b, c ) __asm__ volatile (		\
	gte_stIR_read						\
	gte_stIR_store_sh( a, b, c )				\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14", "memory" )

#define gte_stIR_cmd_sh( cmd, r0, a, b, c ) __asm__ volatile (	\
	gte_stIR_read						\
	"nop;"							\
	"nop;"							\
	".word " #cmd ";"					\
	gte_stIR_store_sh( a, b, c )				\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14", "memory" )

#define gte_stIR_cmd_b_sh( cmd, r0, a, b, c ) __asm__ volatile (	\
	gte_stIR_read						\
	".word " #cmd ";"					\
	gte_stIR_store_sh( a, b, c )				\
	:							\
	: "r"( r0 )						\
	: "$12", "$13", "$14", "memory" )

// V1 or V2 from two values in one statement, as gte_ldVXY0_VZ0
#define gte_ldVXY1_VZ1( r0, r1 ) __asm__ volatile (		\
	"mtc2	%0, $2;"					\
	"mtc2	%1, $3"						\
	:							\
	: "r"( r0 ), "r"( r1 ) )

#define gte_ldVXY2_VZ2( r0, r1 ) __asm__ volatile (		\
	"mtc2	%0, $4;"					\
	"mtc2	%1, $5"						\
	:							\
	: "r"( r0 ), "r"( r1 ) )

// IR1-IR3 as in gte_stIR_sh, stored through three memory operands a, b and c (halfword lvalues):
// the compiler picks each address, and folds a constant base into a constant address.
#define gte_stIR_store_m					\
	"sh	$12, %0;"					\
	"sh	$13, %1;"					\
	"sh	$14, %2"

#define gte_stIR_shm( a, b, c ) __asm__ volatile (		\
	gte_stIR_read						\
	gte_stIR_store_m					\
	:							\
	: "m"( a ), "m"( b ), "m"( c )				\
	: "$12", "$13", "$14", "memory" )

#define gte_stIR_cmd_shm( cmd, a, b, c ) __asm__ volatile (	\
	gte_stIR_read						\
	"nop;"							\
	"nop;"							\
	".word " #cmd ";"					\
	gte_stIR_store_m					\
	:							\
	: "m"( a ), "m"( b ), "m"( c )				\
	: "$12", "$13", "$14", "memory" )

// One nop, as the SDK macro of this name
#define gte_nop() __asm__ volatile ( "nop" )

// MAC1-MAC3 to the translation vector TRX-TRZ, through $12-$14
#define gte_stMAC_ldTR() __asm__ volatile (			\
	"mfc2	$12, $25;"					\
	"mfc2	$13, $26;"					\
	"mfc2	$14, $27;"					\
	"ctc2	$12, $5;"					\
	"ctc2	$13, $6;"					\
	"ctc2	$14, $7"					\
	:							\
	:							\
	: "$12", "$13", "$14" )

// SXY0 to a POLY_G3 (offset 8), or SXY1 and SXY2 (offsets 16 and 24): gte_stsxy3_g3 in two parts
#define gte_stsxy0_g3( r0 ) __asm__ volatile (			\
	"swc2	$12, 8( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

#define gte_stsxy12_g3( r0 ) __asm__ volatile (		\
	"swc2	$13, 16( %0 );"					\
	"swc2	$14, 24( %0 )"					\
	:							\
	: "r"( r0 )						\
	: "memory" )

// IR1, IR2 and IR3 all from the word at byte offset a of r0
#define gte_ldIR123_lw( r0, a ) __asm__ volatile (		\
	"lwc2	$9, " #a "( %0 );"				\
	"lwc2	$10, " #a "( %0 );"				\
	"lwc2	$11, " #a "( %0 )"				\
	:							\
	: "r"( r0 ) )

// VXY0-VZ2 from three vertices at byte offsets a, b and c of r0, as gte_ldv3 with one base
#define gte_ldv3_lw( r0, a, b, c ) __asm__ volatile (		\
	"lwc2	$0, " #a "( %0 );"				\
	"lwc2	$1, " #a "+4( %0 );"				\
	"lwc2	$2, " #b "( %0 );"				\
	"lwc2	$3, " #b "+4( %0 );"				\
	"lwc2	$4, " #c "( %0 );"				\
	"lwc2	$5, " #c "+4( %0 )"				\
	:							\
	: "r"( r0 ) )

// Interleaved SXY and SZ words with one base address.
#define gte_stsxyz3c(r0) __asm__ volatile ( \
    "swc2 $12, 0(%0);" \
    "swc2 $17, 4(%0);" \
    "swc2 $13, 8(%0);" \
    "swc2 $18, 12(%0);" \
    "swc2 $14, 16(%0);" \
    "swc2 $19, 20(%0)" \
    : : "r"(r0) : "memory")

// SXY0-SXY2 to the three words at byte offset a of r0, as gte_stsxy3 with one base
#define gte_stsxy3_sw( r0, a ) __asm__ volatile (		\
	"swc2	$12, " #a "( %0 );"				\
	"swc2	$13, " #a "+4( %0 );"				\
	"swc2	$14, " #a "+8( %0 )"				\
	:							\
	: "r"( r0 )						\
	: "memory" )
#endif

#define gte_LoadMAC(r0, r1, r2) {	\
	gte_ldMAC1(r0);		\
	gte_ldMAC2(r1);		\
	gte_ldMAC3(r2);		\
}

// GTE macros for the terrain renderer.
// One GTE data word through a compiler-selected memory operand.
#ifdef PLATFORM_PSYZ
#define gte_stdata_m(n, dest) ((dest) = Psyz_GteDataRead(n))
#else
#define gte_stdata_m(n, dest) __asm__ volatile ( \
    "swc2 $" #n ", %0" : "=m"(dest))
#endif

// One GTE vertex from two words at a byte offset.
#ifdef PLATFORM_PSYZ
#define gte_ldvertex_lw(n, z, base, offset) do { \
    Psyz_GteDataWrite(n, *(unsigned int*)((unsigned char*)(base) + (offset))); \
    Psyz_GteDataWrite(z, *(unsigned int*)((unsigned char*)(base) + (offset) + 4)); \
} while (0)
#else
#define gte_ldvertex_lw(n, z, base, offset) __asm__ volatile ( \
    "lwc2 $" #n ", " #offset "(%0);" \
    "lwc2 $" #z ", " #offset "+4(%0)" : : "r"(base))
#endif

// Set all three background colour registers from one value.
#ifdef PLATFORM_PSYZ
#define gte_ldback(value) GteNativeSetBackColorRaw(value, value, value)
#else
#define gte_ldback(value) __asm__ volatile ( \
    "ctc2 %0, $13; ctc2 %0, $14; ctc2 %0, $15" : : "r"(value))
#endif

// One GTE data word at a byte offset, without a separate address register.
#ifdef PLATFORM_PSYZ
#define gte_stdata_sw(n, base, offset) (*(unsigned int*)((unsigned char*)(base) + (offset)) = Psyz_GteDataRead(n))
#else
#define gte_stdata_sw(n, base, offset) __asm__ volatile ( \
    "swc2 $" #n ", " #offset "(%0)" : : "r"(base) : "memory")
#endif

// Average four depths, with no leading delay instructions.
#ifdef PLATFORM_PSYZ
#define gte_avsz4_b() Psyz_GteCommand(0x0168002E)
#else
#define gte_avsz4_b() __asm__ volatile (".word 0x4B68002E")
#endif

// RTPS and SQR(0) when preceding instructions supply the input delay.
#ifdef PLATFORM_PSYZ
#define gte_rtps_b() Psyz_GteCommand(0x00180001)
#define gte_sqr0_b() Psyz_GteCommand(0x00A00428)
#else
#define gte_rtps_b() __asm__ volatile (".word 0x4A180001")
#define gte_sqr0_b() __asm__ volatile (".word 0x4AA00428")
#endif

// RBK and GBK share one source; BBK takes the second.
#ifdef PLATFORM_PSYZ
#define gte_ldback_pair(rg, b) GteNativeSetBackColorRaw(rg, rg, b)
#else
#define gte_ldback_pair(rg, b) __asm__ volatile ( \
    "ctc2 %0, $13; ctc2 %0, $14; ctc2 %1, $15" : : "r"(rg), "r"(b))
#endif

#endif
