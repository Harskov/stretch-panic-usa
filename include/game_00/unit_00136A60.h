#ifndef GAME_00_UNIT_00136A60_H
#define GAME_00_UNIT_00136A60_H
#include "common.h"
#include "game_00/unit_00134FD0.h"
#include "game_00/unit_0012AA40.h"

/* The classes unit_00136A60 derives from Obj_00135570, with the constructors unit_0013B1F0 calls. */

typedef struct Obj_00139740 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s8 counter_34;
    /* 0x35 */ s8 counter_35;
} Obj_00139740;

typedef struct Obj_00139ED0 {
    /* 0x00 */ Obj_00135570 unk_0;
    u8 pad_24[0x11C];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    u8 pad_154[0x4];
    /* 0x158 */ Obj_0012AF20 *unk_158;
    /* 0x15C */ Obj_0012AF20 *unk_15C;
    /* 0x160 */ u8 unk_160;
    u8 pad_161[0xF];
} Obj_00139ED0;

#ifdef __cplusplus
extern "C" {
#endif

Obj_00139740 *func_00139740(Obj_00139740 *self, s32 arg1, Obj_00135570 **head_a, Obj_00135570 **head_b, f32 arg4, f32 arg5);
Obj_00139ED0 *func_00139ED0(Obj_00139ED0 *volatile self, Obj_00135570 **head_a, Obj_00135570 **head_b);

#ifdef __cplusplus
}
#endif

#endif
