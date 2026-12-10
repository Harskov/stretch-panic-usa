#include "common.h"

#include "game_00/obj_0012FB30.h"

extern "C" {

typedef struct Sub_00130600 {
    /* 0x00 */ Sub_0012FF90 *unk_0;
    /* 0x04 */ Sub_0012FB30 *unk_4;
} Sub_00130600;

typedef struct Obj_00130600 {
    u8 unk_0[8];
    /* 0x08 */ Sub_00130600 *unk_8;
} Obj_00130600;

typedef struct Elem_00130230 {
    /* 0x00 */ Vec unk_0;
    u8 pad_10[0x30];
} Elem_00130230;

typedef struct Sub_00130230 {
    /* 0x00 */ s32 count;
    /* 0x04 */ Elem_00130230 *unk_4;
} Sub_00130230;

typedef struct Obj_00130230 {
    u8 pad_0[8];
    /* 0x08 */ Sub_00130230 *unk_8;
} Obj_00130230;

typedef struct Obj_0012FF90 {
    u8 unk_0[8];
    Sub_0012FF90 *unk_8;
} Obj_0012FF90;

class Obj_001301B0 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

typedef void (*Handler_001301B0)(Sub_0012FF90 *, s32, s32, s32);

extern Handler_001301B0 D_001A0AE0[];

extern "C" void func_001301B0(Obj_0012FF90 *arg0, Obj_001301B0 *arg1, s32 arg2, s32 arg3);

class Obj_00130150 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

extern void (*D_001A0AD0[])(Sub_0012FF90 *, s32);

extern "C" void func_00130150(Obj_0012FF90 *arg0, Obj_00130150 *arg1);

class Obj_00130580 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

typedef void (*Handler_001A0B00)(Sub_0012FF90 *, s32, s32, s32);

extern Handler_001A0B00 D_001A0B00[];

extern "C" void func_00130580(Obj_0012FF90 *arg0, Obj_00130580 *arg1, s32 arg2, s32 arg3);

class Obj_00130980 {
public:
    virtual void m0();
    virtual int m1();
    int unk_4;
};

typedef void (*Handler_001A0B10)(Sub_0012FF90 *, int);

extern Handler_001A0B10 D_001A0B10[];

extern "C" void func_00130980(Obj_0012FF90 *arg0, Obj_00130980 *arg1);

class Obj_001309E0 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

extern s32 (*D_001A0B20[])(Sub_0012FF90 *, s32, s32, s32);

extern "C" void func_001309E0(Obj_0012FF90 *arg0, Obj_001309E0 *arg1, s32 arg2, s32 arg3);

class Obj_00130520 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

typedef void (*Handler_00130520)(Sub_0012FF90 *, s32);

extern Handler_00130520 D_001A0AF0[];

extern "C" void func_00130520(Obj_0012FF90 *arg0, Obj_00130520 *arg1);

void func_00130150(Obj_0012FF90 *arg0, Obj_00130150 *arg1)
{
    s32 kind;

    kind = arg1->unk_4;
    D_001A0AD0[kind](arg0->unk_8, arg1->m1());
}

void func_001301B0(Obj_0012FF90 *arg0, Obj_001301B0 *arg1, s32 arg2, s32 arg3)
{
    s32 index;
    s32 result;

    index = arg1->unk_4;
    result = arg1->m1();
    D_001A0AE0[index](arg0->unk_8, result, arg2, arg3);
}

/* returns 1 when func_0012E970 gives no positive value for arg1 and any of the elements */
s32 func_00130230(Obj_00130230 *arg0, Vec *arg1)
{
    s32 i;

    for (i = 0; i < arg0->unk_8->count; i++) {
        if (!(func_0012E970(arg1, &arg0->unk_8->unk_4[i].unk_0) <= 0.0f)) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00130150", func_001302D0);

void func_00130520(Obj_0012FF90 *arg0, Obj_00130520 *arg1)
{
    s32 kind = arg1->unk_4;
    D_001A0AF0[kind](arg0->unk_8, arg1->m1());
}

void func_00130580(Obj_0012FF90 *arg0, Obj_00130580 *arg1, s32 arg2, s32 arg3)
{
    s32 idx;

    idx = arg1->unk_4;
    D_001A0B00[idx](arg0->unk_8, arg1->m1(), arg2, arg3);
}

/* The func_0012FF90 bound test against unk_8->unk_0, then every 0x40-byte element
   of unk_8->unk_4 must give func_0012E970 a result at or below zero; probably a
   point-inside test against a bounding volume and its list of planes. */
s32 func_00130600(Obj_00130600 *a, Vec *b)
{
    s32 i;

    if (!(func_0012E870(b, &a->unk_8->unk_0->unk_0) <= a->unk_8->unk_0->unk_14))
        return 0;
    for (i = 0; i < a->unk_8->unk_4->count; i++) {
        if (!(func_0012E970(b, &a->unk_8->unk_4->unk_4[i].unk_0) <= 0.0f))
            return 0;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00130150", func_001306D0);

void func_00130980(Obj_0012FF90 *arg0, Obj_00130980 *arg1) {
    int kind = arg1->unk_4;

    D_001A0B10[kind](arg0->unk_8, arg1->m1());
}

void func_001309E0(Obj_0012FF90 *arg0, Obj_001309E0 *arg1, s32 arg2, s32 arg3) {
    s32 index;

    index = arg1->unk_4;
    D_001A0B20[index](arg0->unk_8, arg1->m1(), arg2, arg3);
}

}
