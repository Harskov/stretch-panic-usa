#include "common.h"
#include "game_00/unit_0013BD60.h"
#include "game_01/obj_006A6B88.h"
#include "obj_006A6730.h"
#include "types.h"
#include "vec.h"

extern "C" {

typedef struct Obj_0017DF40 {
    s32 *unk_0;
    u8 unk_4[0x12C];
    s32 unk_130;
} Obj_0017DF40;

extern s32 D_0069D450;

void func_00172DA0(Obj_0017DF40 *, s32, s32);

void func_0013BB20(s32 *, s32);

void func_0017DFC0(Obj_0017DF40 *, s32, f32);

extern s32 D_0069D4B0;

void func_00172E80(void *arg0, s32 arg1);

void __dl__FPv(void *);

typedef struct Elem_0017DBF0 {
    u8 pad_0[0x4];
    /* 0x04 */ f32 unk_4;
    u8 pad_8[0xC];
    /* 0x14 */ f32 unk_14;
    u8 pad_18[0x8];
} Elem_0017DBF0;

typedef struct Obj_0017DBF0 {
    u8 pad_0[0x54];
    /* 0x0054 */ f32 unk_54;
    /* 0x0058 */ s32 counter;
    /* 0x005C */ s32 unk_5C;
    /* 0x0060 */ Elem_0017DBF0 unk_60[0x400];
    /* 0x8060 */ Quad unk_8060;
    u8 pad_8070[0xC];
    /* 0x807C */ f32 unk_807C;
} Obj_0017DBF0;

void func_0017DE30(Obj_0017DBF0 *, Elem_0017DBF0 *);

void func_0013E050(s32);

typedef struct Obj_0017E890 {
    u8 unk_0[0x10];
    /* 0x10 */ Vec unk_10;
    u8 unk_20[0x40];
    /* 0x60 */ f32 unk_60;
} Obj_0017E890;

extern Vec D_006B3890;

extern Vec D_006B38A0;

class Sub_0017E640 {
public:
    virtual ~Sub_0017E640();
};

struct Obj_0017E640 {
    s32 *unk_0;
    u8 unk_4[0x4C];
    Sub_0017E640 *unk_50;
};

typedef struct Obj_00121C10 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ f32 unk_8;
} Obj_00121C10;

typedef struct Obj_0017E270 {
    u8 pad_0[0x50];
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    u8 pad_58[0x4];
    /* 0x05C */ f32 unk_5C;
    u8 pad_60[0x20];
    /* 0x080 */ Elem_006A6730 unk_80;
    u8 pad_D0[0x60];
    /* 0x130 */ s32 unk_130;
} Obj_0017E270;


extern "C" Obj_00121C10 *func_00121C10(s32 arg0);

extern "C" void func_0013BD20(s32 *arg0, Elem_006A6730 *arg1);

extern "C" void func_0013BFB0(Obj_006A6D18 *arg0, s32 *arg1);

extern "C" void func_0017E270(Obj_0017E270 *arg0);

/* Subtracts 4.0 from each of the 0x400 entries (from unk_4 or unk_14, by bit 0x1 of counter),
   then counts counter down; once it runs out, unk_807C falls by 1/128 a call and at zero func_0013E050 is
   called and 0 returned. Probably a per-frame update; 1 means keep going. */
s32 func_0017DBF0(Obj_0017DBF0 *arg0)
{
    Elem_0017DBF0 *e;
    s32 i;
    f32 f;

    arg0->unk_8060 = D_006A6B88->unk_140;
    e = arg0->unk_60;
    if (!(arg0->counter & 1)) {
        for (i = 0; i != 0x400; i++) {
            if (e->unk_4 <= arg0->unk_54) {
                func_0017DE30(arg0, e);
            }
            e->unk_4 -= 4.0f;
            e++;
        }
    } else {
        for (i = 0; i != 0x400; i++) {
            e->unk_14 -= 4.0f;
            e++;
        }
    }

    arg0->counter--;
    if (arg0->counter <= 0) {
        f = arg0->unk_807C - 0.0078125f;
        arg0->unk_807C = f;
        if (f <= 0.0f) {
            func_0013E050(arg0->unk_5C);
            return 0;
        }
    }
    return 1;
}

class Sub_0017E200 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
};

