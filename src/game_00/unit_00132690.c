#include "common.h"
#include "obj_006A6730.h"

typedef struct Slot {
    /* 0x00 */ Elem_006A6730 unk_0;
    /* 0x50 */ Vec unk_50;
    /* 0x60 */ f32 unk_60;
} Slot;

typedef struct Obj_00134880 {
    u8 pad_0[0x24];
    /* 0x24 */ u8 unk_24;
    u8 pad_25[3];
    /* 0x28 */ Slot *unk_28;
} Obj_00134880;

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

typedef struct Obj_00132690 {
    u8 pad_0[8];
    /* 0x08 */ s32 *unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    u8 pad_14[4];
    /* 0x18 */ u8 unk_18;
    u8 pad_19[3];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ Obj_00132880 *unk_20;
    /* 0x24 */ Obj_00132880_2 *unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
} Obj_00132690;

void func_00132B50();

void func_00132E10();

extern Elem_006A6730 *D_006A6BA0;

s32 func_00133640(Obj_00132690 *o, s32 arg1);

s32 func_00133A30(Obj_00132690 *o, s32 arg1);

s32 func_00133CE0(Obj_00132690 *o, s32 arg1);

s32 func_001340F0(Obj_00132690 *o, s32 arg1);

void func_001330F0(Obj_00132690 *o, s32 arg1);

void func_00133350(Obj_00132690 *o, s32 arg1);

void func_00132690(Obj_00132690 *o, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 i;

    o->unk_C = arg1;
    o->unk_10 = arg3;
    o->unk_38 = arg2;
    o->unk_18 = arg4;
    for (i = o->unk_8[0]; i != 0; i--) {
        func_00132B50(o, o->unk_8[i]);
    }
}

void func_00132700(Obj_00132690 *o, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 i;

    o->unk_C = arg1;
    o->unk_10 = arg3;
    o->unk_38 = arg2;
    o->unk_3C = arg4;
    o->unk_18 = arg5;
    for (i = o->unk_8[0]; i != 0; i--) {
        func_00132E10(o, o->unk_8[i]);
    }
}

void func_00132780(Obj_00132690 *o, Elem_006A6730 *arg1, s32 arg2, s32 arg3)
{
    Obj_006A6730 *obj;
    s32 i;

    func_00127930(D_006A6730, 2);
    o->unk_10 = arg2;
    o->unk_3C = arg3;
    D_006A6730->unk_378 = 0;
    obj = D_006A6730;
    *obj->cursor[obj->unk_378] = *arg1;
    obj->unk_350 |= 0x100 << obj->unk_378;
    for (i = o->unk_8[0]; i != 0; i--) {
        func_001330F0(o, o->unk_8[i]);
    }
    func_00127BA0(D_006A6730);
}

/* Each entry of the list at 0x8, from the last down, goes to func_00133350; the result is 1 when
   the float at unk_24->unk_30, set to unk_20->unk_20 before the walk, is lower after it. */
s32 func_00132880(Obj_00132690 *o, s32 arg1, Elem_006A6730 *arg2, s32 arg3, s32 arg4, Obj_00132880 *arg5, Obj_00132880_2 *arg6)
{
    s32 i;

    *D_006A6BA0 = *arg2;
    o->unk_38 = arg1;
    o->unk_10 = arg3;
    o->unk_40 = arg4;
    o->unk_20 = arg5;
    o->unk_24 = arg6;
    o->unk_24->unk_20 = o;
    o->unk_24->unk_30 = o->unk_20->unk_20;
    for (i = o->unk_8[0]; i != 0; i--) {
        func_00133350(o, o->unk_8[i]);
    }
    return o->unk_24->unk_30 < o->unk_20->unk_20;
}

/* Each list walk runs from the last entry down and stops at the first callee that returns nonzero. */
void func_00132970(Obj_00132690 *o, s32 arg1, Elem_006A6730 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    s32 i;

    *D_006A6BA0 = *arg2;
    o->unk_38 = arg1;
    o->unk_10 = arg3;
    o->unk_1C = arg4;
    o->unk_28 = arg5;
    o->unk_2C = arg6;
    for (i = o->unk_8[0]; i != 0; i--) {
        if (func_00133640(o, o->unk_8[i]) != 0)
            break;
    }
    for (i = o->unk_8[0]; i != 0; i--) {
        if (func_00133A30(o, o->unk_8[i]) != 0)
            break;
    }
}

/* Each list walk runs from the last entry down and stops at the first callee that returns nonzero. */
void func_00132A60(Obj_00132690 *o, s32 arg1, Elem_006A6730 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    s32 i;

    *D_006A6BA0 = *arg2;
    o->unk_38 = arg1;
    o->unk_10 = arg3;
    o->unk_1C = arg4;
    o->unk_30 = arg5;
    o->unk_34 = arg6;
    for (i = o->unk_8[0]; i != 0; i--) {
        if (func_00133CE0(o, o->unk_8[i]) != 0)
            break;
    }
    for (i = o->unk_8[0]; i != 0; i--) {
        if (func_001340F0(o, o->unk_8[i]) != 0)
            break;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00132B50);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00132E10);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_001330F0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00133350);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00133640);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00133A30);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00133CE0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_001340F0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00134520);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00134660);

void func_00134880(Obj_00134880 *arg0, Elem_006A6730 *arg1, Vec *arg2, f32 arg3)
{
    arg0->unk_24 = 1;
    arg0->unk_28->unk_0 = *arg1;
    arg0->unk_28->unk_50 = *arg2;
    arg0->unk_28->unk_60 = arg3;
    arg0->unk_28 = arg0->unk_28 + 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_001348F0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00134AC0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00134CF0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00132690", func_00134E20);
