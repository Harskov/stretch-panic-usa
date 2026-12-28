#include "common.h"
#include "obj_006A6730.h"
#include "mw_runtime.h"
#include "vec.h"
#include "game_01/unit_0016FA30.h"

extern s32 D_0062FEA0;

extern Vec D_00601A80[];

void func_0016FA40(void);

void func_00170CD0(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00170E00(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00170F30(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00171070(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00171320(s32 arg0, f32 arg1, f32 arg2, f32 arg3);

void func_0017C840(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, s32 arg10);

void func_001711B0(s32 arg0, s32 arg1, Vec *arg2, s32 arg3);

void func_001780C0(void *arg0, s32 arg1, f32 *arg2, Vec *arg3, f32 arg4, f32 arg5);

void func_00171760(s32 arg0, Vec *arg1, s32 arg2, f32 arg3);

void func_00173180(void *arg0, s32 arg1, Vec *arg2, Vec *arg3, Vec *arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12);

void func_00170BE0(void) {
    func_00125D20(D_006A6730, 0, &D_0062FEA0);
}

Vec *func_00170C00(s32 arg0)
{
    return &D_00601A80[arg0];
}

/* Calls one of four functions by arg2, each with its own constant in arg2's place;
   0 does nothing, and any other value calls func_0016FA40. */
void func_00170C20(s32 arg0, s32 arg1, s32 arg2, f32 arg3)
{
    switch (arg2) {
    case 0:
        break;
    case 1:
        func_00170CD0(arg0, arg1, 0x10, arg3);
        break;
    case 2:
        func_00170E00(arg0, arg1, 0x10, arg3);
        break;
    case 3:
        func_00170F30(arg0, arg1, 0x20, arg3);
        break;
    case 4:
        func_00171070(arg0, arg1, 8, arg3);
        break;
    default:
        func_0016FA40();
        break;
    }
}

/* Makes the two calls of func_00171320 and the one of func_001711B0, then allocates arg2 objects of
   0xD0 bytes; func_001780C0 fills each, so it is probably their constructor. */
void func_00170CD0(s32 arg0, s32 arg1, s32 arg2, f32 arg3)
{
    Vec v;
    void *p;
    f32 k = 1.035f;
    f32 a = 2.0f;

    inline_00157920(&v, 0.0f, 0.3f, 1.0f, 1.0f);
    func_00171320(arg0, a, 3.0f, k);
    func_00171320(arg0, a, 3.0f, k);
    func_001711B0(arg0, arg1, &v, 0x10);
    if (arg2 != 0) {
        do {
            if ((p = __nw__FUi(0xD0)) != 0) {
                func_001780C0(p, arg0, func_0016FAB0(0.75f), &v, 0.2f * arg3, arg3);
            }
        } while (--arg2 != 0);
    }
}

/* As func_00170CD0, with another vector and other factors. */
void func_00170E00(s32 arg0, s32 arg1, s32 arg2, f32 arg3)
{
    Vec v;
    void *p;
    f32 k = 1.035f;
    f32 a = 2.0f;

    inline_00157920(&v, 0.85f, 1.0f, 0.2f, 1.0f);
    func_00171320(arg0, a, 1.0f, k);
    func_00171320(arg0, a, 1.0f, k);
    func_001711B0(arg0, arg1, &v, 0x10);
    while (arg2 != 0) {
        if ((p = __nw__FUi(0xD0)) != 0) {
            func_001780C0(p, arg0, func_0016FAB0(1.0f), &v, 0.2f * arg3, arg3);
        }
        arg2--;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00170F30);

void func_00171070(s32 arg0, s32 arg1, s32 arg2, f32 arg3)
{
    f32 k = 1.035f;
    f32 a = 2.0f;

    func_00171320(arg0, a, a, k);
    func_00171320(arg0, a, a, k);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_001710D0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_001711B0);

/* Allocates an object of 0x30E0 bytes; func_0017C840 fills it from the arguments and four
   constants, so it is probably the constructor. */
void func_00171260(s32 arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5)
{
    void *p;
    f32 a = 0.1f;
    f32 b = -0.001f;

    if ((p = __nw__FUi(0x30E0)) != 0) {
        func_0017C840(p, arg0, arg2, arg5, arg4, a, b, 0.93f, arg1, 0.015625f, arg3);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171320);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171510);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171760);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171960);

/* Allocates an object of 0xB0 bytes between its two other calls; func_00173180 fills it from two
   zero vectors, a third and seven constants, so it is probably the constructor. */
void func_00171B90(s32 arg0)
{
    Vec vec0;
    Vec vec1;
    Vec vec2;
    void *obj;
    f32 k = 0.999f;

    func_00171760(arg0, &vec0, 0, 1.05f);
    vec0.x = 1.0f;
    vec0.y = 1.0f;
    vec0.z = 0.5f;
    vec0.w = 1.0f;
    vec1.x = 0.0f;
    vec2.x = 0.0f;
    vec1.y = 0.0f;
    vec2.y = 0.0f;
    vec1.z = 0.0f;
    vec2.z = 0.0f;
    obj = __nw__FUi(0xB0);
    if (obj != 0) {
        func_00173180(obj, arg0, &vec1, &vec2, &vec0, 0, 1.0f, 1.07f, k, 2.0f, k, 0.0f, 0.015625f);
    }
    vec0.x = 0.0f;
    vec0.y = 0.3f;
    vec0.z = 1.0f;
    vec0.w = 1.0f;
    func_001711B0(arg0, 0x70000BA0, &vec0, 0x80);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171CC0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171DF0);
