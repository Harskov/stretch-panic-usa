#include "common.h"
#include "game_00/unit_0012C810.h"
#include "game_00/unit_0012DF10.h"
#include "obj_006A6730.h"

extern Vec *D_006A6BC0;

extern Vec *D_006A6BB0;

extern Vec *D_006A6BD0;

f32 cosf(f32);

f32 sinf(f32);

extern Vec *D_006A6BC8;

extern Vec *D_006A6BD8;

extern Vec *D_006A6BB8;

void func_0012C810(register Vec *src, register Vec *dst)
{
    asm {
        lqc2 vf1, 0(src)
        lqc2 vf2, 0x10(src)
        lqc2 vf3, 0x20(src)
        lqc2 vf4, 0x30(src)
        sqc2 vf1, 0(dst)
        sqc2 vf2, 0x10(dst)
        sqc2 vf3, 0x20(dst)
        sqc2 vf4, 0x30(dst)
    }
}

void func_0012C840(register Vec *a, register Vec *b, register Vec *out)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0x10(a)
        lqc2 vf3, 0x20(a)
        lqc2 vf4, 0x30(a)
        lqc2 vf5, 0(b)
        lqc2 vf6, 0x10(b)
        lqc2 vf7, 0x20(b)
        lqc2 vf8, 0x30(b)
        vmulax.xyzw ACC, vf5, vf1x
        vmadday.xyzw ACC, vf6, vf1y
        vmaddaz.xyzw ACC, vf7, vf1z
        vmaddw.xyzw vf9, vf8, vf1w
        vmulax.xyzw ACC, vf5, vf2x
        vmadday.xyzw ACC, vf6, vf2y
        vmaddaz.xyzw ACC, vf7, vf2z
        vmaddw.xyzw vf10, vf8, vf2w
        vmulax.xyzw ACC, vf5, vf3x
        vmadday.xyzw ACC, vf6, vf3y
        vmaddaz.xyzw ACC, vf7, vf3z
        vmaddw.xyzw vf11, vf8, vf3w
        vmulax.xyzw ACC, vf5, vf4x
        vmadday.xyzw ACC, vf6, vf4y
        vmaddaz.xyzw ACC, vf7, vf4z
        vmaddw.xyzw vf12, vf8, vf4w
        sqc2 vf9, 0(out)
        sqc2 vf10, 0x10(out)
        sqc2 vf11, 0x20(out)
        sqc2 vf12, 0x30(out)
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012C810", func_0012C8C0);

void func_0012C8F0(Elem_006A6730 *arg0, Elem_006A6730 *arg1)
{
    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    func_0012C840(arg1->unk_0.v0, D_006A6BB0, arg0->unk_0.v0);
    arg0->unk_40 = arg0->unk_40 & arg1->unk_40;
}

// v = m * v in place, m as four rows: the MMI transpose turns them into the columns the VU0 multiply takes
void func_0012C950(register Vec *m, register Vec *v)
{
    asm {
        lq t0, 0(m)
        lq t1, 0x10(m)
        lq t2, 0x20(m)
        lq t3, 0x30(m)
        pextlw t4, t1, t0
        pextuw t5, t1, t0
        pextlw t6, t3, t2
        pextuw t7, t3, t2
        pcpyld t0, t6, t4
        pcpyud t1, t4, t6
        pcpyld t2, t7, t5
        pcpyud t3, t5, t7
        qmtc2.ni t0, vf1
        qmtc2.ni t1, vf2
        qmtc2.ni t2, vf3
        qmtc2.ni t3, vf4
        lqc2 vf31, 0(v)
        vmulax.xyzw ACC, vf1, vf31x
        vmadday.xyzw ACC, vf2, vf31y
        vmaddaz.xyzw ACC, vf3, vf31z
        vmaddw.xyzw vf5, vf4, vf31w
        vnop
        vnop
        sqc2 vf5, 0(v)
    }
}

// out = m * v, m as four rows: the MMI transpose turns them into the columns the VU0 multiply takes
void func_0012C9C0(register Vec *m, register Vec *v, register Vec *out)
{
    asm {
        lq t0, 0(m)
        lq t1, 0x10(m)
        lq t2, 0x20(m)
        lq t3, 0x30(m)
        pextlw t4, t1, t0
        pextuw t5, t1, t0
        pextlw t6, t3, t2
        pextuw t7, t3, t2
        pcpyld t0, t6, t4
        pcpyud t1, t4, t6
        pcpyld t2, t7, t5
        pcpyud t3, t5, t7
        qmtc2.ni t0, vf1
        qmtc2.ni t1, vf2
        qmtc2.ni t2, vf3
        qmtc2.ni t3, vf4
        lqc2 vf31, 0(v)
        vmulax.xyzw ACC, vf1, vf31x
        vmadday.xyzw ACC, vf2, vf31y
        vmaddaz.xyzw ACC, vf3, vf31z
        vmaddw.xyzw vf5, vf4, vf31w
        vnop
        vnop
        sqc2 vf5, 0(out)
    }
}

