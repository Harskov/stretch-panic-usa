#include "common.h"
#include "obj_006A6730.h"
#include "vec.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/obj_006A6B80.h"

extern "C" {

typedef struct Ent {
    /* 0x00 */ unsigned char unk_0;
    unsigned char pad_01[0xF];
    /* 0x10 */ Vec unk_10;
    unsigned char pad_20[4];
    /* 0x24 */ f32 unk_24;
    unsigned char pad_28[8];
} Ent;

typedef struct Obj {
    unsigned char unk_00[0x50];
    int count;
    unsigned char pad_54[4];
    /* 0x58 */ f32 unk_58;
    unsigned char pad_5C[0xC];
    /* 0x68 */ Ent *unk_68;
} Obj;

extern s32 D_0069CB50;

void func_00172E80(...);

void __dl__FPv(void *);

Ent *func_00164E80(Obj *o);

void func_00164930(Obj *o, Ent *e);

typedef struct Obj_00164690 {
    /* 0x00 */ s32 *unk_0;
    unsigned char unk_04[0x64];
    /* 0x68 */ void *unk_68;
} Obj_00164690;

extern s32 D_0069CB80;

void __dla__FPv(void *);

typedef struct Obj_00165090 {
    /* 0x00 */ s32 *unk_0;
    unsigned char unk_04[0x80];
    /* 0x84 */ void *unk_84;
} Obj_00165090;

extern s32 D_0069CBB0;

typedef struct Obj_00164200 {
    unsigned char unk_00[0x10];
    /* 0x10 */ Vec unk_10;
    unsigned char unk_20[0x38];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    unsigned char unk_64[0x4];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
} Obj_00164200;

extern Vec D_006B3890;

extern Vec D_006B38A0;

typedef struct Obj_00164100 {
    u8 pad_0[0x10];
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Vec unk_20;
    u8 pad_30[0x20];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 counter;
    u8 pad_58[0x8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    u8 pad_68[0x4];
    /* 0x6C */ f32 unk_6C;
} Obj_00164100;

extern "C" Quad D_005C1360;

extern "C" f32 func_0016B6B0(f32 arg0, f32 arg1);

extern "C" s32 func_00164100(Obj_00164100 *o);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00164040", func_00164040);

s32 func_00164100(Obj_00164100 *o)
{
    Quad q;
    Quad r;

    q = D_005C1360;
    r = *D_006A6B80->m11(&o->unk_10.vec0);
    func_0012E9A0(&q.vec0, &r.vec0, &q.vec0, o->unk_50);
    func_0012E9E0(&q.vec0, &o->unk_20, &q.vec0, 0.0625f);
    inline_0015A4A0(&o->unk_20, &q.vec0);
    inline_0015A4A0(&o->unk_10.vec0, &o->unk_20);
    o->unk_60 += o->unk_64;
    o->unk_6C = func_0016B6B0(0.8f, 1.4f);
    if (o->counter <= 0) {
        return 0;
    }
    o->counter--;
    return 1;
}

/* Probably a quad: four corners around o->unk_10, each offset by the two scaled
   vectors with the signs (+,+), (+,-), (-,+), (-,-), each sent with func_00125350. */
void func_00164200(Obj_00164200 *o) {
    Vec ofs0;
    Vec ofs1;

    inline_00156B40_4(&ofs0, &D_006B3890, o->unk_68 * o->unk_6C);
    inline_00156B40_4(&ofs1, &D_006B38A0, o->unk_68 * o->unk_6C);

    func_001250F0(D_006A6730, 4);
    inline_00156B40_3(D_006A6730, 0.5f, 0.5f, 0.5f, o->unk_60);

    inline_00156B40(D_006A6730, 0.25f * o->unk_5C, 1.0f - 0.25f * o->unk_58 - 0.25f);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (ofs0.x + ofs1.x), o->unk_10.y + (ofs0.y + ofs1.y),
                      o->unk_10.z + (ofs0.z + ofs1.z));

    inline_00156B40(D_006A6730, 0.25f * o->unk_5C, 1.0f - 0.25f * o->unk_58);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (ofs0.x - ofs1.x), o->unk_10.y + (ofs0.y - ofs1.y),
                      o->unk_10.z + (ofs0.z - ofs1.z));

    inline_00156B40(D_006A6730, 0.25f + 0.25f * o->unk_5C, 1.0f - 0.25f * o->unk_58 - 0.25f);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (-ofs0.x + ofs1.x), o->unk_10.y + (-ofs0.y + ofs1.y),
                      o->unk_10.z + (-ofs0.z + ofs1.z));

    inline_00156B40(D_006A6730, 0.25f + 0.25f * o->unk_5C, 1.0f - 0.25f * o->unk_58);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (-ofs0.x - ofs1.x), o->unk_10.y + (-ofs0.y - ofs1.y),
                      o->unk_10.z + (-ofs0.z - ofs1.z));

    func_00125260(D_006A6730);
}

s32 **func_00164520(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069CB50;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00164040", func_00164580);

Obj_00164690 *func_00164690(Obj_00164690 *self, s16 flags) {
    if (self != 0) {
        self->unk_0 = &D_0069CB80;
        __dla__FPv(self->unk_68);
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00164040", func_00164700);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00164040", func_001647D0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00164040", func_00164930);

/* Shrinks the vector by five percent and frees the slot below length 0.05.
   The upper limit uses the PS2 min.s instruction, which a C comparison cannot express. */
void func_00164A80(Obj *o, Ent *e)
{
    register f32 value;
    register f32 limit;
    f32 scale;

    e->unk_24 += o->unk_58;
    value = e->unk_24;
    limit = 1.0f;
    asm {
        min.s value, limit, value
    }
    e->unk_24 = value;
    scale = 0.95f;
    inline_00156B40_4(&e->unk_10, &e->unk_10, scale);
    if (func_0012E820(&e->unk_10) < 0.05f) {
        e->unk_0 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00164040", func_00164B10);

Ent *func_00164E80(Obj *o) {
    int i;

    for (i = 0; i < o->count; i++) {
        if (o->unk_68[i].unk_0 == 0) {
            return &o->unk_68[i];
        }
    }
    return 0;
}

void func_00164EE0(Obj *o) {
    Ent *e = func_00164E80(o);

    if (e != 0) {
        func_00164930(o, e);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00164040", func_00164F20);

Obj_00165090 *func_00165090(Obj_00165090 *self, s16 flags) {
    if (self != 0) {
        self->unk_0 = &D_0069CBB0;
        __dla__FPv(self->unk_84);
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

}
