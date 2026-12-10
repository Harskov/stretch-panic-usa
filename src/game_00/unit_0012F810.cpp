#include "common.h"

#include "game_00/obj_0012FB30.h"

extern "C" {

typedef struct Obj_0012FB30 {
    u8 unk_0[0xC];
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

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012F810", func_0012F810);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012F810", func_0012F9C0);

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
