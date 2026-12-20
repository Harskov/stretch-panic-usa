#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "game_01/pool70.h"
#include "game_01/unit_00157CC0.h"
#include "vec.h"
#include "game_00/unit_0013DE70.h"
#include "game_00/unit_0013BD60.h"

extern "C" {

typedef struct Obj {
    unsigned char unk_00[0x54];
    int count;
} Obj;

extern void func_00158130(Obj270 *p, s32 i);

extern s32 D_0069C9A0;

void func_00172E80(void *arg0, s32 arg1);

void __dl__FPv(void *);

typedef struct Obj_00158690 {
    unsigned char unk_0[0x50];
    int unk_50;
} Obj_00158690;

extern int D_006A6D18;

void func_0013BD20(...);

void func_0013BFB0(...);

typedef struct Elem_001584D0 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} Elem_001584D0;

typedef struct Obj70 {
    u8 unk_0[0x60];
    /* 0x60 */ Elem_001584D0 *unk_60;
    u8 unk_64[0xC];
} Obj70;

typedef struct Obj_001584D0 {
    /* 0x00 */ s32 *unk_0;
    u8 unk_4[0xC];
    /* 0x10 */ Quad unk_10;
    u8 unk_20[0x30];
    /* 0x50 */ Obj70 *unk_50;
    /* 0x54 */ s32 unk_54;
} Obj_001584D0;

void * __nw__FUi(u32);

void func_0013BB20(s32 *, s32);

void func_00172DA0(...);

extern s32 D_0069C9D0;

typedef struct Src10 {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    s32 unk_C;
} Src10;

typedef struct Obj_00157CC0 {
    /* 0x00 */ s32 *unk_0;
    unsigned char unk_04[0x4C];
    /* 0x50 */ unsigned char unk_50;
    unsigned char unk_51[3];
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 counter;
    unsigned char unk_68[8];
    /* 0x70 */ Slot40 unk_70[8];
} Obj_00157CC0;

void func_00157EA0(Obj_00157CC0 *self);

void func_001580D0(Obj270 *p, int i);

class Sub_001585F0 {
public:
    virtual ~Sub_001585F0();
};

typedef struct Obj_001585F0 {
    /* 0x00 */ s32 *unk_0;
    u8 unk_4[0x4C];
    /* 0x50 */ Sub_001585F0 *unk_50;
} Obj_001585F0;

extern "C" Obj_001585F0 *func_001585F0(Obj_001585F0 *self, s16 flags);

f32 cosf(f32);

f32 sinf(f32);


Obj_00157CC0 *func_00157CC0(Obj_00157CC0 *self, Src10 *src)
{
    s32 i;

    func_00172DA0(self, 0x30, 0);
    self->unk_0 = &D_0069C9A0;
    self->unk_50 = 0;
    self->unk_54 = src->unk_0;
    self->unk_58 = src->unk_4;
    self->unk_5C = src->unk_8;
    self->unk_60 = src->unk_C;
    self->counter = 0;
    for (i = 0; i < 8; i++) {
        self->unk_70[i].unk_0 = 0;
    }
    return self;
}

/* Steps every in-use slot once; when the count at +0x64 reaches the limit at +0x60,
   func_00157EA0 runs first and the count restarts. Obj_00157CC0 and Obj270 are two views
   of the slot array's owner, and the call passes the one the callee is declared with. */
s32 func_00157D60(Obj_00157CC0 *self)
{
    s32 i;

    if (self->counter >= self->unk_60) {
        func_00157EA0(self);
        self->counter = 0;
    }
    for (i = 0; i < 8; i++) {
        if (self->unk_70[i].unk_0 != 0) {
            func_001580D0((Obj270 *)self, i);
        }
    }
    self->counter++;
    return 1;
}

void func_00157DF0(Obj270 *p)
{
    s32 i;

    if (p->unk_50 != 0) {
        for (i = 0; i < 8; i++) {
            if (p->unk_70[i].unk_0 != 0) {
                func_00158130(p, i);
            }
        }
    }
}

