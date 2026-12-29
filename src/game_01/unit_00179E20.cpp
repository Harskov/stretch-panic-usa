#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "game_01/obj2F8.h"
#include "game_01/unit_0016BDF0.h"
#include "game_00/unit_0013DE70.h"
#include "game_00/unit_0013BD60.h"
#include "game_01/unit_0016FA30.h"

extern "C" {

void func_00179E80(Obj2F8 *arg0);

void func_0016E760(Obj2F8 *arg0);

void func_0017AFC0(Obj2F8 *arg0);

typedef struct Obj4E8 {
    u8 pad0[0x4E8];
    u8 unk_4E8;
} Obj4E8;

s32 func_0016CF10(...);

f32 func_0012E850(...);

void func_0012E9A0(void *, void *, void *, f32);

void func_0017A220(Obj2F8 *arg0);

typedef struct Obj_0017C3C0 {
    u8 unk_0[0x10];
    u128 unk_10;
    u8 unk_20[0x100];
    u128 unk_120;
    u8 unk_130[0x3BC];
    f32 unk_4EC;
} Obj_0017C3C0;

extern Quad D_00699240;

extern Quad D_00699250;


void func_0017ABC0(Obj2F8 *arg0);

s32 func_0017C4A0(Obj2F8 *arg0);

s32 func_0017C430(Obj2F8 *arg0);

s32 func_0017C370(Obj2F8 *arg0);

bool func_00172C00(Sub2F8_D4 *, s32, f32);

typedef struct Obj_0017C0A0 {
    u8 unk_0[0x54];
    /* 0x54 */ s32 unk_54;
    u8 unk_58[0x8];
    /* 0x60 */ s32 unk_60;
    u8 unk_64[0x4];
    /* 0x68 */ s32 flags;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
    u8 unk_74[0xC];
    /* 0x80 */ Quad unk_80;
    u8 unk_90[0x10];
    /* 0xA0 */ Vec unk_A0;
} Obj_0017C0A0;


void func_00179F90(Obj2F8 *arg0);

void func_0017A270(Obj2F8 *arg0);

void func_0017A400(Obj2F8 *arg0);

void func_0017A670(Obj2F8 *arg0);

void func_0017AC80(Obj2F8 *arg0);

void func_0017B050(Obj2F8 *arg0);

void func_0017BD40(Obj2F8 *arg0);

extern Vec *D_006AF090;

void func_00179E20(Obj2F8 *o)
{
    f32 zero;

    zero = 0.0f;
    if (o->unk_2F0 != zero && o->unk_2E4 > 0.7f) {
        o->unk_120 = o->unk_10;
        func_00179E80(o);
    }
}

void func_00179E80(Obj2F8 *arg0)
{
    arg0->unk_2B0 = 1;
    arg0->unk_178 = 0;
    arg0->unk_180 = 0.5f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    arg0->unk_64 = 0;
    arg0->unk_68 = 0;
    arg0->unk_4E9 = 0;
    arg0->unk_510 = arg0->unk_10.unk_0;
}

typedef struct Elem_001A0880 {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ f32 unk_8;
    u8 unk_C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    u8 unk_18[0x8];
} Elem_001A0880;

class Sub_0017BA40 {
public:
    virtual void unk_08();
    virtual void unk_0C();
    virtual void unk_10();
    virtual void unk_14();
    virtual void unk_18();
    virtual void unk_1C();
    virtual void unk_20();
    virtual void unk_24();
    virtual void unk_28();
};

class Obj_0017BA40 : public Sub_0017BA40 {
public:
    u8 unk_4[0x108];
    /* 0x10C */ s32 unk_10C;
    u8 unk_110[0x54];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 flags;
    u8 unk_16C[0x24];
    /* 0x190 */ s32 unk_190;
};

void func_00179EC0(Obj2F8 *arg0)
{
    arg0->unk_10.unk_0 = arg0->unk_510;
    arg0->unk_290 = 0;
    func_0012E9A0(&arg0->unk_280, (void *)0x70000BA0, &arg0->unk_280, 0.001f);
    if (func_0017C430(arg0) != 0 || func_0017C370(arg0) != 0) {
        func_0017A220(arg0);
    }
}

void func_00179F40(Obj2F8 *arg0)
{
    arg0->unk_2B0 = 2;
    arg0->unk_178 = 0;
    arg0->unk_180 = 0.75f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    func_0016E760(arg0);
    arg0->unk_504 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_00179F90);

void func_0017A220(Obj2F8 *arg0)
{
    arg0->unk_2B0 = 3;
    arg0->unk_178 = 0;
    arg0->unk_180 = 0.75f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    func_0016E760(arg0);
    arg0->unk_504 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017A270);

void func_0017A3D0(Obj2F8 *arg0)
{
    arg0->unk_2B0 = 4;
    arg0->unk_178 = 8;
    arg0->unk_180 = 1.0f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    func_0016E760(arg0);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017A400);

void func_0017A5B0(Obj2F8 *arg0)
{
    arg0->unk_2B0 = 5;
    arg0->unk_178 = 0;
    arg0->unk_180 = 2.0f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    func_0016E760(arg0);
}

void func_0017A5E0(Obj2F8 *arg0)
{
    func_0012E9A0(&arg0->unk_270, &arg0->unk_250, &arg0->unk_270, 0.015f);
    arg0->unk_2B8 = arg0->unk_2B8 + 1;
    if (arg0->unk_2B8 >= 0x3C) {
        func_0017A220(arg0);
    }
}

void func_0017A640(Obj2F8 *arg0)
{
    arg0->unk_2B0 = 6;
    arg0->unk_178 = 7;
    arg0->unk_180 = 1.0f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    func_0016E760(arg0);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017A670);

void func_0017A950(Obj2F8 *arg0)
{
    arg0->unk_2B0 = 7;
    arg0->unk_178 = 5;
    arg0->unk_180 = 1.0f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    func_0016E760(arg0);
}

/* Two stages of state 7, kept in unk_2B4; func_00172C00 ends each one. While the float at
   unk_D4->unk_4 lies between 58 and 70 (probably animation frames), the stage sets one member of
   unk_F0 and one of the two vectors, and calls func_0013DF50 when unk_180 covers the distance. */
void func_0017A980(Obj2F8 *arg0)
{
    f32 diff;
    Holder *obj;

    switch (arg0->unk_2B4) {
    case 0:
        diff = arg0->unk_D4->unk_4 - 58.0f;
        if (0.0f < diff && diff < 12.0f) {
            if (diff <= arg0->unk_180) {
                arg0->unk_10C->unk_60->unk_18 = 1.0f;
                obj = arg0->unk_10C;
                obj->unk_60->unk_00 = func_0013DF50(obj->unk_60->unk_00, *D_006A6D10, 0x1A,
                                                   obj->unk_60->unk_04, obj->unk_60->unk_0C, obj->unk_60->unk_08);
            }
            arg0->unk_2F4 = 1;
            arg0->unk_F0->unk_10 = 1;
            arg0->unk_570.x = 0.6f;
            arg0->unk_570.y = 0.0f;
            arg0->unk_570.z = 0.7f;
            arg0->unk_570.w = 1.0f;
        }
        if (func_00172C00(arg0->unk_D4, 0, 1.0f)) {
            arg0->unk_2B4 = 1;
            arg0->unk_178 = 6;
        }
        break;
    case 1:
        diff = arg0->unk_D4->unk_4 - 58.0f;
        if (0.0f < diff && diff < 12.0f) {
            if (diff <= arg0->unk_180) {
                arg0->unk_10C->unk_60->unk_18 = 1.0f;
                obj = arg0->unk_10C;
                obj->unk_60->unk_00 = func_0013DF50(obj->unk_60->unk_00, *D_006A6D10, 0x1A,
                                                   obj->unk_60->unk_04, obj->unk_60->unk_0C, obj->unk_60->unk_08);
            }
            arg0->unk_2F4 = 1;
            arg0->unk_F0->unk_0 = 1;
            arg0->unk_560.x = -0.6f;
            arg0->unk_560.y = 0.0f;
            arg0->unk_560.z = 0.7f;
            arg0->unk_560.w = 1.0f;
        }
        if (func_00172C00(arg0->unk_D4, 0, 1.0f)) {
            func_0017A220(arg0);
        }
        break;
    }
}

/* Enters state 8 once (count 0xB, 0.5 at +0x180, like the other state setters), halves the xyz of the vector at +0x30, then refreshes the record behind
   +0x10C; what func_0013DF50 computes from it is not known yet. */
void func_0017ABC0(Obj2F8 *arg0)
{
    register Vec *v;
    register f32 s;
    Holder *p;

    if (arg0->unk_2B0 != 8) {
        arg0->unk_2B0 = 8;
        arg0->unk_178 = 0xB;
        arg0->unk_180 = 0.5f;
        arg0->unk_2BC = 0;
        arg0->unk_2B8 = 0;
        arg0->unk_2B4 = 0;
        func_0016E760(arg0);

        s = 0.5f;
        v = &arg0->unk_30;
        asm {
            mfc1 v0, s
            lqc2 vf1, 0(v)
            qmtc2.ni v0, vf2
            vmulx.xyz vf1, vf1, vf2x
            sqc2 vf1, 0(v)
        }

        arg0->unk_4E9 = 0;
        arg0->unk_10C->unk_60->unk_18 = 0.5f;
        p = arg0->unk_10C;
        p->unk_60->unk_00 = func_0013DF50(p->unk_60->unk_00, *D_006A6D10, 0x24,
                                         p->unk_60->unk_04, p->unk_60->unk_0C, p->unk_60->unk_08);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017AC80);

/* Enters state 9. Adds six percent of the scratchpad vector at 0x70000BA0
   to +0x30 and a random offset of up to pi/6 to +0x40. */
void func_0017AFC0(Obj2F8 *arg0)
{
    register f32 *offset;
    register Vec *dst;
    f32 scale;

    arg0->unk_2B0 = 9;
    arg0->unk_178 = 0;
    arg0->unk_180 = 0.0f;
    arg0->unk_2BC = 0;
    arg0->unk_2B8 = 0;
    arg0->unk_2B4 = 0;
    arg0->unk_64 = 0;
    arg0->unk_68 = 0x40;

    scale = 0.06f;
    func_0012E9A0(&arg0->unk_30, (void *)0x70000BA0, &arg0->unk_30, scale);
    offset = func_0016FAB0(0.5235988f);
    dst = &arg0->unk_40;
    asm {
        lqc2 vf1, 0(dst)
        lqc2 vf2, 0(offset)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017B050);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017B170);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017B530);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017B7A0);

