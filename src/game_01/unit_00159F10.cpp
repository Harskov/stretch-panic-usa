#include "common.h"
#include "game_01/obj_006A6988.h"

#include "game_01/obj1F0.h"

#include "game_01/actorC4.h"

#include "game_01/scratchpad.h"

#include "game_01/unit_00157CC0.h"
#include "vec.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/obj_006A6B80.h"
#include "game_00/unit_0012C810.h"
#include "game_01/unit_0016BDF0.h"

extern "C" {

/* The object held at +0x90: its vtable carries the call at +0x10, and its word at +0x28
   is pointed at its own bytes from +0x30. */
class Sub_0015A4A0 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
};

class Obj_0015A4A0 : public Sub_0015A4A0 {
public:
    u8 unk_04[0x20];
    u8 unk_24;
    u8 unk_25[3];
    void *unk_28;
    u8 unk_2C[4];
    u8 unk_30[0x10];
};

typedef struct Obj {
    u8 unk_00[0x10];
    Quad unk_10;
    Quad unk_20;
    Quad unk_30;
    Quad unk_40;
    u8 unk_50[0x10];
    /* 0x60 */ u32 flags_60;
    u32 unk_64;
    u32 unk_68;
    u8 unk_6C[0x24];
    Obj_0015A4A0 *unk_90;
    u8 unk_94[0x1C];
    /* 0xB0 */ Elem_006A6730 unk_B0;
    u8 unk_100[0x70];
    Quad unk_170;
    Quad unk_180;
    f32 unk_190;
    u8 unk_194[0x2C];
    /* 0x1C0 */ s32 counter_1C0;
    s32 unk_1C4;
    s32 unk_1C8;
    s32 unk_1CC;
    s32 unk_1D0;
    /* 0x1D4 */ s32 counter_1D4;
    /* 0x1D8 */ u32 flags;
    u8 unk_1DC[0x14];
    Quad unk_1F0;
    Quad unk_200;
    u8 unk_210[0x10];
    s32 unk_220;
    u8 unk_224[0x2C];
    u8 unk_250[0x10];
    s32 unk_260;
} Obj;

extern s32 func_00131B30(Obj *arg0, void *arg1, f32 *arg2, ObjC8 *arg3, void *arg4);

void func_0015BA00(Obj1F0 *arg0, ObjCC *arg1);

void * __nw__FUi(u32);

/* the object whose quadword at +0x10 is passed to func_0016B960 and copied whole */
typedef struct Obj_0015BA80 {
    u8 unk_00[0x10];
    /* 0x10 */ Quad unk_10;
} Obj_0015BA80;

extern u8 D_006A69D8;

void func_0012AA10(f32 arg0, void *arg1, s32 arg2);

void func_0016B960(Quad *arg0, f32 arg1);

s32 func_0015B620(Obj1F0 *arg0, ObjCC *arg1);

s32 func_0015B800(Obj1F0 *arg0, ObjCC *arg1);

s32 func_0015B8E0(Obj1F0 *arg0, ObjCC *arg1);

s32 func_0015B540(Obj *arg0, ObjC8 *arg1);

void func_0015B500(Obj1F0 *arg0, ObjCC *arg1);

struct Sub_0015B800 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3(Elem_006A6730 *);
    virtual void m4();
    virtual s32 m5(ObjCC *);
};

typedef struct Sub_0015B800_2 {
    Vec unk_0;
    Vec unk_10;
    u8 pad_20[0x10];
} Sub_0015B800_2;

void *func_00159F10(Obj1F0 *o) {
    return &o->unk_10;
}

float func_00159F20(void) {
    return 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_00159F30);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015A3C0);

extern "C" {
void * __nw__FUi(u32);

extern Quad D_005AFBC0;
extern Quad D_005AFBD0;
void func_0015AD60(Obj *arg0, Quad *arg1, Quad *arg2);
void func_0015AFB0(Obj *arg0, Quad *arg1, Quad *arg2);
void func_0015B2C0(Obj *arg0, Quad *arg1, Quad *arg2);
void func_00163A90(void *arg0, Quad *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6);
void func_0016BE10(s32 arg0);

bool func_0015A4A0(Obj *arg0);
}