void func_0012CA30(register Vec *m, register Vec *v)
{
    asm {
        lqc2 vf1, 0(v)
        lqc2 vf2, 0(m)
        lqc2 vf3, 0x10(m)
        lqc2 vf4, 0x20(m)
        lqc2 vf5, 0x30(m)
        vmulax.xyzw ACC, vf2, vf1x
        vmadday.xyzw ACC, vf3, vf1y
        vmaddaz.xyzw ACC, vf4, vf1z
        vmaddw.xyzw vf6, vf5, vf1w
        sqc2 vf6, 0(v)
    }
}

void func_0012CA60(register Vec *m, register Vec *v, register Vec *out)
{
    asm {
        lqc2 vf1, 0(v)
        lqc2 vf2, 0(m)
        lqc2 vf3, 0x10(m)
        lqc2 vf4, 0x20(m)
        lqc2 vf5, 0x30(m)
        vmulax.xyzw ACC, vf2, vf1x
        vmadday.xyzw ACC, vf3, vf1y
        vmaddaz.xyzw ACC, vf4, vf1z
        vmaddw.xyzw vf6, vf5, vf1w
        sqc2 vf6, 0(out)
    }
}

// out = the inverse of a rotation-and-translation m: the MMI transpose gives the rotation's
// transpose, and the translation becomes -(transpose * t); the word after the matrix is copied
void func_0012CA90(register Elem_006A6730 *m, register Elem_006A6730 *out)
{
    asm {
        lw t0, 0x40(m)
        sw t0, 0x40(out)
        lq t0, 0(m)
        lq t1, 0x10(m)
        lq t2, 0x20(m)
        lqc2 vf4, 0x30(m)
        vmove.xyzw vf5, vf4
        vsub.xyz vf4, vf4, vf4
        vmove.xyzw vf9, vf4
        qmfc2.ni t3, vf4
        pextlw t4, t1, t0
        pextuw t5, t1, t0
        pextlw t6, t3, t2
        pextuw t7, t3, t2
        pcpyld t0, t6, t4
        pcpyud t1, t4, t6
        pcpyld t2, t7, t5
        qmtc2.ni t0, vf6
        qmtc2.ni t1, vf7
        qmtc2.ni t2, vf8
        vmulax.xyz ACC, vf6, vf5x
        vmadday.xyz ACC, vf7, vf5y
        vmaddz.xyz vf4, vf8, vf5z
        vsub.xyz vf4, vf9, vf4
        sq t0, 0(out)
        sq t1, 0x10(out)
        sq t2, 0x20(out)
        sqc2 vf4, 0x30(out)
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012C810", func_0012CB10);

void func_0012D430(Elem_006A6730 *arg0)
{
    arg0->unk_40 = -1;
    func_0012C810(D_006A6BC0, arg0->unk_0.v0);
}

void func_0012D450(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    D_006A6BC8[3].x = arg1;
    D_006A6BC8[3].y = arg2;
    D_006A6BC8[3].z = arg3;
    func_0012C840(D_006A6BC8, D_006A6BB0, arg0->unk_0.v0);
}

void func_0012D4E0(Elem_006A6730 *arg0, f32 arg1)
{
    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    D_006A6BC8[3].x = 0.0f;
    D_006A6BC8[3].y = arg1;
    D_006A6BC8[3].z = 0.0f;
    func_0012C840(D_006A6BC8, D_006A6BB0, arg0->unk_0.v0);
}

void func_0012D560(Elem_006A6730 *arg0, f32 arg1)
{
    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    D_006A6BC8[3].x = 0.0f;
    D_006A6BC8[3].y = 0.0f;
    D_006A6BC8[3].z = arg1;
    func_0012C840(D_006A6BC8, D_006A6BB0, arg0->unk_0.v0);
}

/* Probably the axis-angle rotation in Rodrigues' form: arg1 the angle, (arg2, arg3, arg4)
   the axis, normalised first; the outer product of the axis is blended toward the
   identity by the cosine and the cross terms take the sine. */
void func_0012D5E0(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    f32 c;
    f32 s;
    Vec v;

    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    c = cosf(arg1);
    s = sinf(arg1);
    v.x = arg2;
    v.y = arg3;
    v.z = arg4;
    v.w = 1.0f;
    func_0012E8A0(&v);

    D_006A6BB8[0].x = v.x * v.x;
    D_006A6BB8[1].x = v.x * v.y;
    D_006A6BB8[2].x = v.x * v.z;
    D_006A6BB8[3].x = 0.0f;
    D_006A6BB8[0].y = v.y * v.x;
    D_006A6BB8[1].y = v.y * v.y;
    D_006A6BB8[2].y = v.y * v.z;
    D_006A6BB8[3].y = 0.0f;
    D_006A6BB8[0].z = v.z * v.x;
    D_006A6BB8[1].z = v.z * v.y;
    D_006A6BB8[2].z = v.z * v.z;
    D_006A6BB8[3].z = 0.0f;
    D_006A6BB8[0].w = 0.0f;
    D_006A6BB8[1].w = 0.0f;
    D_006A6BB8[2].w = 0.0f;
    D_006A6BB8[3].w = 1.0f;

    D_006A6BB8[0].x += c * (1.0f - D_006A6BB8[0].x);
    D_006A6BB8[1].x += c * -D_006A6BB8[1].x - s * v.z;
    D_006A6BB8[2].x += c * -D_006A6BB8[2].x + s * v.y;
    D_006A6BB8[0].y += c * -D_006A6BB8[0].y + s * v.z;
    D_006A6BB8[1].y += c * (1.0f - D_006A6BB8[1].y);
    D_006A6BB8[2].y += c * -D_006A6BB8[2].y - s * v.x;
    D_006A6BB8[0].z += c * -D_006A6BB8[0].z - s * v.y;
    D_006A6BB8[1].z += c * -D_006A6BB8[1].z + s * v.x;
    D_006A6BB8[2].z += c * (1.0f - D_006A6BB8[2].z);

    func_0012C840(D_006A6BB8, D_006A6BB0, arg0->unk_0.v0);
}

/* Probably a rotation about the x axis: the rows of D_006A6BD0 take the sine and
   cosine of arg1 the way func_0012DBA0 fills them, then the result goes back to arg0. */
void func_0012D900(Elem_006A6730 *arg0, f32 arg1)
{
    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    D_006A6BD0[0].z = 0.0f;
    D_006A6BD0[1].z = sinf(arg1);
    D_006A6BD0[2].z = cosf(arg1);
    D_006A6BD0[0].y = 0.0f;
    D_006A6BD0[1].y = D_006A6BD0[2].z;
    D_006A6BD0[2].y = -D_006A6BD0[1].z;
    D_006A6BD0[0].x = 1.0f;
    D_006A6BD0[1].x = 0.0f;
    D_006A6BD0[2].x = 0.0f;
    func_0012C840(D_006A6BD0, D_006A6BB0, arg0->unk_0.v0);
}

/* Probably a rotation about the y axis: the rows of D_006A6BD0 take the cosine and
   sine of arg1 the way func_0012D900 fills them for x, then the result goes back to arg0. */
void func_0012D9E0(Elem_006A6730 *arg0, f32 arg1)
{
    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    D_006A6BD0[0].x = cosf(arg1);
    D_006A6BD0[1].x = 0.0f;
    D_006A6BD0[2].x = sinf(arg1);
    D_006A6BD0[0].y = 0.0f;
    D_006A6BD0[1].y = 1.0f;
    D_006A6BD0[2].y = 0.0f;
    D_006A6BD0[0].z = -D_006A6BD0[2].x;
    D_006A6BD0[1].z = 0.0f;
    D_006A6BD0[2].z = D_006A6BD0[0].x;
    func_0012C840(D_006A6BD0, D_006A6BB0, arg0->unk_0.v0);
}

/* Probably a rotation about the z axis: the rows of D_006A6BD0 take the sine and
   cosine of arg1 the way func_0012D900 fills them, then the result goes back to arg0. */
void func_0012DAC0(Elem_006A6730 *arg0, f32 arg1)
{
    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    D_006A6BD0[0].z = 0.0f;
    D_006A6BD0[1].z = 0.0f;
    D_006A6BD0[2].z = 1.0f;
    D_006A6BD0[0].y = sinf(arg1);
    D_006A6BD0[1].y = cosf(arg1);
    D_006A6BD0[2].y = 0.0f;
    D_006A6BD0[0].x = D_006A6BD0[1].y;
    D_006A6BD0[1].x = -D_006A6BD0[0].y;
    D_006A6BD0[2].x = 0.0f;
    func_0012C840(D_006A6BD0, D_006A6BB0, arg0->unk_0.v0);
}

void func_0012DBA0(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    f32 cx;
    f32 cy;
    f32 cz;
    f32 sx;
    f32 sy;
    f32 sz;

    func_0012C810(arg0->unk_0.v0, D_006A6BB0);
    cx = cosf(arg1);
    cy = cosf(arg2);
    cz = cosf(arg3);
    sx = sinf(arg1);
    sy = sinf(arg2);
    sz = sinf(arg3);
    D_006A6BD0[0].x = cy * cz + sz * (sx * sy);
    D_006A6BD0[1].x = -cy * sz + sy * (cz * sx);
    D_006A6BD0[2].x = cx * sy;
    D_006A6BD0[0].y = cx * sz;
    D_006A6BD0[1].y = cx * cz;
    D_006A6BD0[2].y = -sx;
    D_006A6BD0[0].z = -cz * sy + cy * (sx * sz);
    D_006A6BD0[1].z = sy * sz + sx * (cy * cz);
    D_006A6BD0[2].z = cx * cy;
    func_0012C840(D_006A6BD0, D_006A6BB0, arg0->unk_0.v0);
}

/* Turns the three rows of arg0 by the small rotation arg1: adds to each row the cross product of
   arg1 and that row. Then scales the first row to length 1, takes the first row's part out of the
   second and scales it to length 1, and writes the cross product of the two as the third. */
void func_0012DD20(register Elem_006A6730 *arg0, register Vec *arg1)
{
    asm {
        lqc2 vf1, 0(arg1)
        lqc2 vf2, 0(arg0)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf5, vf2, vf1
        lqc2 vf3, 16(arg0)
        vopmula.xyz ACC, vf1, vf3
        vopmsub.xyz vf6, vf3, vf1
        vadd.xyz vf2, vf2, vf5
        lqc2 vf4, 32(arg0)
        vopmula.xyz ACC, vf1, vf4
        vopmsub.xyz vf7, vf4, vf1
        vmul.xyz vf5, vf2, vf2
        vadd.xyz vf3, vf3, vf6
        vadd.xyz vf4, vf4, vf7
        vaddy.x vf5, vf5, vf5y
        vaddz.x vf5, vf5, vf5z
        vrsqrt Q, vf0w, vf5x
        vwaitq
        vmulq.xyz vf2, vf2, Q
        vmul.xyz vf5, vf3, vf2
        vaddy.x vf5, vf5, vf5y
        vaddz.x vf5, vf5, vf5z
        vmulx.xyz vf6, vf2, vf5x
        vsub.xyz vf3, vf3, vf6
        vmul.xyz vf6, vf3, vf3
        vaddy.x vf6, vf6, vf6y
        vaddz.x vf6, vf6, vf6z
        vrsqrt Q, vf0w, vf6x
        vwaitq
        vmulq.xyz vf3, vf3, Q
        vopmula.xyz ACC, vf2, vf3
        vopmsub.xyz vf4, vf3, vf2
        sqc2 vf2, 0(arg0)
        sqc2 vf3, 16(arg0)
        sqc2 vf4, 32(arg0)
    }
}

/* Probably a scale along three axes: unless arg1, arg2 and arg3 are all 1, the diagonal of
   D_006A6BD8 takes them and the product goes back to arg0, whose word at +0x40 is cleared first. */
void func_0012DDB0(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    if (arg1 != 1.0f || arg2 != 1.0f || arg3 != 1.0f) {
        arg0->unk_40 = 0;
        func_0012C810(arg0->unk_0.v0, D_006A6BB0);
        D_006A6BD8[0].x = arg1;
        D_006A6BD8[1].y = arg2;
        D_006A6BD8[2].z = arg3;
        func_0012C840(D_006A6BD8, D_006A6BB0, arg0->unk_0.v0);
    }
}

/* Probably a scale along the y axis: unless arg1 is 1, the diagonal of D_006A6BD8 takes
   1, arg1, 1 and the product goes back to arg0, whose word at +0x40 is cleared first. */
void func_0012DE80(Elem_006A6730 *arg0, f32 arg1)
{
    if (arg1 != 1.0f) {
        arg0->unk_40 = 0;
        func_0012C810(arg0->unk_0.v0, D_006A6BB0);
        D_006A6BD8[0].x = 1.0f;
        D_006A6BD8[1].y = arg1;
        D_006A6BD8[2].z = 1.0f;
        func_0012C840(D_006A6BD8, D_006A6BB0, arg0->unk_0.v0);
    }
}
