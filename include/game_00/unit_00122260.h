#ifndef GAME_00_UNIT_00122260_H
#define GAME_00_UNIT_00122260_H
#include "common.h"

/* The class func_001392C0 constructs and func_00122260 destroys: five parts, each with its
   own table pointer. The 0x7000xxxx words are addresses in the EE's scratchpad RAM
   (0x70000000-0x70003FFF). */
typedef struct Obj_00122260 {
    /* 0x00 */ s32 *unk_0;
    u8 pad_4[0xC];
    /* 0x10 */ s32 *unk_10;
    u8 pad_14[0x30];
    /* 0x44 */ f32 unk_44;
    u8 pad_48[0xC];
    /* 0x54 */ u32 unk_54;
    u8 pad_58[0x8];
    /* 0x60 */ s32 *unk_60;
    u8 pad_64[0x30];
    /* 0x94 */ f32 unk_94;
    u8 pad_98[0xC];
    /* 0xA4 */ u32 unk_A4;
    u8 pad_A8[0x8];
    /* 0xB0 */ s32 *unk_B0;
    u8 pad_B4[0x30];
    /* 0xE4 */ f32 unk_E4;
    u8 pad_E8[0xC];
    /* 0xF4 */ u32 unk_F4;
    u8 pad_F8[0x8];
    /* 0x100 */ s32 *unk_100;
    u8 pad_104[0x10];
    /* 0x114 */ u32 unk_114;
} Obj_00122260;

Obj_00122260 *func_00122260(Obj_00122260 *arg0, s16 arg1);

#endif
