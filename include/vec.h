#ifndef VEC_H
#define VEC_H
#include "common.h"

/* writes the four lanes of v */
static inline void inline_00157920(Vec *v, f32 x, f32 y, f32 z, f32 w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

/* writes to dst the x, y and z of a plus those of b; the w of a is copied */
static inline void inline_00157920_2(Vec *dst, Vec *a, Vec *b)
{
    register Vec *lhs = a;
    register Vec *rhs = b;
    register Vec *to = dst;
    asm {
        lqc2      vf1, 0(lhs)
        lqc2      vf2, 0(rhs)
        vadd.xyz  vf1, vf1, vf2
        sqc2      vf1, 0(to)
    }
}

/* adds the x, y and z of src to dst; the w of dst stays */
static inline void inline_0015A4A0(Vec *dst, Vec *src)
{
    register Vec *to = dst;
    register Vec *from = src;
    asm {
        lqc2      vf1, 0(to)
        lqc2      vf2, 0(from)
        vadd.xyz  vf1, vf1, vf2
        sqc2      vf1, 0(to)
    }
}

/* writes to dst the x, y and z of src times scale; the w of src is copied */
static inline void inline_00156B40_4(Vec *dst, Vec *src, f32 scale)
{
    register Vec *from = src;
    register Vec *to = dst;
    register f32 s = scale;
    asm {
        mfc1      v0, s
        lqc2      vf1, 0(from)
        qmtc2.ni  v0, vf2
        vmulx.xyz vf1, vf1, vf2x
        sqc2      vf1, 0(to)
    }
}
#endif
