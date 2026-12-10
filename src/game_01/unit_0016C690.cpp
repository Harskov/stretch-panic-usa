#include "common.h"
#include "game_01/node_006B3700.h"

extern "C" void func_0016C690(void)
{
    s32 i;
    Node *p;

    for (i = 0; i < 0x5F; i++) {
        for (p = D_006B3700[i]; p != 0; p = p->unk_3C) {
            p->m3();
        }
    }
}
