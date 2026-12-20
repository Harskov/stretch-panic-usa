#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_00132690.h"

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

void func_00132B50();

void func_00132E10();

extern Elem_006A6730 *D_006A6BA0;

s32 func_00133640(Obj_00132690 *o, s32 arg1);

s32 func_00133A30(Obj_00132690 *o, s32 arg1);

s32 func_00133CE0(Obj_00132690 *o, s32 arg1);

s32 func_001340F0(Obj_00132690 *o, s32 arg1);

void func_001330F0(Obj_00132690 *o, s32 arg1);

void func_00133350(Obj_00132690 *o, s32 arg1);

void func_00132690(Obj_00132690 *o, Obj_006A6730 *arg1, s32 arg2, void *arg3, s32 arg4)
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

void func_00132700(Obj_00132690 *o, Obj_006A6730 *arg1, s32 arg2, void *arg3, void *arg4, s32 arg5)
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

void func_00132780(Obj_00132690 *o, Elem_006A6730 *arg1, void *arg2, void *arg3)
{
    s32 i;

    func_00127930(D_006A6730, 2);
    o->unk_10 = arg2;
    o->unk_3C = arg3;
    D_006A6730->unk_378 = 0;
    inline_0012C380(D_006A6730, arg1);
    for (i = o->unk_8[0]; i != 0; i--) {
        func_001330F0(o, o->unk_8[i]);
    }
    func_00127BA0(D_006A6730);
}

/* Each entry of the list at 0x8, from the last down, goes to func_00133350; the result is 1 when
   the float at unk_24->unk_30, set to unk_20->unk_20 before the walk, is lower after it. */
s32 func_00132880(Obj_00132690 *o, s32 arg1, Elem_006A6730 *arg2, void *arg3, s32 arg4, Obj_00132880 *arg5, Obj_00132880_2 *arg6)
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
void func_00132970(Obj_00132690 *o, s32 arg1, Elem_006A6730 *arg2, void *arg3, s32 arg4, void *arg5, Vec *arg6)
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
void func_00132A60(Obj_00132690 *o, s32 arg1, Elem_006A6730 *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6)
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