s32 func_0017B930(Obj4E8 *arg0)
{
    if (arg0->unk_4E8 == 0) {
        return 1;
    }
    return func_0016CF10();
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017B960);

extern "C" {
extern Elem_001A0880 D_001A0880[];
void func_00172D10(s32, void *);
void func_0017BA40(Obj_0017BA40 *arg0);
}

/* When bit 0 of +0x168 is set, the virtual call at 0x28 runs between two func_00127930 and two
   func_00127BA0 calls on D_006A6730, with bit 0x100 set in its word at +0x360 and the values of
   one D_001A0880 entry handed over first; then +0x10C and +0x190 go to func_00172D10. */
void func_0017BA40(Obj_0017BA40 *arg0)
{
    if (arg0->flags & 1) {
        Elem_001A0880 *entry;
        Obj_006A6730 *obj;
        f32 val10;
        f32 val14;

        func_00127930(D_006A6730, 0);
        func_00127930(D_006A6730, 10);
        inline_00178990(D_006A6730, D_006A6730->flags_360 | 0x100);
        entry = &D_001A0880[arg0->unk_164];
        obj = D_006A6730;
        val10 = entry->unk_10;
        val14 = entry->unk_14;
        obj->unk_18A0 = val10;
        obj->unk_18A4 = val14;
        func_00127570(obj, entry->unk_0, entry->unk_4, entry->unk_8);
        arg0->unk_28();
        func_00127BA0(D_006A6730);
        func_00127BA0(D_006A6730);
    } else {
        arg0->unk_28();
    }
    func_00172D10(arg0->unk_10C, &arg0->unk_190);
}

