#include "common.h"
#include "game_00/obj90.h"
#include "mw_runtime.h"
#include "game_00/unit_0012AA40.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/obj_006A6B88.h"

extern "C" {

extern s32 D_0069C300;

typedef struct Obj30 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
} Obj30;

typedef struct Obj40 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ union {
        u128 q0;
        s32 i0[4];
    } unk_20;
    /* 0x30 */ Quad unk_30;
} Obj40;

typedef struct Obj50 {
    /* 0x00 */ Obj30 unk_0;
    /* 0x30 */ Quad unk_30;
    /* 0x40 */ Quad unk_40;
} Obj50;

class Sub_0012B260 {
public:
    virtual void m0();
    virtual s32 m1();
    virtual void m2();
};

typedef struct Elem_0012B800 {
    /* 0x00 */ Vec unk_0;
    u8 unk_10[0x4];
    /* 0x14 */ f32 unk_14;
    u8 unk_18[0x8];
} Elem_0012B800;

typedef struct Obj_0012B1F0 {
    u8 unk_00[0x58];
    /* 0x58 */ s32 unk_58;
    u8 unk_5C[0x54];
    /* 0xB0 */ s32 *unk_B0;
    /* 0xB4 */ s32 unk_B4;
    u8 unk_B8[0x10];
    /* 0xC8 */ Elem_0012B800 *unk_C8;
    /* 0xCC */ Sub_0012B260 **unk_CC;
    u8 unk_D0[0x4];
    /* 0xD4 */ Sub_0012B260 **unk_D4;
    /* 0xD8 */ Sub_0012B260 **unk_D8;
    u8 unk_DC[0x14];
    /* 0xF0 */ Obj30 unk_F0;
    /* 0x120 */ Obj40 unk_120;
    /* 0x160 */ Vec unk_160;
    u8 unk_170[0x10];
    /* 0x180 */ Obj50 unk_180;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ f32 unk_1D4;
} Obj_0012B1F0;

void func_0012B6D0(Obj_0012B1F0 *o, s32 i);

extern s32 D_0069C270;

typedef struct Src_0012AF20 {
    s32 unk_0;
    u32 unk_4;
    s32 unk_8;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} Src_0012AF20;

extern s32 D_0069C330;

extern s32 D_0069C510;

typedef struct Obj_0012B0F0 {
    s32 *unk_0;
    u8 unk_4[0x1C];
    void *unk_20;
} Obj_0012B0F0;

struct Obj_0012B260 {
    u8 unk_00[0xB8];
    /* 0xB8 */ u32 count;
    u8 unk_BC[0x10];
    Sub_0012B260 **unk_CC;
};

extern "C" void func_0012B260(Obj_0012B260 *o);

typedef struct Obj_0012B2E0 {
    /* 0x00 */ Obj50 unk_0;
    u8 unk_50[0x4];
    /* 0x54 */ s32 unk_54;
    u8 unk_58[0x8];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    u8 unk_68[0x18];
    /* 0x80 */ Obj40 unk_80;
    /* 0xC0 */ s32 unk_C0;
} Obj_0012B2E0;

extern s32 D_001A09D0;

s32 func_0012B800(Obj_0012B1F0 *o, s32 arg1);

void func_0012B930(Obj_0012B1F0 *o, s32 arg1);

void func_001348F0(Sub_0012B260 *arg0, Obj_0012B2E0 *arg1, s32 *arg2, Obj40 *arg3);

typedef struct Obj_006A6730 {
    u8 pad_0[0x70];
    /* 0x70 */ u64 unk_70;
    u8 pad_78[0x18];
    /* 0x90 */ u8 unk_90;
    u8 pad_91[0x2BF];
    /* 0x350 */ u32 unk_350;
    u8 pad_354[0xC];
    /* 0x360 */ u32 unk_360;
} Obj_006A6730;

typedef struct Obj_0012B4A0 {
    u8 pad_0[0xD4];
    /* 0xD4 */ Sub_0012B260 **unk_D4;
    /* 0xD8 */ Sub_0012B260 **unk_D8;
} Obj_0012B4A0;

extern Obj_006A6730 *D_006A6730;

