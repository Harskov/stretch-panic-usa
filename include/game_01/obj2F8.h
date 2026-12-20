#ifndef GAME_01_OBJ2F8_H
#define GAME_01_OBJ2F8_H
#include "common.h"
#include "obj_006A6730.h"
#include "game_01/obj530.h"
#include "game_00/unit_00132690.h"

typedef struct Sub2F8_D4 {
    u8 unk_0[0x4];
    /* 0x04 */ f32 unk_4;
} Sub2F8_D4;

typedef struct Sub2F8_F0 {
    /* 0x00 */ s32 unk_0;
    u8 unk_4[0xC];
    /* 0x10 */ s32 unk_10;
} Sub2F8_F0;

/* The object with a backup pair for the two words at +0x64/+0x68, agreed by
   func_0016E740 and func_0016E760: func_0016E740 copies +0x64/+0x68 into
   +0x2F8/+0x2FC and func_0016E760 copies them back, so the two functions are the
   save and restore halves of one operation on one layout.

   The same object carries a state: func_00179DF0, func_00179E80, func_00179F40,
   func_0017A3D0, func_0017A5B0, func_0017A640 and func_0017A950 each store a state
   number at +0x2B0 (0, 1, 2, 4, 5, 6, 7), a count at +0x178 and a float at +0x180,
   and clear +0x2B4..+0x2BC. func_00179F40, func_0017A3D0, func_0017A5B0,
   func_0017A640 and func_0017A950 then pass the object unchanged to func_0016E760
   (func_00179F40 then clears the word at +0x504), and func_0017B170, which stores
   a vtable at +0x00 and writes +0x64/+0x68, is the only caller of both
   func_00179DF0 and func_0016E740. The word at +0x180 is a float: func_0017A980
   compares it with one, and the setters store 0.5, 0.75, 1.0 and 2.0 there.

   The Vec members are those func_0016E040, func_0016E0B0, func_0016E270, func_0016E340,
   func_0016DF60 and func_0017A5E0 pass to the vector functions; func_0017A5E0 hands its object on to
   func_0017A220, so it is this layout too.

   func_0017BBA0, func_0017BC80, func_0017BE20, func_0017BEE0, func_0017BEF0 and func_0017C0A0
   are slots of the function-pointer tables at D_0069D0F0 and after it, and func_0017BC80 passes
   its object to func_0017ABC0 and func_0017A3D0: the six work on this object. */
typedef struct Obj2F8 {
    unsigned char unk_00[0x10];
    /* 0x010 */ Quad unk_10;
    /* 0x020 */ Vec unk_20;
    /* 0x030 */ Vec unk_30;
    /* 0x040 */ Vec unk_40;
    unsigned char unk_50[0x8];
    /* 0x058 */ s32 unk_58;
    unsigned char unk_5C[0x4];
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ s32 unk_68;
    unsigned char unk_6C[0x34];
    /* 0x0A0 */ Quad unk_A0;
    /* 0x0B0 */ Quad unk_B0;
    unsigned char unk_C0[0x10];
    /* 0x0D0 */ Obj_00132690 *unk_D0;
    /* 0x0D4 */ Sub2F8_D4 *unk_D4;
    unsigned char unk_D8[0x4];
    /* 0x0DC */ s32 unk_DC;
    unsigned char unk_E0[0x4];
    /* 0x0E4 */ s32 unk_E4;
    unsigned char unk_E8[0x8];
    /* 0x0F0 */ Sub2F8_F0 *unk_F0;
    unsigned char unk_F4[0x18];
    /* 0x10C */ Holder *unk_10C;
    unsigned char unk_110[0x10];
    /* 0x120 */ Quad unk_120;
    unsigned char unk_130[0x4];
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ f32 unk_138;
    unsigned char unk_13C[0x4];
    /* 0x140 */ Quad unk_140;
    /* 0x150 */ Vec unk_150;
    unsigned char unk_160[0x4];
    /* 0x164 */ s32 unk_164;
    unsigned char unk_168[0x4];
    /* 0x16C */ s32 unk_16C;
    unsigned char unk_170[0x8];
    /* 0x178 */ s32 unk_178;
    unsigned char unk_17C[0x4];
    /* 0x180 */ f32 unk_180;
    unsigned char unk_184[0xC];
    /* 0x190 */ Elem_006A6730 unk_190;
    /* 0x1E0 */ Elem_006A6730 unk_1E0;
    unsigned char unk_230[0x10];
    /* 0x240 */ Vec unk_240;
    /* 0x250 */ Vec unk_250;
    /* 0x260 */ Vec unk_260;
    /* 0x270 */ Vec unk_270;
    /* 0x280 */ Vec unk_280;
    /* 0x290 */ s32 unk_290;
    unsigned char unk_294[0x1C];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    unsigned char unk_2C0[0x10];
    /* 0x2D0 */ Vec unk_2D0;
    unsigned char unk_2E0[0x4];
    /* 0x2E4 */ f32 unk_2E4;
    unsigned char unk_2E8[0x8];
    /* 0x2F0 */ f32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4;
    unsigned char unk_2F5[0x3];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    unsigned char unk_300[0x150];
    /* 0x450 */ Vec unk_450;
    /* 0x460 */ Vec unk_460;
    unsigned char unk_470[0x79];
    /* 0x4E9 */ u8 unk_4E9;
    unsigned char unk_4EA[0x2];
    /* 0x4EC */ f32 unk_4EC;
    unsigned char unk_4F0[0x4];
    /* 0x4F4 */ f32 unk_4F4;
    unsigned char unk_4F8[0x4];
    /* 0x4FC */ f32 unk_4FC;
    /* 0x500 */ f32 unk_500;
    /* 0x504 */ s32 unk_504;
    unsigned char unk_508[0x8];
    /* 0x510 */ u128 unk_510;
    /* 0x520 */ u128 unk_520;
    /* 0x530 */ u128 unk_530;
    /* 0x540 */ u128 unk_540;
    /* 0x550 */ u128 unk_550;
    /* 0x560 */ Vec unk_560;
    /* 0x570 */ Vec unk_570;
    /* 0x580 */ Vec unk_580;
    /* 0x590 */ Vec unk_590;
    /* 0x5A0 */ Vec unk_5A0;
    /* 0x5B0 */ Vec unk_5B0;
} Obj2F8;

#ifdef __cplusplus
extern "C" {
#endif

void func_0016E4D0(Obj2F8 *arg0, Elem_006A6730 *arg1, s32 arg2, Sub2F8_D4 *arg3, s32 arg4);

#ifdef __cplusplus
}
#endif
#endif