// One step of the object: runs the handler +0x1C4 selects on two stack quads, folds them into
// +0x30/+0x40 and those into +0x10/+0x20, builds a 0x80-byte object every fourth step and sets
// the flag words; returns whether bit 0x10000 of +0x60 is clear.
bool func_0015A4A0(Obj *arg0)
{
    Quad quad0 = D_005AFBC0;
    Quad quad1 = D_005AFBD0;
    Quad quad2;
    Obj_0015A4A0 *sub;

    arg0->unk_90->m2();
    sub = arg0->unk_90;
    sub->unk_24 = 0;
    sub->unk_28 = sub->unk_30;
    arg0->unk_180 = *D_006A6B80->m12(&arg0->unk_10.vec0);

    if (arg0->unk_1C4 != arg0->unk_1C8) {
        arg0->unk_1C8 = arg0->unk_1C4;
        arg0->unk_1CC = 0;
        arg0->unk_1D0 = 0;
        arg0->counter_1D4 = 0;
    }

    switch (arg0->unk_1C4) {
    case 0:
        func_0015AD60(arg0, &quad0, &quad1);
        break;
    case 1:
        func_0015AFB0(arg0, &quad0, &quad1);
        break;
    case 2:
        func_0015B2C0(arg0, &quad0, &quad1);
        break;
    }
    arg0->counter_1D4++;

    func_0012E9E0(&quad0.vec0, &arg0->unk_30.vec0, &quad0.vec0, 0.0625f);
    func_0012E9E0(&quad1.vec0, &arg0->unk_40.vec0, &quad1.vec0, 0.25f);

    inline_0015A4A0(&arg0->unk_30.vec0, &quad0.vec0);
    inline_0015A4A0(&arg0->unk_40.vec0, &quad1.vec0);
    inline_0015A4A0(&arg0->unk_10.vec0, &arg0->unk_30.vec0);
    inline_0015A4A0(&arg0->unk_20.vec0, &arg0->unk_40.vec0);

    func_0012DD20(&arg0->unk_B0, &arg0->unk_40.vec0);
    // pi / 32 per step
    arg0->unk_190 += 3.14159265f / 32.0f;

    if ((arg0->counter_1D4 & 3) == 0) {
        s32 sel;
        void *mem;

        func_0012E9A0(&arg0->unk_10.vec0, &arg0->unk_170.vec0, &quad2.vec0, -0.5f);
        sel = (arg0->counter_1C0 & 1) ? 0 : 3;
        mem = __nw__FUi(0x80);
        if (mem != 0) {
            func_00163A90(mem, &quad2, 1, sel, 3, 12, 0.5f);
        }
        arg0->counter_1C0++;
    }

    if (arg0->flags & 1) {
        arg0->unk_64 |= 1;
        arg0->unk_68 |= 0x19;
    } else {
        arg0->unk_64 &= ~1;
        arg0->unk_68 &= ~0x19;
    }

    if (arg0->flags & 2) {
        arg0->unk_220 = 3;
    } else {
        arg0->unk_220 = 1;
    }

    func_0016BE10(arg0->unk_260);
    arg0->flags_60 &= ~0x06080000;
    return !(arg0->flags_60 & 0x10000);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015A780);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015AAC0);

/* the same dispatch on the state at +0xC0 as func_0015AD30; state 0 hands the owner's first
   16 bytes to func_0015B500, which fills them with the vector at +0x250 */
void func_0015AC70(Obj1F0 *arg0, ObjCC *arg1)
{
    switch (arg1->unk_C0) {
    case 0:
        func_0015B500(arg0, arg1);
        break;
    }
}

/* the same dispatch on the owner's state at +0xC0 as func_00159370, passing on the
   handler's result; an unhandled state gives 0. func_0015B540's prototype types the
   pair as Obj/ObjC8, the other handlers as Obj1F0/ObjCC: the two views are unreconciled */
s32 func_0015ACA0(Obj1F0 *arg0, ObjCC *arg1)
{
    switch (arg1->unk_C0) {
    case 0:
        return func_0015B540((Obj *)arg0, (ObjC8 *)arg1);
    case 6:
        return func_0015B620(arg0, arg1);
    case 3:
        return func_0015B800(arg0, arg1);
    case 4:
        return func_0015B8E0(arg0, arg1);
    }
    return 0;
}

void func_0015AD30(Obj1F0 *arg0, ObjCC *arg1)
{
    switch (arg1->unk_C0) {
    case 0:
        func_0015BA00(arg0, arg1);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015AD60);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015AFB0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015B2C0);

void func_0015B500(Obj1F0 *arg0, ObjCC *arg1)
{
    arg0->unk_1F0 = arg0->unk_10;
    arg0->unk_200 = arg0->unk_30;
    arg1->unk_00 = arg0->unk_250;
}

