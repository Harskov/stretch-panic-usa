#include "common.h"

#include "game_01/objC0.h"
#include "game_00/unit_0012DF10.h"

extern "C" {

typedef struct Obj {
    unsigned char unk_00[0x30];
    Vec unk_30;
    unsigned char unk_40[0x20];
    u32 unk_60;
    /* 0x64 */ u32 flags;
    unsigned char unk_68[0x28];
    s32 unk_90;
    s32 unk_94;
    unsigned char unk_98[0x4];
    s32 unk_9C;
    float unk_A0;
    float unk_A4;
    float unk_A8;
    float unk_AC;
    u8 unk_B0;
} Obj;

extern void func_001683F0(void *arg0, ObjC0 *arg1);

class Sub_00168470 {
public:
    virtual void unk_08();
    virtual void unk_0C();
    virtual void unk_10();
    virtual void unk_14();
    virtual void unk_18();
    virtual s32 unk_1C(Vec *a, Vec *b, Vec *out);
};

typedef struct Obj_00168470 {
    u8 unk_00[0x10];
    Vec unk_10;
    u8 unk_20[0x10];
    Vec unk_30;
    u8 unk_40[0x70];
    u8 unk_B0;
    u8 unk_B1[0xF];
    Quad unk_C0;
} Obj_00168470;

void func_00168470(Obj_00168470 *o, ObjC0 *arg1);

typedef struct Obj_00168DE0 {
    unsigned char unk_00[0xE0];
    u32 unk_E0;
    void *unk_E4;
    void *unk_E8;
} Obj_00168DE0;

extern void __dla__FPv(void *p);

void func_00168BF0(Obj *o);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00167ED0", func_00167ED0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00167ED0", func_00168080);

void func_00168360(void *arg0, ObjC0 *arg1)
{
    switch (arg1->unk_C0) {
    case 2:
        func_001683F0(arg0, arg1);
        break;
    }
}

s32 func_001683A0(Obj_00168470 *arg0, ObjC0 *o)
{
    switch (o->unk_C0) {
    case 6:
        func_00168470(arg0, o);
        break;
    }
    return 0;
}

void func_001683E0(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00167ED0", func_001683F0);

extern "C" {
void func_00168470(Obj_00168470 *o, ObjC0 *arg1);
}

/* Asks the object at arg1's first word for a vector against o's two vectors; when it
   answers, both are adjusted by it and the answer is kept at +0xC0 with the byte at
   +0xB0 set. What the vectors stand for is not yet evidenced. */
void func_00168470(Obj_00168470 *o, ObjC0 *arg1)
{
    Quad v;

    if (arg1->unk_00->unk_1C(&o->unk_10, &o->unk_30, &v.vec0)) {
        f32 len = func_0012E820(&o->unk_30);
        func_0012E9A0(&o->unk_10, &v.vec0, &o->unk_10, len - func_0012E970(&o->unk_10, &v.vec0));
        func_0012E9E0(&o->unk_30, &v.vec0, &o->unk_30, 1.25f * func_0012E950(&o->unk_30, &v.vec0));
        o->unk_B0 = 1;
        o->unk_C0 = v;
    }
}

/* Steps the same countdown as func_00168630 while unk_9C trails unk_94; once the byte
   at +0xB0 is raised, resets the step to 1/16 and scales the vector at +0x30 by 1/4. */
void func_00168530(Obj *o) {
    float a;
    float b;

    o->unk_A8 += o->unk_AC;
    if (o->unk_94 > o->unk_9C) {
        if (o->flags & 4) {
            o->flags &= ~4;
        }
        b = o->unk_A4;
        a = o->unk_A0;
        o->unk_A0 = a - b;
        if (a - b <= 0.0f) {
            o->unk_60 |= 0x10000;
            return;
        }
    }
    if (o->unk_B0 != 0) {
        o->unk_B0 = 0;
        if (o->flags & 4) {
            o->flags &= ~4;
        }
        o->unk_90 = 1;
        func_00168BF0(o);
        o->unk_AC = 0.0625f;
        {
            register Vec *v = &o->unk_30;
            register f32 s = 0.25f;

            asm {
                mfc1 v0, s
                lqc2 vf1, 0(v)
                qmtc2.ni v0, vf2
                vmulx.xyz vf1, vf1, vf2x
                sqc2 vf1, 0(v)
            }
        }
    }
}

void func_00168630(Obj *o) {
    float a;
    float b;

    o->unk_A8 += o->unk_AC;
    b = o->unk_A4;
    a = o->unk_A0;
    o->unk_A0 = a - b;
    if (a - b <= 0.0f) {
        o->unk_60 |= 0x10000;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00167ED0", func_00168680);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00167ED0", func_001688F0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00167ED0", func_00168BF0);

void func_00168DE0(Obj_00168DE0 *o) {
    if (o->unk_E0 != 0) {
        __dla__FPv(o->unk_E4);
        __dla__FPv(o->unk_E8);
    }
}

void func_00168E20(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00167ED0", func_00168E30);

}