struct Obj_0017E200 {
    u8 pad_0[0x50];
    Sub_0017E200 *unk_50;
    s32 unk_54;
    f32 unk_58;
    f32 unk_5C;
    f32 unk_60;
};

extern "C" void func_00121B10(s32, f32);

extern "C" s32 func_0017E200(Obj_0017E200 *arg0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017DD30);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017DE30);

Obj_0017DF40 *func_0017DF40(Obj_0017DF40 *arg0, s32 arg1, f32 arg2)
{
    // !FAKE: the reference keeps the object pointer in a stack slot and reloads it before every use; a volatile local forces that
    Obj_0017DF40 *volatile self = arg0;

    func_00172DA0(self, 0x5D, 0);
    self->unk_0 = &D_0069D450;
    func_0013BB20(&self->unk_130, 1);
    func_0017DFC0(self, arg1, arg2);
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017DFC0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017E150);

// steps the object's +0x5C value by its +0x60 step and reports whether it is still above zero
s32 func_0017E200(Obj_0017E200 *arg0)
{
    s32 result;

    arg0->unk_50->m2();
    func_00121B10(arg0->unk_54, arg0->unk_58);
    result = 1;
    arg0->unk_5C += arg0->unk_60;
    if (arg0->unk_5C <= 0.0f) {
        result = 0;
    }
    return result;
}

// pushes the block at +0x80 onto the selected stack, calls func_00127040 with the three
// values func_00121C10 returns for +0x54, then pops the stack
void func_0017E270(Obj_0017E270 *arg0)
{
    f32 value = arg0->unk_5C;
    Obj_00121C10 *result;

    func_00127840(D_006A6730, 0, 1, 2, 1, value);
    func_0013BD20(&arg0->unk_130, &arg0->unk_80);
    func_0013BFB0(D_006A6D18, &arg0->unk_130);
    inline_0013E530(D_006A6730, &arg0->unk_80);
    result = func_00121C10(arg0->unk_54);
    func_00127040(D_006A6730, arg0->unk_50, result->unk_0, result->unk_4, 0, result->unk_8);
    inline_0013E530_2(D_006A6730);
}

// probably a mode switch on the global object: two calls with 0 and 5, bit 0x400 set,
// then bits 0x900 cleared, then the closing call
void func_0017E3A0(void)
{
    func_00127930(D_006A6730, 0);
    func_00127930(D_006A6730, 5);
    inline_00178990(D_006A6730, D_006A6730->flags_360 | 0x400);
    inline_00178990(D_006A6730, D_006A6730->flags_360 & ~0x900);
    func_001277C0(D_006A6730, 1);
}

void func_0017E4F0(void) {
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017E520);

extern "C" {
extern s32 D_0069D480;
void func_00172E80(void *, int);
void __dl__FPv(void *);
Obj_0017E640 *func_0017E640(Obj_0017E640 *self, s16 flags);
}

Obj_0017E640 *func_0017E640(Obj_0017E640 *self, s16 flags)
{
    if (self != 0) {
        self->unk_0 = &D_0069D480;
        delete self->unk_50;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017E6C0);

/* Sends two points: the position at +0x10 plus, then minus, the sum of the two global
   vectors, each scaled by half of +0x60. */
void func_0017E890(Obj_0017E890 *arg0)
{
    Vec scaled0;
    Vec scaled1;

    inline_00156B40_4(&scaled0, &D_006B3890, 0.5f * arg0->unk_60);
    inline_00156B40_4(&scaled1, &D_006B38A0, 0.5f * arg0->unk_60);

    func_001250F0(D_006A6730, 6);
    inline_00156B40_3(D_006A6730, 0.5f, 0.5f, 0.5f, 0.8f);

    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730, arg0->unk_10.x + (scaled0.x + scaled1.x),
                      arg0->unk_10.y + (scaled0.y + scaled1.y),
                      arg0->unk_10.z + (scaled0.z + scaled1.z));

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730, arg0->unk_10.x + (-scaled0.x - scaled1.x),
                      arg0->unk_10.y + (-scaled0.y - scaled1.y),
                      arg0->unk_10.z + (-scaled0.z - scaled1.z));

    func_00125260(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017EA30);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017EB50);

s32 **func_0017EC20(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D4B0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017EC80);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017DBF0", func_0017ED50);

}
