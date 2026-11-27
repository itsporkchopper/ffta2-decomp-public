#include "types.h"

extern s32 Unit_IsType34(void);
extern s32 func_0209877c(s32, s32);

s32 func_02098938(s32 a)
{
    s32 r = Unit_IsType34();
    if (r == 0) return r;
    if (func_0209877c(a, 1)) return 1;
    if (func_0209877c(a, 2)) return 1;
    if (func_0209877c(a, 3)) return 1;
    if (func_0209877c(a, 0)) return 1;
    return 0;
}
