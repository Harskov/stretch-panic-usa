#ifndef GAME_00_UNIT_00134FD0_H
#define GAME_00_UNIT_00134FD0_H
#include "common.h"

/* The classes unit_00134FD0 builds, with the constructors and destructors other units call. */

/* The base class of the parts that stand in two lists at once: func_00135570 puts the
   object at the front of both, func_001355E0 takes it out of both. */
typedef struct Obj_00135570 {
    /* 0x00 */ void *unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ f32 unk_8;
    /* 0x0C */ struct Obj_00135570 *link_C;
    /* 0x10 */ struct Obj_00135570 *link_10;
    /* 0x14 */ struct Obj_00135570 **unk_14;
    /* 0x18 */ struct Obj_00135570 *link_18;
    /* 0x1C */ struct Obj_00135570 *link_1C;
    /* 0x20 */ struct Obj_00135570 **unk_20;
} Obj_00135570;

/* The base class of the objects in the list headed by D_006A6CF0. */
typedef struct Obj_00135450 {
    /* 0x00 */ void *unk_0;
    /* 0x04 */ u8 pad_4[0x8C];
    /* 0x90 */ struct Obj_00135450 *link_90;
    /* 0x94 */ struct Obj_00135450 *link_94;
} Obj_00135450;

typedef struct Obj_00135770 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ u8 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} Obj_00135770;

typedef struct Obj_00135C70 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ Vec unk_30;
    /* 0x40 */ f32 unk_40;
    u8 pad_44[0xC];
} Obj_00135C70;

typedef struct Obj_00136440 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} Obj_00136440;

typedef struct Obj_001368A0 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    u8 pad_30[0x4];
} Obj_001368A0;

#ifdef __cplusplus
extern "C" {
#endif

Obj_00135450 *func_00135450(Obj_00135450 *o, s32 arg1, void *arg2);
Obj_00135450 *func_001354B0(Obj_00135450 *o, s16 flags);
Obj_00135570 *func_00135570(Obj_00135570 *o, Obj_00135570 **head_a, Obj_00135570 **head_b);
Obj_00135570 *func_001355E0(Obj_00135570 *o, s16 flags);
Obj_00135770 *func_001356A0(Obj_00135770 *self, Obj_00135570 **head_a, Obj_00135570 **head_b);
Obj_00135C70 *func_00135C70(Obj_00135C70 *self, Obj_00135570 **head_a, Obj_00135570 **head_b);
Obj_00136440 *func_00136440(Obj_00136440 *self, Obj_00135570 **head_a, Obj_00135570 **head_b);
Obj_001368A0 *func_001368A0(Obj_001368A0 *self, Obj_00135570 **head_a, Obj_00135570 **head_b);

#ifdef __cplusplus
}
#endif

#endif
