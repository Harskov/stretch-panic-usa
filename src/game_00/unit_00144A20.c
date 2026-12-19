#include "common.h"
#include "obj_006A6730.h"
#include "types.h"

typedef struct M128 {
    /* 0x00 */ __int128 unk_0[8];
} M128;

typedef struct Obj30 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
} Obj30;

extern s32 D_0069C7B0;

void func_00172E80();

void __dl__FPv(void *);

typedef struct Obj_00145790 {
    /* 0x00 */ s32 *unk_0;
    unsigned char unk_4[0x8C];
    /* 0x90 */ M128 unk_90;
    /* 0x110 */ Obj30 unk_110;
    unsigned char unk_140[0xC];
    /* 0x14C */ unsigned char unk_14C;
    unsigned char unk_14D[3];
    /* 0x150 */ unsigned char unk_150[4];
} Obj_00145790;

extern s32 D_0069C8B0;

void func_0013BC80();

void func_001319D0();

extern s32 D_006A6D18;

void func_0012D430();

void func_0012D450(Vec *, f32, f32, f32);

void func_0013BD20();

void func_0013BFB0();

typedef struct Obj_00145A40 {
    unsigned char unk_00[0x80];
    /* 0x80 */ Obj30 unk_80;
} Obj_00145A40;

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_00144A20);

s32 **func_00144C20(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C7B0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_00144C80);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_00144E00);

void func_00144FA0(void) {
    func_00125260(D_006A6730);
    func_00127BA0(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_00144FD0);

void func_00145140(void) {
}

void func_00145150(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_00145160);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_001454D0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_001455F0);

Obj_00145790 *func_00145790(Obj_00145790 *self, s16 flags) {
    if (self != 0) {
        self->unk_0 = &D_0069C8B0;
        func_0013BC80(self->unk_150, -1);
        func_001319D0(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00144A20", func_00145800);

void func_001459B0(Obj_00145790 *o) {
    Vec m[5];

    func_0012D430(m);
    func_0012D450(m, o->unk_110.unk_0.vec0.x, o->unk_110.unk_0.vec0.y, o->unk_110.unk_0.vec0.z);
    func_0013BD20(o->unk_150, m);
    func_0013BFB0(D_006A6D18, o->unk_150);
}

void func_00145A10(Obj_00145790 *o, M128 *dst) {
    *dst = o->unk_90;
    o->unk_14C = 0;
}

/* Takes the three quads arg1 holds at 0x80 and sets the byte that func_00145A10 clears. */
void func_00145A40(Obj_00145790 *o, Obj_00145A40 *arg1) {
    o->unk_110 = arg1->unk_80;
    o->unk_14C = 1;
}

void func_00145A70(void) {
}

int func_00145A80(void) {
    return 0;
}
