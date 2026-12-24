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

typedef struct Elem_001302D0 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ Vec unk_30;
} Elem_001302D0;

typedef struct Sub_001302D0 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ Elem_001302D0 *unk_4;
} Sub_001302D0;

typedef struct Obj_001302D0 {
    u8 pad_0[8];
    /* 0x08 */ Sub_001302D0 *unk_8;
} Obj_001302D0;

extern "C" s32 func_001302D0(Obj_001302D0 *arg0, Vec *arg1, Vec *arg2, Quad *arg3);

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

/* Looks for the first triangle that the segment from arg1 along arg2 crosses from the front,
   copies its plane to arg3 and returns 1; returns 0 when there is none. The segment and plane
   reading is probable: it rests on the divide and on the three edge tests below. */
s32 func_001302D0(Obj_001302D0 *arg0, Vec *arg1, Vec *arg2, Quad *arg3)
{
    Vec dir;
    Vec edge;
    Vec side;
    Vec hit;
    Sub_001302D0 *list;
    Elem_001302D0 *elem;
    Elem_001302D0 *end;
    f32 limit;
    f32 slope;
    f32 dist;
    register Vec *pEdge;
    register Vec *pFrom;
    register Vec *pTo;
    register Vec *pSide;
    register Vec *pHit;

    limit = func_0012E8E0(arg2, &dir);
    list = arg0->unk_8;
    elem = list->unk_4;
    end = elem + list->unk_0;
    for (; elem != end; elem++) {
        slope = func_0012E950(&dir, &elem->unk_0.vec0);
        if (slope < 0.0f) {
            dist = -func_0012E970(arg1, &elem->unk_0.vec0) / slope;
            if (!(dist < 0.0f) && dist <= limit) {
                func_0012E9A0(arg1, &dir, &hit, dist);

                /* side = (corner 2 - corner 1) x (hit - corner 1) */
                pTo = &elem->unk_20;
                pFrom = &elem->unk_10;
                pEdge = &edge;
                asm {
                    lqc2 vf1, 0(pTo)
                    lqc2 vf2, 0(pFrom)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(pEdge)
                }
                pHit = &hit;
                pSide = &side;
                asm {
                    lqc2 vf1, 0(pHit)
                    lqc2 vf2, 0(pFrom)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(pSide)
                    lqc2 vf1, 0(pEdge)
                    lqc2 vf2, 0(pSide)
                    vopmula.xyz ACC, vf1, vf2
                    vopmsub.xyz vf3, vf2, vf1
                    sqc2 vf3, 0(pSide)
                }
                if (!(func_0012E950(pSide, &elem->unk_0.vec0) < 0.0f)) {
                    /* side = (corner 3 - corner 2) x (hit - corner 2) */
                    pTo = &elem->unk_30;
                    pFrom = &elem->unk_20;
                    pEdge = &edge;
                    asm {
                        lqc2 vf1, 0(pTo)
                        lqc2 vf2, 0(pFrom)
                        vsub.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(pEdge)
                    }
                    pHit = &hit;
                    pSide = &side;
                    asm {
                        lqc2 vf1, 0(pHit)
                        lqc2 vf2, 0(pFrom)
                        vsub.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(pSide)
                        lqc2 vf1, 0(pEdge)
                        lqc2 vf2, 0(pSide)
                        vopmula.xyz ACC, vf1, vf2
                        vopmsub.xyz vf3, vf2, vf1
                        sqc2 vf3, 0(pSide)
                    }
                    if (!(func_0012E950(pSide, &elem->unk_0.vec0) < 0.0f)) {
                        /* side = (corner 1 - corner 3) x (hit - corner 3) */
                        pTo = &elem->unk_10;
                        pFrom = &elem->unk_30;
                        pEdge = &edge;
                        asm {
                            lqc2 vf1, 0(pTo)
                            lqc2 vf2, 0(pFrom)
                            vsub.xyz vf1, vf1, vf2
                            sqc2 vf1, 0(pEdge)
                        }
                        pHit = &hit;
                        pSide = &side;
                        asm {
                            lqc2 vf1, 0(pHit)
                            lqc2 vf2, 0(pFrom)
                            vsub.xyz vf1, vf1, vf2
                            sqc2 vf1, 0(pSide)
                            lqc2 vf1, 0(pEdge)
                            lqc2 vf2, 0(pSide)
                            vopmula.xyz ACC, vf1, vf2
                            vopmsub.xyz vf3, vf2, vf1
                            sqc2 vf3, 0(pSide)
                        }
                        if (!(func_0012E950(pSide, &elem->unk_0.vec0) < 0.0f)) {
                            arg3->unk_0 = elem->unk_0.unk_0;
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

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
