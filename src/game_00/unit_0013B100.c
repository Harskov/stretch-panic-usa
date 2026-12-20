#include "common.h"
#include "game_00/unit_0013B1F0.h"

extern void *__nw__FUi(u32 size);

void func_00136CA0(void *, Obj_00135570 **, Obj_00135570 **, f32, f32);

void *func_0013B100(void)
{
    void *obj;

    if ((obj = __nw__FUi(0x78)) != 0) {
        func_00136CA0(obj, &D_006A6D00->unk_100, &D_006A6D00->unk_104[6], -240.0f, -144.0f);
    }
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013B100", func_0013B160);

void *func_0013B190(void)
{
    void *obj;

    if ((obj = __nw__FUi(0x78)) != 0) {
        func_00136CA0(obj, &D_006A6D00->unk_100, &D_006A6D00->unk_104[6], 240.0f, 144.0f);
    }
    return obj;
}