/* Copies the object's five-quad block one slot past the current list entry, advances the
   entry over it for the call, then steps it back; both changes set the entry's bit at 0x100. */
void func_0017BBA0(Obj2F8 *arg0)
{
    inline_0013E530(D_006A6730, &arg0->unk_190);
    func_00132690(arg0->unk_D0, D_006A6730, arg0->unk_DC, arg0->unk_D4, 0);
    inline_0013E530_2(D_006A6730);
}

/* Hands the object to func_0017ABC0 when func_0017C4A0 agrees and the word at +0x2B0 is not 9;
   when +0x134 is 3 and +0x164 is not, passes it to func_0017A3D0 and raises +0x34 by 0.15;
   then resets the two vectors at +0x560 and +0x570. */
void func_0017BC80(Obj2F8 *arg0)
{
    if (func_0017C4A0(arg0) != 0 && arg0->unk_2B0 != 9) {
        func_0017ABC0(arg0);
    }
    if (arg0->unk_134 == 3 && arg0->unk_164 != 3) {
        func_0017A3D0(arg0);
        arg0->unk_2F0 = 0.0f;
        arg0->unk_30.y += 0.15f;
    }
    arg0->unk_570.x = 0.5f;
    arg0->unk_570.y = 0.0f;
    arg0->unk_570.z = 0.4f;
    arg0->unk_570.w = 1.0f;
    arg0->unk_560.x = -0.5f;
    arg0->unk_560.y = 0.0f;
    arg0->unk_560.z = 0.4f;
    arg0->unk_560.w = 1.0f;
}

