#include "common.h"
#include "game_01/obj2F8.h"
#include "obj_006A6730.h"
#include "game_01/node_006B3700.h"

extern "C" {

void func_0016C780(void) {
}

extern "C" {
extern s32 *D_006B3580[];
void func_0016C790(s32 arg0, s32 arg1, s32 arg2);
}

// For each slot from arg1 to arg2 that holds a list: set or clear bit 0x800 of the
// shared object's word at +0x360 by whether D_006B3580 has an entry for the slot, then
// call the third virtual member of every element of the list.
void func_0016C790(s32 arg0, s32 arg1, s32 arg2)
{
    s32 i;

    for (i = arg1; i <= arg2; i++) {
        Node *p = D_006B3700[i];
        s32 *entry = D_006B3580[i];

        if (p != 0) {
            if (entry != 0) {
                func_00125D20(D_006A6730, 0, entry);
                inline_00178990(D_006A6730, D_006A6730->flags_360 | 0x800);
            } else {
                inline_00178990(D_006A6730, D_006A6730->flags_360 & ~0x800);
            }
            for (; p != 0; p = p->next) {
                p->m2();
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016C780", func_0016C980);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016C780", func_0016CA40);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016C780", func_0016CE60);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016C780", func_0016CF10);

void func_0016D0D0(Obj2F8 *arg0)
{
    func_0016E4D0(arg0, &arg0->unk_190, arg0->unk_DC, arg0->unk_D4, 0);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016C780", func_0016D0F0);

}
