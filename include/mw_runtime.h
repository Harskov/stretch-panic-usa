#ifndef MW_RUNTIME_H
#define MW_RUNTIME_H
#include "common.h"

/* The compiler runtime's storage functions. func_001006F0 hands its argument on to
   __nw__FUi and returns what that returns; arrays freed with __dla__FPv come from it. */

#ifdef __cplusplus
extern "C" {
#endif

void *__nw__FUi(u32 size);
void *func_001006F0(u32 size);
void __dl__FPv(void *p);
void __dla__FPv(void *p);

#ifdef __cplusplus
}
#endif

#endif
