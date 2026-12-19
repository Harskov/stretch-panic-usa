#include "common.h"

extern "C" {

typedef struct Obj_00131800 {
    unsigned char unk_00[0x10];
    u8 unk_10;
} Obj_00131800;

typedef struct Obj_00131810 {
    u8 unk_00[0x10];
    u128 unk_10;
    u8 pad_20[0x10];
    u128 *unk_30;
} Obj_00131810;

extern s32 D_0069C330;

extern s32 D_0069C4E0;

extern void __dl__FPv(void *);

typedef struct Obj_001318C0 Obj_001318C0;

struct Obj_001318C0 {
    s32 *unk_00;
    u8 pad_04[0x50];
    s32 unk_54;
    s32 unk_58;
    u8 pad_5C[4];
    s32 unk_60;
    s32 unk_64;
    s32 unk_68;
    /* 0x6C */ Obj_001318C0 *link_6C;
    /* 0x70 */ Obj_001318C0 *link_70;
    /* 0x74 */ Obj_001318C0 *link_74;
    /* 0x78 */ Obj_001318C0 *link_78;
    /* 0x7C */ Obj_001318C0 *link_7C;
    /* 0x80 */ Obj_001318C0 *link_80;
    /* 0x84 */ Obj_001318C0 *link_84;
    /* 0x88 */ Obj_001318C0 *link_88;
};

extern s32 D_0069C4B0;

extern s32 D_006A6C00;

extern Obj_001318C0 *D_006A6C08;

extern Obj_001318C0 *D_006A6C10[];

extern Obj_001318C0 *D_006A6CB0;

class Sub_00131870 {
public:
    virtual ~Sub_00131870();
};

extern "C" void func_00131870(void);

/* A slot of the function-pointer table D_0069C480. Only the member's address is
   taken, so its type is not known. */
void *func_00131800(Obj_00131800 *o) {
    return &o->unk_10;
}

void func_00131810(Obj_00131810 *o) {
    o->unk_10 = *o->unk_30;
}

class Sub_00132240 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
};

struct Obj_00132240 {
    u8 unk_00[4];
    /* 0x04 */ u32 count;
    Sub_00132240 **unk_08;
};

extern "C" void func_00132240(Obj_00132240 *o);

class Sub_001322B0 {
public:
    virtual void m0(int);
    virtual void m1(int);
    virtual void m2(int);
    virtual void m3(int);
};

struct Obj_001322B0 {
    u8 unk_0[4];
    /* 0x04 */ u32 count;
    Sub_001322B0 **unk_8;
};

extern "C" void func_001322B0(Obj_001322B0 *o, s32 arg1);

class Sub_00132330 {
public:
    virtual void m0(s32);
    virtual void m1(s32);
    virtual void m2(s32);
    virtual void m3(s32);
    virtual void m4(s32);
};

struct Obj_00132330 {
    u8 unk_0[4];
    /* 0x04 */ u32 count;
    Sub_00132330 **unk_8;
};

extern "C" void func_00132330(Obj_00132330 *arg0, s32 arg1);

void func_00131820(void) {
    s32 i;
    Obj_001318C0 **p;

    D_006A6C00 = 0;
    p = D_006A6C10;
    D_006A6C08 = 0;
    for (i = 0; i < 0x28; i++) {
        *p = 0;
        p++;
    }
    D_006A6CB0 = 0;
}

void func_00131870(void) {
    while (D_006A6C08 != 0) {
        delete (Sub_00131870 *)D_006A6C08;
    }
}

Obj_001318C0 *func_001318C0(Obj_001318C0 *o, s32 arg1, Obj_001318C0 *arg2) {
    o->unk_00 = &D_0069C4B0;
    o->unk_54 = arg1;
    o->unk_58 = D_006A6C00;
    o->unk_60 = 0;
    o->unk_64 = 0;
    o->unk_68 = 0;
    D_006A6C00 += 1;
    o->link_6C = D_006A6C08;
    o->link_70 = 0;
    D_006A6C08 = o;
    if (o->link_6C != 0) {
        o->link_6C->link_70 = o;
    }
    o->link_74 = D_006A6C10[o->unk_54];
    o->link_78 = 0;
    D_006A6C10[o->unk_54] = o;
    if (o->link_74 != 0) {
        o->link_74->link_78 = o;
    }
    o->link_7C = arg2;
    o->link_80 = 0;
    if (o->link_7C == 0) {
        o->link_84 = D_006A6CB0;
        o->link_88 = 0;
        D_006A6CB0 = o;
    } else {
        o->link_84 = o->link_7C->link_80;
        o->link_88 = 0;
        o->link_7C->link_80 = o;
    }
    if (o->link_84 != 0) {
        o->link_84->link_88 = o;
    }
    return o;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00131800", func_001319D0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00131800", func_00131B30);

/* Clamps the first argument between the second (lower bound) and the third (upper bound).
   The R5900's min.s and max.s have no C spelling, so the two operations are written as FPU asm. */
f32 func_00132220(register f32 arg0, register f32 arg1, register f32 arg2)
{
    asm {
        min.s arg2, arg0, arg2
        nop
        max.s arg2, arg1, arg2
    }
    return arg2;
}

void func_00132240(Obj_00132240 *o)
{
    u32 i;

    for (i = 0; i < o->count; i++) {
        o->unk_08[i]->m2();
    }
}

void func_001322B0(Obj_001322B0 *o, s32 arg1)
{
    u32 i;

    for (i = 0; i < o->count; i++) {
        o->unk_8[i]->m3(arg1);
    }
}

void func_00132330(Obj_00132330 *arg0, s32 arg1)
{
    u32 i;

    for (i = 0; i < arg0->count; i++) {
        arg0->unk_8[i]->m4(arg1);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00131800", func_001323B0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00131800", func_00132440);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00131800", func_001324F0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00131800", func_00132580);

s32 **func_00132630(s32 **arg0, s16 arg1)
{
    if (arg0 != 0) {
        *arg0 = &D_0069C4E0;
        if (arg0 != 0) {
            *arg0 = &D_0069C330;
        }
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

}
