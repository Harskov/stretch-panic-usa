#include "common.h"
#include "game_00/unit_0012DF10.h"

class Sub_0015E000 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual s32 m5(Vec *a, Vec *b, Vec *c);
};

typedef struct Obj_0015E000 {
    /* 0x00 */ u8 unk_0[0x30];
    /* 0x30 */ Vec unk_30;
    /* 0x40 */ u8 unk_40[0x2C];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ Vec unk_70;
} Obj_0015E000;

typedef struct Obj4 {
    /* 0x00 */ Sub_0015E000 *unk_0;
} Obj4;

extern "C" s32 func_0015E000(Obj_0015E000 *o, Obj4 *p);

extern "C" s32 func_0015E070(Vec *a, Quad *b, Vec *c, Obj4 *p, Quad *out);

extern "C" bool func_0015E160(Vec *a, Quad *b, Vec *c, Vec *d, Obj4 *p);

s32 func_0015E000(Obj_0015E000 *o, Obj4 *p)
{
    Vec v;
    Vec out;
    register Vec *d;
    register Vec *r;
    register f32 s;

    s = -o->unk_6C;
    d = &o->unk_30;
    r = &v;
    asm {
        mfc1 v0, s
        lqc2 vf1, 0(d)
        qmtc2.ni v0, vf2
        vmulx.xyz vf1, vf1, vf2x
        sqc2 vf1, 0(r)
    }
    if (p->unk_0->m5(&o->unk_70, &v, &out)) {
        return 1;
    }
    return 0;
}

/* Calls the sixth virtual of the object behind p with b (its w set to 1.0) and c. When it
   returns nonzero, out[0] gets the vector it wrote, out[1] the negated vector
   func_0012E8E0 writes for c, and out[2].x a scalar computed from the three. */
s32 func_0015E070(Vec *a, Quad *b, Vec *c, Obj4 *p, Quad *out)
{
    Quad v;
    Quad n;
    Vec m;
    f32 t;
    f32 s;

    v = *b;
    v.vec0.w = 1.0f;
    if (p->unk_0->m5(&v.vec0, c, &n.vec0)) {
        s = func_0012E8E0(c, &m);
        t = -func_0012E970(&n.vec0, &v.vec0);
        out[2].vec0.x = s - t / func_0012E950(&n.vec0, &m);
        out[1].vec0.x = -m.x;
        out[1].vec0.y = -m.y;
        out[1].vec0.z = -m.z;
        out[0] = n;
        return 1;
    }
    return 0;
}

/* Retries from b + c only if the first test misses. Both tests compare a[3] with
   the first output vector using cos(45 degrees). The retry also compares the two
   output vectors using cos(30 degrees). */
bool func_0015E160(Vec *a, Quad *b, Vec *c, Vec *d, Obj4 *p)
{
    Quad out[3];
    Quad sum;
    register Quad *src0;
    register Vec *src1;
    register Quad *dst;
    bool r;

    r = false;
    if (func_0015E070(a, b, c, p, out)) {
        if (func_0012E950(&a[3], &out[0].vec0) < 0.70710677f) {
            func_0012E9A0(a, &out[1].vec0, a, out[2].vec0.x);
            func_0012E9E0(&out[0].vec0, &a[3], &out[0].vec0, func_0012E950(&out[0].vec0, &a[3]));
            func_0012E9E0(&a[1], &out[0].vec0, &a[1], func_0012E950(&a[1], &out[0].vec0));
            r = true;
        }
    } else {
        src0 = b;
        src1 = c;
        dst = &sum;
        asm {
            lqc2 vf1, 0(src0)
            lqc2 vf2, 0(src1)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        if (func_0015E070(a, &sum, d, p, out)
            && func_0012E950(&a[3], &out[0].vec0) < 0.70710677f
            && !(func_0012E950(&out[1].vec0, &out[0].vec0) <= 0.8660254f)) {
            func_0012E9A0(a, &out[1].vec0, a, out[2].vec0.x);
            func_0012E9E0(&out[0].vec0, &a[3], &out[0].vec0, func_0012E950(&out[0].vec0, &a[3]));
            func_0012E9E0(&a[1], &out[0].vec0, &a[1], func_0012E950(&a[1], &out[0].vec0));
            r = true;
        }
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015E000", func_0015E340);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015E000", func_0015E520);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015E000", func_0015E9B0);
