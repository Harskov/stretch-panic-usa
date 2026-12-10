#include "common.h"

class Sub {
public:
    virtual ~Sub();
};

struct Obj {
    unsigned char pad[0xB0];
    Sub *unk_B0;
};

extern "C" void func_00159EE0(Obj *arg0);

void func_00159EE0(Obj *arg0)
{
    delete arg0->unk_B0;
}
