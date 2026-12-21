#ifndef GAME_00_UNIT_00132690_H
#define GAME_00_UNIT_00132690_H
#include "common.h"
#include "obj_006A6730.h"

struct Obj_00132690;

typedef struct Obj_00132880 {
    u8 pad_0[0x20];
    /* 0x20 */ f32 unk_20;
} Obj_00132880;

typedef struct Obj_00132880_2 {
    u8 pad_0[0x20];
    /* 0x20 */ struct Obj_00132690 *unk_20;
    u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30;
} Obj_00132880_2;

/* unk_8 is a list whose first word is its length. The functions below store their arguments
   in the object, then walk the list from the last entry down. */
typedef struct Obj_00132690 {
    u8 pad_0[8];
    /* 0x08 */ s32 *unk_8;
    /* 0x0C */ Obj_006A6730 *unk_C;
    /* 0x10 */ void *unk_10;
    u8 pad_14[4];
    /* 0x18 */ u8 unk_18;
    u8 pad_19[3];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ Obj_00132880 *unk_20;
    /* 0x24 */ Obj_00132880_2 *unk_24;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ Vec *unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ s32 unk_40;
} Obj_00132690;

#ifdef __cplusplus
extern "C" {
#endif

void func_00132690(Obj_00132690 *o, Obj_006A6730 *arg1, s32 arg2, void *arg3, s32 arg4);
void func_00132700(Obj_00132690 *o, Obj_006A6730 *arg1, s32 arg2, void *arg3, void *arg4, s32 arg5);
void func_00132780(Obj_00132690 *o, Elem_006A6730 *arg1, void *arg2, void *arg3);
void func_00132970(Obj_00132690 *o, s32 arg1, Elem_006A6730 *arg2, void *arg3, s32 arg4, void *arg5, Vec *arg6);

#ifdef __cplusplus
}
#endif

#endif
