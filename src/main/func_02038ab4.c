#include "types.h"

extern void *func_020389a8(s32);
extern u32 func_02039440(void *, s32);

u32 func_02038ab4(s32 a, s32 b)
{
    void *p = func_020389a8(a);
    if (p == 0) return 0;
    return func_02039440(p, b);
}