/* Calls the function for the state number at +0x2B0 (0 to 9) with the object;
   any other state calls nothing. */
void func_0017BD40(Obj2F8 *arg0)
{
    switch (arg0->unk_2B0) {
    case 0:
        func_00179E20(arg0);
        break;
    case 1:
        func_00179EC0(arg0);
        break;
    case 2:
        func_00179F90(arg0);
        break;
    case 3:
        func_0017A270(arg0);
        break;
    case 4:
        func_0017A400(arg0);
        break;
    case 5:
        func_0017A5E0(arg0);
        break;
    case 6:
        func_0017A670(arg0);
        break;
    case 7:
        func_0017A980(arg0);
        break;
    case 8:
        func_0017AC80(arg0);
        break;
    case 9:
        func_0017B050(arg0);
        break;
    }
}

/* Subtracts the vector pairs +0x570/+0x590 and +0x560/+0x580 into one stack vector (the
   second difference overwrites the first before any use), passes it with 1/16 to
   func_0012E9A0 for +0x590 and +0x580, then copies +0x10 into +0xA0 and +0xB0. */
void func_0017BE20(Obj2F8 *arg0)
{
    Vec v;
    register Vec *a;
    register Vec *b;
    register Vec *out;
    register Vec *e;
    register Vec *c;

    if (arg0->unk_2F4 == 0) {
        arg0->unk_F0->unk_0 = 0;
        arg0->unk_F0->unk_10 = 0;
    }
    a = &arg0->unk_570;
    b = &arg0->unk_590;
    out = &v;
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
    c = &arg0->unk_560;
    e = &arg0->unk_580;
    asm {
        lqc2 vf1, 0(c)
        lqc2 vf2, 0(e)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
    func_0012E9A0(b, out, b, 0.0625f);
    func_0012E9A0(&arg0->unk_580, &v, &arg0->unk_580, 0.0625f);
    arg0->unk_A0 = arg0->unk_10;
    arg0->unk_B0 = arg0->unk_10;
    func_00132780(arg0->unk_D0, &arg0->unk_190, arg0->unk_D4, arg0);
}

/* Clears the word at +0x16C before the object enters state 9. */
void func_0017BEE0(Obj2F8 *arg0)
{
    arg0->unk_16C = 0;
    func_0017AFC0(arg0);
}

/* Per message number: copies the current list entry's quads into the object, or passes a
   vector through func_0012CA60 with the entry, storing the result or its xyz difference
   from the vector at +0x10. */
void func_0017BEF0(Obj2F8 *arg0, s32 arg1)
{
    Elem_006A6730 *entry;
    Quad in0;
    Vec out0;
    Quad in1;
    Vec out1;
    register Vec *dst;
    register Vec *base;
    register Vec *src;

    switch (arg1) {
    case 3:
        arg0->unk_520 = D_006A6730->cursor[D_006A6730->unk_378]->unk_0.q0[3];
        entry = D_006A6730->cursor[D_006A6730->unk_378];
        arg0->unk_530 = entry->unk_0.q0[0];
        arg0->unk_540 = entry->unk_0.q0[1];
        arg0->unk_550 = entry->unk_0.q0[2];
        break;
    case 9:
        func_0012CA60(D_006A6730->cursor[D_006A6730->unk_378]->unk_0.v0, &arg0->unk_590, &arg0->unk_460);
        break;
    case 10:
        func_0012CA60(D_006A6730->cursor[D_006A6730->unk_378]->unk_0.v0, &arg0->unk_580, &arg0->unk_450);
        break;
    case 12:
        in0 = D_00699240;
        func_0012CA60(D_006A6730->cursor[D_006A6730->unk_378]->unk_0.v0, &in0.vec0, &out0);
        src = &out0;
        base = &arg0->unk_10.vec0;
        dst = &arg0->unk_5A0;
        asm {
            lqc2 vf1, 0(src)
            lqc2 vf2, 0(base)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        break;
    case 11:
        in1 = D_00699250;
        func_0012CA60(D_006A6730->cursor[D_006A6730->unk_378]->unk_0.v0, &in1.vec0, &out1);
        src = &out1;
        base = &arg0->unk_10.vec0;
        dst = &arg0->unk_5B0;
        asm {
            lqc2 vf1, 0(src)
            lqc2 vf2, 0(base)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        break;
    }
}

/* When arg1's word at +0x60 equals the object's at +0x58: passes both to func_00132970, and
   with bit 0x2 of arg1's +0x68 copies its values and the xyz difference of its vectors at
   +0xA0 and +0x80 into the object; then sets bit 0x800000 at +0x60 and returns 1. */
s32 func_0017C0A0(Obj2F8 *arg0, Obj_0017C0A0 *arg1)
{
    register Vec *dst;
    register Vec *base;
    register Vec *src;

    if (arg1->unk_60 == arg0->unk_58) {
        func_00132970(arg0->unk_D0, arg0->unk_DC, &arg0->unk_190, arg0->unk_D4, arg0->unk_E4, arg1, &arg1->unk_80.vec0);
        if (arg1->flags & 0x2) {
            arg0->unk_134 = arg1->unk_6C;
            arg0->unk_138 = arg1->unk_70;
            arg0->unk_140 = arg1->unk_80;
            src = &arg1->unk_A0;
            base = &arg1->unk_80.vec0;
            dst = &arg0->unk_150;
            asm {
                lqc2 vf1, 0(src)
                lqc2 vf2, 0(base)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
            if (arg0->unk_164 != 0) {
                f32 value = arg0->unk_138;

                func_0016BED0(0, value, arg0->unk_60, arg0->unk_10C, 2);
            }
            if (arg1->unk_54 != 10 && arg1->unk_54 != 9) {
                arg0->unk_134 = 3;
                arg0->unk_138 = 1.0f;
            }
        }
        arg0->unk_60 |= 0x800000;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00179E20", func_0017C1B0);

s32 func_0017C370(Obj2F8 *arg0)
{
    f32 radius = arg0->unk_4EC;

    if (func_0012E850(&arg0->unk_260) < radius * radius) {
        return 1;
    }
    return 0;
}

// locals: the word at +0x4EC (radius) and its square (radiusSq), against which func_0012E850 of the
// xyz difference of +0x10 and +0x120 is tested; probably a squared distance against a radius
s32 func_0017C3C0(Obj_0017C3C0 *arg0)
{
    Vec diff;
    register Vec *out;
    register u128 *to;
    register u128 *from;
    f32 radius;
    f32 radiusSq;

    from = &arg0->unk_10;
    to = &arg0->unk_120;
    out = &diff;
    asm {
        lqc2 vf1, 0(from)
        lqc2 vf2, 0(to)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
    radius = arg0->unk_4EC;
    radiusSq = radius * radius;
    if (func_0012E850(&diff) > radiusSq) {
        return 1;
    }
    return 0;
}

/* Tests whether the second vector in D_006AF090 lies inside the sphere
   centred at +0x120 with radius +0x4F0. */
s32 func_0017C430(Obj2F8 *arg0)
{
    Vec diff;
    register Vec *out;
    register Quad *centre;
    register Vec *point;
    Vec *base;
    f32 radius;
    f32 radiusSq;

    out = &diff;
    centre = &arg0->unk_120;
    base = D_006AF090;
    point = base + 1;
    asm {
        lqc2 vf1, 0(point)
        lqc2 vf2, 0(centre)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
    radius = arg0->unk_4F0;
    radiusSq = radius * radius;
    if (func_0012E850(&diff) < radiusSq) {
        return 1;
    }
    return 0;
}

s32 func_0017C4A0(Obj2F8 *arg0)
{
    Vec d;
    f32 f;
    f32 f2;
    register Vec *out;
    register Quad *b;
    register Quad *a;

    a = &arg0->unk_10;
    b = &arg0->unk_120;
    out = &d;
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
    f = arg0->unk_4F4;
    f2 = f * f;
    if (func_0012E850(&d) > f2) {
        return 1;
    }
    return 0;
}

}
