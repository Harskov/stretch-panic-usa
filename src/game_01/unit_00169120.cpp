#include "common.h"
#include "game_00/unit_0012DF10.h"
#include "vec.h"
#include "game_01/obj_006A6B80.h"

extern "C" {

typedef struct Obj_00169120 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ Vec unk_30;
    /* 0x40 */ Vec unk_40;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0xC];
    /* 0x60 */ s32 flags;
    /* 0x64 */ u8 pad_64[0x2C];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[4];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ s32 counter_A0;
    /* 0xA4 */ u32 counter_A4;
    /* 0xA8 */ u8 pad_A8[8];
    /* 0xB0 */ Vec unk_B0;
    /* 0xC0 */ Vec unk_C0;
} Obj_00169120;

typedef struct Obj_001695A0 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ Vec unk_30;
    /* 0x40 */ u8 pad_40[0x60];
    /* 0xA0 */ s32 counter;
    /* 0xA4 */ u8 pad_A4[0xC];
    /* 0xB0 */ Vec unk_B0;
    /* 0xC0 */ Vec unk_C0;
} Obj_001695A0;

class Sub_001695A0 {
public:
    virtual void unk_8(void);
    virtual void unk_C(void);
    virtual void unk_10(void);
    virtual void unk_14(void);
    virtual void unk_18(void);
    virtual s32 unk_1C(Vec *, Vec *, Vec *);
};

extern "C" {
extern Quad D_00601A30;
bool func_00169120(Obj_00169120 *o);
}

/* Probably a per-frame step: adds the vectors at 0x30, 0x10 and 0x20 in a chain,
   rescales 0xC0 into 0xB0 while 0x30 is not near zero, and counts 0x98 down once
   0xA0 is set; returns false once bit 0x10000 of 0x60 is set. */
bool func_00169120(Obj_00169120 *o)
{
    Quad q = D_00601A30;
    bool r;

    func_0012E9A0(&q.vec0, &D_006A6B80->m11(&o->unk_10)->vec0, &q.vec0, o->unk_50);
    inline_0015A4A0(&o->unk_30, &q.vec0);
    inline_0015A4A0(&o->unk_10, &o->unk_30);
    inline_0015A4A0(&o->unk_20, &o->unk_40);
    /* 2^-18: the length below which the vector at 0x30 is left alone */
    if (func_0012E850(&o->unk_30) > 3.8146973e-6f) {
        func_0012E8E0(&o->unk_30, &o->unk_C0);
        inline_00156B40_4(&o->unk_B0, &o->unk_C0, 1.5f * o->unk_90);
    }
    if (o->counter_A0 != 0) {
        o->unk_98 -= o->unk_9C;
        if (o->unk_98 < 0.0f) {
            o->flags |= 0x10000;
        }
    } else if (o->counter_A4 >= 60) {
        o->counter_A0++;
    }
    o->counter_A4++;
    if (o->flags & 0x10000) {
        r = false;
    } else {
        r = true;
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00169120", func_001692B0);

void func_00169590(void) {
}

extern "C" {
int func_001695A0(Obj_001695A0 *arg0, Sub_001695A0 **arg1);
}

int func_001695A0(Obj_001695A0 *arg0, Sub_001695A0 **arg1) {
    Vec v;
    Vec w;

    func_0012E9E0(&arg0->unk_10, &arg0->unk_B0, &v, 0.5f);
    v.w = 1.0f;
    if ((*arg1)->unk_1C(&v, &arg0->unk_B0, &w) != 0) {
        f32 b;
        f32 a;

        a = func_0012E820(&arg0->unk_B0);
        b = -func_0012E970(&w, &v);
        func_0012E9E0(&arg0->unk_10, &arg0->unk_C0, &arg0->unk_10,
                      (0.001953125f + a) - b / func_0012E950(&w, &arg0->unk_C0));
        func_0012E9E0(&arg0->unk_30, &w, &arg0->unk_30, 2.0f * func_0012E950(&arg0->unk_30, &w));
        arg0->counter++;
    }
    return 0;
}

void func_001696B0(void) {
}

void func_001696C0(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00169120", func_001696D0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00169120", func_00169870);

}