void func_001269A0(Obj_006A6730 *obj, Sub_0012B260 *arg1, s32 arg2);

void func_001277C0(Obj_006A6730 *obj, s32 arg1);

void func_00127840(Obj_006A6730 *obj, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5);

void func_00127930(Obj_006A6730 *obj, s32 arg1);

void func_00127BA0(Obj_006A6730 *obj);

s32 func_00134520(Sub_0012B260 *arg0, Vec *arg1, Vec *arg2);

s32 func_0012C590(Obj_006A6B88 *arg0, Elem_0012B800 *arg1);

/* Stores a new flag word at 0x360. Copies its bits 12 and 13 to bits 0 and 14 of the
   doubleword at 0x70, and records which of its low four bits changed in bits 4 to 7 of 0x350. */
static inline void inline_0012B4A0(Obj_006A6730 *obj, u32 flags)
{
    obj->unk_90 = 1;
    obj->unk_70 = ((flags & 0x1000) >> 12) | (obj->unk_70 & ~1);
    obj->unk_90 = 1;
    obj->unk_70 = (((flags & 0x2000) >> 13) << 14) | (obj->unk_70 & ~0x4000);
    obj->unk_350 |= ((flags ^ obj->unk_360) & 0xF) << 4;
    obj->unk_360 = flags;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012AA40", func_0012AA40);

s32 **func_0012AE80(s32 **arg0, s16 arg1)
{
    if (arg0 != 0) {
        *arg0 = &D_0069C300;
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

s32 **func_0012AED0(s32 **arg0, s16 arg1)
{
    if (arg0 != 0) {
        *arg0 = &D_0069C330;
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

Obj_0012AF20 *func_0012AF20(Obj_0012AF20 *o, Src_0012AF20 *src)
{
    o->unk_0 = &D_0069C270;
    o->unk_4 = src->unk_0;
    o->unk_8 = src->unk_4;
    o->unk_C = src->unk_8;
    o->unk_10 = src->unk_C;
    o->unk_14 = src->unk_10;
    o->unk_18 = src->unk_14;
    o->unk_1C = src->unk_18;
    o->unk_20 = func_001006F0((s32)((u64)o->unk_8 * 4));
    o->unk_24 = 0;
    o->unk_25 = 0;
    o->unk_26 = 0;
    return o;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012AA40", func_0012AFB0);

Obj_0012B0F0 *func_0012B0F0(Obj_0012B0F0 *o, s16 arg1)
{
    if (o != 0) {
        o->unk_0 = &D_0069C510;
        if (o != 0) {
            o->unk_0 = &D_0069C270;
            __dla__FPv(o->unk_20);
        }
        if (arg1 > 0) {
            __dl__FPv(o);
        }
    }
    return o;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012AA40", func_0012B160);

void func_0012B1F0(Obj_0012B1F0 *o)
{
    s32 i;

    o->unk_D4 = o->unk_D8;
    for (i = o->unk_B4; i > 0; i--) {
        func_0012B6D0(o, o->unk_B0[i]);
    }
}

void func_0012B260(Obj_0012B260 *o)
{
    u32 i;

    for (i = 0; i < o->count; i++) {
        o->unk_CC[i]->m2();
    }
}

/* Copies the object's word at 0xE4 out through arg1. */
void func_0012B2D0(Obj90 *o, s32 *arg1)
{
    *arg1 = o->unk_E4;
}

/* Reads the kind at 0xC0 of arg1. Kind 3: copies its vectors, then calls func_0012B800 with each
   entry of the list until one returns nonzero. Kind 4, when the words at 0x60 and 0x58 are equal:
   copies its values and calls func_0012B930 with every entry. Returns 1 for kind 4 and when a
   kind 3 entry answered, else 0. */
s32 func_0012B2E0(Obj_0012B1F0 *o, Obj_0012B2E0 *arg1)
{
    s32 i;

    switch (arg1->unk_C0) {
    case 3:
        o->unk_F0 = arg1->unk_0.unk_0;
        o->unk_120.unk_30.vec0.x = arg1->unk_0.unk_0.unk_20.vec0.x;
        for (i = o->unk_B4; i > 0; i--) {
            if (func_0012B800(o, o->unk_B0[i]) != 0) {
                arg1->unk_80 = o->unk_120;
                return 1;
            }
        }
        break;
    case 4:
        if (arg1->unk_60 == o->unk_58) {
            func_001348F0(o->unk_CC[arg1->unk_54], arg1, &D_001A09D0, &arg1->unk_80);
            o->unk_180 = arg1->unk_0;
            o->unk_1D4 = arg1->unk_64;
            o->unk_1D0 = arg1->unk_54;
            o->unk_160.x = arg1->unk_80.unk_0.vec0.x;
            o->unk_160.y = arg1->unk_80.unk_0.vec0.y;
            o->unk_160.z = arg1->unk_80.unk_0.vec0.z;
            for (i = o->unk_B4; i > 0; i--) {
                func_0012B930(o, o->unk_B0[i]);
            }
            return 1;
        }
        break;
    }
    return 0;
}

void func_0012B490(void) {
}

/* Sets flag 0x400 in the object D_006A6730 points to, then calls func_001269A0 with each object
   from unk_D8 up to unk_D4. The two func_00127930 calls before the loop probably pair with the
   two func_00127BA0 calls after it. */
void func_0012B4A0(Obj_0012B4A0 *o)
{
    Sub_0012B260 **entry;

    func_00127930(D_006A6730, 0);
    func_00127930(D_006A6730, 5);
    inline_0012B4A0(D_006A6730, D_006A6730->unk_360 | 0x400);
    func_001277C0(D_006A6730, 1);
    func_00127840(D_006A6730, 0, 2, 0, 1, 0.0f);
    for (entry = o->unk_D8; entry != o->unk_D4; entry++) {
        func_001269A0(D_006A6730, *entry, 1);
    }
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012AA40", func_0012B5E0);

/* Walks the word table at 0xB0 from entry i: the low half selects an element for func_0012C590,
   and the walk ends there when it returns 0. The high half is either a flagged index into the
   object table at 0xCC or a count of following entries, each visited in turn. An object whose m1
   returns nonzero is appended to the list at 0xD4. */
void func_0012B6D0(Obj_0012B1F0 *o, s32 i)
{
    u32 word;
    u32 n;

    word = o->unk_B0[i];
    n = (word >> 16) & 0xFFFF;
    if (func_0012C590(D_006A6B88, &o->unk_C8[word & 0xFFFF]) == 0)
        return;
    if (n & 0x8000) {
        n &= ~0x8000;
        func_001269A0(D_006A6730, o->unk_CC[n], 0);
        if (o->unk_CC[n]->m1() != 0) {
            *o->unk_D4 = o->unk_CC[n];
            o->unk_D4++;
        }
    } else {
        while (n != 0) {
            i++;
            n--;
            func_0012B6D0(o, o->unk_B0[i]);
        }
    }
}

/* Probably a walk over a tree packed into the word table at 0xB0: an entry's low half picks an
   element of the table at 0xC8, its high half either counts the child entries that follow it or,
   with bit 0x8000 set, selects an object of the table at 0xCC, which goes to func_00134520. */
s32 func_0012B800(Obj_0012B1F0 *o, s32 arg1)
{
    u32 word;
    s32 count;
    s32 elem;

    word = o->unk_B0[arg1];
    count = (word >> 16) & 0xFFFF;
    elem = word & 0xFFFF;
    if (func_0012E870(&o->unk_F0.unk_0.vec0, &o->unk_C8[elem].unk_0) <= o->unk_C8[elem].unk_14) {
        if (count & 0x8000) {
            o->unk_120.unk_20.i0[1] = count & ~0x8000;
            return func_00134520(o->unk_CC[o->unk_120.unk_20.i0[1]], &o->unk_F0.unk_0.vec0, &o->unk_120.unk_0.vec0);
        }
        while (count != 0) {
            arg1++;
            count--;
            if (func_0012B800(o, o->unk_B0[arg1]) != 0)
                return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012AA40", func_0012B930);

void *func_0012BA70(Obj90 *o) {
    return &o->unk_90;
}

}
