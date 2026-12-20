#include "common.h"
#include "game_00/unit_0012C810.h"

#include "game_00/obj_0012FB30.h"

extern "C" {

typedef struct Sub_00130600 {
    /* 0x00 */ Sub_0012FF90 *unk_0;
    /* 0x04 */ Sub_0012FB30 *unk_4;
} Sub_00130600;

typedef struct Obj_0012FB30 {
    u8 unk_0[8];
    /* 0x08 */ Sub_00130600 *unk_8;
    Sub_0012FF90 *unk_C;
    Sub_0012FB30 *unk_10;
} Obj_0012FB30;

class Sub_0012FEB0 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

typedef struct Obj_0012FEB0 {
    u8 unk_0[0xC];
    Vec unk_C;
} Obj_0012FEB0;

extern void (*D_001A0AB0[])(Vec *, s32);

extern "C" void func_0012FEB0(Obj_0012FEB0 *arg0, Sub_0012FEB0 *arg1);

class Sub_0012FF10 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

struct Obj_0012FF10 {
    u8 unk_0[0xC];
    Vec unk_C;
};

extern void (*D_001A0AC0[])(Vec *, s32, s32, s32);

extern "C" void func_0012FF10(Obj_0012FF10 *arg0, Sub_0012FF10 *arg1, s32 arg2, s32 arg3);

/* passes unk_8's shape through func_0012CA60 into unk_C and unk_10, then rebuilds each unk_10 element's
   unk_0 from its three points: probably the plane through them (the cross product of two edges,
   func_0012E8A0 on it, and w the negated func_0012E950 of the first point against it) */
void func_0012F810(Obj_0012FB30 *a, Vec *b)
{
    Vec d1;
    Vec d2;
    s32 i;

    func_0012CA60(b, &a->unk_8->unk_0->unk_0, &a->unk_C->unk_0);
    for (i = 0; i < a->unk_10->count; i++) {
        register Vec *pd1;
        register Vec *pd2;
        register Vec *from1;
        register Vec *from2;
        register Vec *to;
        register Vec *n;

        func_0012CA60(b, &a->unk_8->unk_4->unk_4[i].unk_10, &a->unk_10->unk_4[i].unk_10);
        func_0012CA60(b, &a->unk_8->unk_4->unk_4[i].unk_20, &a->unk_10->unk_4[i].unk_20);
        func_0012CA60(b, &a->unk_8->unk_4->unk_4[i].unk_30, &a->unk_10->unk_4[i].unk_30);

        pd1 = &d1;
        from1 = &a->unk_10->unk_4[i].unk_10;
        to = &a->unk_10->unk_4[i].unk_20;
        asm {
            lqc2 vf1, 0x0(to)
            lqc2 vf2, 0x0(from1)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0x0(pd1)
        }

        pd2 = &d2;
        from2 = &a->unk_10->unk_4[i].unk_10;
        to = &a->unk_10->unk_4[i].unk_30;
        asm {
            lqc2 vf1, 0x0(to)
            lqc2 vf2, 0x0(from2)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0x0(pd2)
        }

        n = &a->unk_10->unk_4[i].unk_0;
        asm {
            lqc2 vf1, 0x0(pd1)
            lqc2 vf2, 0x0(pd2)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf3, vf2, vf1
            sqc2 vf3, 0x0(n)
        }

        func_0012E8A0(&a->unk_10->unk_4[i].unk_0);
        a->unk_10->unk_4[i].unk_0.w = -func_0012E950(&a->unk_10->unk_4[i].unk_10, &a->unk_10->unk_4[i].unk_0);
    }
}

/* passes unk_C and each element's three vectors at 0x10..0x30 to func_0012CA30 with b, then rebuilds the
   element's unk_0 as the cross product of (unk_20 - unk_10) and (unk_30 - unk_10), passes it to func_0012E8A0
   and stores minus func_0012E950's result in its w: probably the plane through the three points */
void func_0012F9C0(Obj_0012FB30 *a, Vec *b)
{
    s32 i;
    Vec diff1;
    Vec diff2;

    func_0012CA30(b, &a->unk_C->unk_0);
    for (i = 0; i < a->unk_10->count; i++) {
        register Vec *pd1;
        register Vec *pd2;
        register Vec *from1;
        register Vec *from2;
        register Vec *to;
        register Vec *cross;

        func_0012CA30(b, &a->unk_10->unk_4[i].unk_10);
        func_0012CA30(b, &a->unk_10->unk_4[i].unk_20);
        func_0012CA30(b, &a->unk_10->unk_4[i].unk_30);

        pd1 = &diff1;
        from1 = &a->unk_10->unk_4[i].unk_10;
        to = &a->unk_10->unk_4[i].unk_20;
        asm {
            lqc2 vf1, 0(to)
            lqc2 vf2, 0(from1)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pd1)
        }

        pd2 = &diff2;
        from2 = &a->unk_10->unk_4[i].unk_10;
        to = &a->unk_10->unk_4[i].unk_30;
        asm {
            lqc2 vf1, 0(to)
            lqc2 vf2, 0(from2)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pd2)
        }

        cross = &a->unk_10->unk_4[i].unk_0;
        asm {
            lqc2 vf1, 0(pd1)
            lqc2 vf2, 0(pd2)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf3, vf2, vf1
            sqc2 vf3, 0(cross)
        }

        func_0012E8A0(&a->unk_10->unk_4[i].unk_0);
        a->unk_10->unk_4[i].unk_0.w = -func_0012E950(&a->unk_10->unk_4[i].unk_10, &a->unk_10->unk_4[i].unk_0);
    }
}

/* 1 when b passes the test against unk_C and every one of the unk_10 elements, 0 at the first that fails */
s32 func_0012FB30(Obj_0012FB30 *a, Vec *b)
{
    s32 i;

    if (!(func_0012E870(b, &a->unk_C->unk_0) <= a->unk_C->unk_14)) {
        return 0;
    }
    for (i = 0; i < a->unk_10->count; i++) {
        if (!(func_0012E970(b, &a->unk_10->unk_4[i].unk_0) <= 0.0f)) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012F810", func_0012FC00);

void func_0012FEB0(Obj_0012FEB0 *arg0, Sub_0012FEB0 *arg1)
{
    s32 index;

    index = arg1->unk_4;
    D_001A0AB0[index](&arg0->unk_C, arg1->m1());
}

void func_0012FF10(Obj_0012FF10 *arg0, Sub_0012FF10 *arg1, s32 arg2, s32 arg3)
{
    s32 idx;

    idx = arg1->unk_4;
    D_001A0AC0[idx](&arg0->unk_C, arg1->m1(), arg2, arg3);
}

}
