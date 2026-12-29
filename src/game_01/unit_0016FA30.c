#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "game_01/unit_0016FA30.h"

extern s32 D_00601A50;

extern s32 D_006AF500;

extern s32 D_006B1540;

void func_001705E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, f32 arg5);

void func_00170100(s32 arg0, s32 *arg1, s32 *arg2, f32 arg3, f32 arg4);

void func_00170790(s32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 *arg4);

void func_0012EE10(Vec *arg0, Vec *arg1, Vec *arg2);

extern f32 D_006AF4F0;

extern f32 D_006AF4F4;

extern f32 D_006AF4F8;

s32 rand(void);

f32 cosf(f32);

f32 sinf(f32);

extern Quad D_00601A60;

extern Quad D_00601A70;

f32 atan2f(f32, f32);

/* Returns the square root of x. */
static inline f32 inline_0016FBE0(register f32 x)
{
    asm volatile {
        sqrt.s x, x
    }
    return x;
}

/* Returns the angle of the point (x, y). */
static inline f32 inline_0016FBE0_2(f32 y, f32 x)
{
    return atan2f(y, x);
}

/* Converts an integer to a float; the block keeps the constants that follow it from moving
   ahead of the conversion. */
static inline f32 inline_0016FAB0(register s32 n)
{
    register f32 value;
    register f32 bits;

    asm volatile {
        mtc1 n, bits
        cvt.s.w value, bits
    }
    return value;
}

/* sets the point at +0x16A0 from arg1 and sends it */
static inline void inline_001702A0(Obj_006A6730 *arg0, Vec *arg1)
{
    inline_00156B40_2(arg0, arg1->x, arg1->y, arg1->z);
}

void func_0016FA30(void) {
}

void func_0016FA40(void) {
}

s32 func_0016FA50(void)
{
    D_00601A50 = D_00601A50 * 5 + 1;
    return D_00601A50;
}

s32 func_0016FA80(s32 mask)
{
    D_00601A50 = D_00601A50 * 5 + 1;
    return (D_00601A50 >> 8) & mask;
}

/* Returns the address of a random point: two angles from -pi to pi (rand() scaled by pi times
   2^-30) and a length from -arg0 to arg0 (rand() scaled by 2^-30), stored as x, y and z. */
f32 *func_0016FAB0(f32 arg0)
{
    f32 theta;
    f32 s;
    f32 t;
    f32 x;
    f32 phi;
    f32 z;

    phi = 3.1415927f - 2.9258362e-9f * inline_0016FAB0(rand());
    theta = 3.1415927f - 2.9258362e-9f * inline_0016FAB0(rand());
    arg0 -= 9.313226e-10f * arg0 * inline_0016FAB0(rand());

    s = sinf(theta);
    x = arg0 * sinf(phi);
    D_006AF4F0 = x * s;
    D_006AF4F4 = arg0 * cosf(theta);
    t = sinf(theta);
    z = arg0 * cosf(phi);
    z *= t;
    D_006AF4F8 = z;
    return &D_006AF4F0;
}

/* Extracts three angles from the matrix. The first two angles determine
   the rotation applied to the second vector before measuring the third. */
void func_0016FBE0(void *arg0, Vec *arg1)
{
    Vec *angles = arg1;
    Elem_006A6730 *matrix = arg0;
    Quad a;
    Quad b;

    a = D_00601A60;
    b = D_00601A70;
    func_0012CA30(matrix->unk_0.v0, &a.vec0);
    func_0012CA30(matrix->unk_0.v0, &b.vec0);
    angles->y = inline_0016FBE0_2(a.vec0.x, a.vec0.z);
    angles->x = -inline_0016FBE0_2(a.vec0.y, inline_0016FBE0(a.vec0.x * a.vec0.x + a.vec0.z * a.vec0.z));
    func_0012D430(matrix);
    func_0012D9E0(matrix, angles->y);
    func_0012D900(matrix, angles->x);
    func_0012C950(matrix->unk_0.v0, &b.vec0);
    angles->z = -inline_0016FBE0_2(b.vec0.x, b.vec0.y);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_0016FCC0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_0016FDE0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_0016FE90);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_00170100);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_00170200);

/* Passes arg0 + 2 pairs of points from arg3 to func_00125350, one point per call.
   Each pair is sent with the current value of a copy of *arg1; func_0012EE10 updates
   that copy from arg2 for every pair but the last. */
void func_001702A0(s32 arg0, Quad *arg1, Vec *arg2, Vec *arg3)
{
    Quad quad;

    quad = *arg1;
    func_001250F0(D_006A6730, 4);

    inline_00156B40_3(D_006A6730, quad.vec0.x, quad.vec0.y, quad.vec0.z, quad.vec0.w);
    func_0012EE10(&quad.vec0, arg2, &quad.vec0);
    inline_00156B40(D_006A6730, 0.0f, 0.0f);
    inline_001702A0(D_006A6730, &arg3[0]);
    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_001702A0(D_006A6730, &arg3[1]);
    arg3 += 2;

    while (arg0 != 0) {
        inline_00156B40_3(D_006A6730, quad.vec0.x, quad.vec0.y, quad.vec0.z, quad.vec0.w);
        func_0012EE10(&quad.vec0, arg2, &quad.vec0);
        inline_00156B40(D_006A6730, 0.0f, 0.5f);
        inline_001702A0(D_006A6730, &arg3[0]);
        inline_00156B40(D_006A6730, 1.0f, 0.5f);
        inline_001702A0(D_006A6730, &arg3[1]);
        arg0--;
        arg3 += 2;
    }

    inline_00156B40_3(D_006A6730, quad.vec0.x, quad.vec0.y, quad.vec0.z, quad.vec0.w);
    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_001702A0(D_006A6730, &arg3[0]);
    inline_00156B40(D_006A6730, 1.0f, 1.0f);
    inline_001702A0(D_006A6730, &arg3[1]);
    func_00125260(D_006A6730);
}

void func_00170540(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5, f32 arg6, f32 arg7)
{
    func_001705E0(arg0, arg1, arg2, arg3, &D_006AF500, arg5);
    func_00170100(arg1 - 2, &D_006AF500, &D_006B1540, arg5, arg5);
    func_00170790(arg1, arg6, arg7, arg4, &D_006B1540);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_001705E0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_00170790);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_00170980);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016FA30", func_00170AB0);