int func_00157E60(Obj270 *p) {
    int i;

    for (i = 0; i < 8; i++) {
        if (p->unk_70[i].unk_0 == 0) {
            return i;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00157CC0", func_00157EA0);

void func_001580D0(Obj270 *p, int i) {
    p->unk_70[i].unk_20 += p->unk_70[i].unk_24;
    p->unk_70[i].unk_28 += p->unk_70[i].unk_2C;
    p->unk_70[i].unk_30 += p->unk_70[i].unk_34;
    if (p->unk_70[i].unk_30 < 0.0f) {
        p->unk_70[i].unk_0 = 0;
    }
}

/* Emits a square of four corners around slot i, whose centre is the owner's position at +0x10
   plus the slot's vector at +0x10. The square's two half-sides are turned by the slot's angle at
   +0x28, put through the matrix at cursor[1] of D_006A6730 and scaled by +0x20 times +0x54. */
void func_00158130(Obj270 *p, s32 i)
{
    Vec axis0;
    Vec axis1;
    Vec centre;

    inline_00157920(&axis0, cosf(p->unk_70[i].unk_28), sinf(p->unk_70[i].unk_28), 0.0f, 0.0f);
    inline_00157920(&axis1, -axis0.y, axis0.x, 0.0f, 0.0f);
    func_0012C950(D_006A6730->cursor[1]->unk_0.v0, &axis0);
    func_0012C950(D_006A6730->cursor[1]->unk_0.v0, &axis1);
    inline_00156B40_4(&axis0, &axis0, p->unk_70[i].unk_20 * p->unk_54);
    inline_00156B40_4(&axis1, &axis1, p->unk_70[i].unk_20 * p->unk_54);
    inline_00157920_2(&centre, &p->unk_10, &p->unk_70[i].unk_10);

    func_001250F0(D_006A6730, 4);

    inline_00156B40_3(D_006A6730, 0.6f, 0.5f, 0.5f, p->unk_70[i].unk_30 * p->unk_58);

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (-axis0.x - axis1.x),
                      centre.y + (-axis0.y - axis1.y),
                      centre.z + (-axis0.z - axis1.z));

    inline_00156B40(D_006A6730, 1.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (-axis0.x + axis1.x),
                      centre.y + (-axis0.y + axis1.y),
                      centre.z + (-axis0.z + axis1.z));

    inline_00156B40(D_006A6730, 0.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (axis0.x - axis1.x),
                      centre.y + (axis0.y - axis1.y),
                      centre.z + (axis0.z - axis1.z));

    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (axis0.x + axis1.x),
                      centre.y + (axis0.y + axis1.y),
                      centre.z + (axis0.z + axis1.z));

    func_00125260(D_006A6730);
}

s32 **func_00158470(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C9A0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* Probably a constructor: the base set-up, the vtable at +0x0 (the destructor
   func_00158470 stores its sibling table), then a 0x70-byte part built and filled
   from the description at arg1. 12.566371f is 4*pi, times the square of a radius. */
// !FAKE: the reference keeps this in a stack slot and reloads it on every use, as a C++ constructor's this would be; volatile is the C spelling that reproduces the reloads
Obj_001584D0 *func_001584D0(Obj_001584D0 *volatile self, Sub_001584D0 *desc)
{
    Obj70 *part;
    Obj70 *owned;

    func_00172DA0(self, 0x38, 0);
    self->unk_0 = &D_0069C9D0;
    self->unk_10 = desc->unk_0;
    if ((part = (Obj70 *)__nw__FUi(0x70)) != 0) {
        func_0013BB20((s32 *)part, 1);
    }
    self->unk_50 = part;
    self->unk_50->unk_60->unk_10 = 12.566371f * (desc->unk_10 * desc->unk_10);
    self->unk_50->unk_60->unk_18 = desc->unk_14;
    self->unk_50->unk_60->unk_14 = desc->unk_18;
    owned = self->unk_50;
    owned->unk_60->unk_0 = func_0013DF50(owned->unk_60->unk_0, D_006A6D10[desc->unk_1C], desc->unk_20,
                                         owned->unk_60->unk_4, owned->unk_60->unk_C, owned->unk_60->unk_8);
    self->unk_54 = desc->unk_24;
    return self;
}

/* Probably a destructor: restores the vtable, destroys the owned part through its
   virtual slot, runs the base clean-up and frees the object when the flag is positive. */
Obj_001585F0 *func_001585F0(Obj_001585F0 *self, s16 flags)
{
    if (self != 0) {
        self->unk_0 = &D_0069C9D0;
        delete self->unk_50;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

int func_00158670(Obj *o) {
    return o->count-- > 0;
}

void func_00158690(Obj_00158690 *arg0) {
    func_0013BD20(arg0->unk_50, D_006A6730->cursor[D_006A6730->unk_378]);
    func_0013BFB0(D_006A6D18, arg0->unk_50);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00157CC0", func_001586E0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00157CC0", func_00158B70);

}
