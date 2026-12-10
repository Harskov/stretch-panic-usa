#include "common.h"

class Sub {
public:
    virtual ~Sub();
};

struct Obj {
    unsigned char pad[0x114];
    Sub *unk_114;
};

extern "C" void func_0015D4E0(Obj *arg0);

void func_0015D4E0(Obj *arg0)
{
    delete arg0->unk_114;
}