// registers: out = the f32 func_00131B30 writes through its third argument, compared with zero
s32 func_0015B540(Obj *arg0, ObjC8 *arg1)
{
    f32 out;
    f32 zero;

    arg0->unk_1F0 = arg0->unk_10;
    arg0->unk_200 = arg0->unk_30;
    if (func_00131B30(arg0, arg0->unk_250, &out, arg1, arg1->unk_80) != 0) {
        arg0->unk_10 = arg0->unk_1F0;
        arg0->unk_30 = arg0->unk_200;
        if (arg1->unk_C4->unk_54 == 4) {
            arg0->flags_60 |= 0x80000;
        }
        zero = 0.0f;
        if (out != zero || (arg0->flags & 2)) {
            arg0->flags_60 |= 0x80000;
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015B620);

extern "C" {
u8 func_00134520(void *, Sub_0015B800_2 *, void *);
s32 func_0015B800(Obj1F0 *arg0, ObjCC *arg1);
}

/* Transforms the two vectors for func_00134520 only when the virtual test succeeds. */
s32 func_0015B800(Obj1F0 *arg0, ObjCC *arg1)
{
    Sub_0015B800_2 pair;
    Elem_006A6730 mat;
    Elem_006A6730 mat2;

    func_0012D430(&mat);
    func_0012D450(&mat, arg0->unk_10.vec0.x, arg0->unk_10.vec0.y, arg0->unk_10.vec0.z);
    func_0012C8F0(&mat, &arg0->unk_B0);
    arg0->unk_1E0->m3(&mat);
    if (arg0->unk_1E0->m5(arg1) != 0) {
        arg1->unk_B0 = arg1->unk_20.x;
        func_0012CA90(&mat, &mat2);
        func_0012CA60(mat2.unk_0.v0, &arg1->unk_00, &pair.unk_0);
        func_0012C9C0(mat.unk_0.v0, &arg1->unk_10, &pair.unk_10);
        return func_00134520(arg0->unk_90, &pair, &arg1->unk_80);
    }
    return 0;
}

extern "C" {
extern u8 D_005AFBB0[];

void func_001348F0(void *, ObjCC *, void *, void *);
s32 func_0015B8E0(Obj1F0 *arg0, ObjCC *arg1);
}

/* Returns 0 unless the word at +0x60 of arg1 equals the one at +0x58 of arg0. Otherwise passes
   the vectors of arg1 through the matrix built from arg0, calls func_001348F0 on them between
   the two groups, and returns 1. */
s32 func_0015B8E0(Obj1F0 *arg0, ObjCC *arg1)
{
    Elem_006A6730 mat;
    Elem_006A6730 mat2;
    s32 expected;
    f32 zero;

    expected = arg0->unk_58;
    if (arg1->unk_60 == expected) {
        func_0012D430(&mat);
        func_0012D450(&mat, arg0->unk_10.vec0.x, arg0->unk_10.vec0.y, arg0->unk_10.vec0.z);
        func_0012C8F0(&mat, &arg0->unk_B0);
        func_0012CA90(&mat, &mat2);
        func_0012C950(mat.unk_0.v0, &arg1->unk_00);
        func_0012C950(mat.unk_0.v0, &arg1->unk_10);
        func_0012C950(mat.unk_0.v0, &arg1->unk_20);
        func_001348F0(arg0->unk_90, arg1, D_005AFBB0, &arg1->unk_80);
        func_0012CA30(mat.unk_0.v0, &arg1->unk_80);
        func_0012CA30(mat.unk_0.v0, &arg1->unk_A0);
        zero = 0.0f;
        if (arg1->unk_70 != zero) {
            arg0->unk_60 |= 0x4000000;
            func_0016BED0(0, arg1->unk_70, arg0->unk_60, arg0->unk_264, 0);
        }
        return 1;
    }
    return 0;
}

void func_0015BA00(Obj1F0 *arg0, ObjCC *arg1) {
    f32 zero;

    arg0->unk_10 = arg0->unk_1F0;
    arg0->unk_30 = arg0->unk_200;
    if (arg1->unk_C8->unk_54 == 4) {
        arg0->unk_60 |= 0x80000;
    }
    zero = 0.0f;
    if ((arg1->unk_80.x != zero) || (arg0->flags & 2)) {
        arg0->unk_60 |= 0x80000;
    }
}

/* fills a parameter block from the scratchpad quadword at 0x70000BE0, then refills it from
   the object's quadword at +0x10 and hands it to the 0x60-byte object operator new returns;
   the float is probably func_0012AA10's first parameter, since the target loads it ahead of the pointer */
void func_0015BA80(Obj_0015BA80 *arg0)
{
    Sub_001584D0 params;
    struct Obj_001584D0 *obj;

    params.unk_0 = *SPR_QUAD;
    params.unk_10 = 10.0f;
    params.unk_14 = 1.0f;
    params.unk_18 = 0.25f;
    params.unk_1C = 0;
    params.unk_20 = 2;
    params.unk_24 = 0x40;
    if (D_006A69D8 != 0) {
        func_0012AA10(0.7f, &D_006A6988->unk_4, 8);
    }
    func_0016B960(&arg0->unk_10, 1.25f);
    params.unk_0 = arg0->unk_10;
    params.unk_10 = 12.0f;
    params.unk_14 = 1.0f;
    params.unk_1C = 0;
    params.unk_20 = 0x12;
    params.unk_24 = 0x78;
    if ((obj = (struct Obj_001584D0 *)__nw__FUi(0x60)) != 0) {
        func_001584D0(obj, &params);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00159F10", func_0015BBB0);

}
