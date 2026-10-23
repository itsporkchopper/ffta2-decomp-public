#include "types.h"

extern void *func_02038ab4(s32, s32);
extern u32 func_0203a14c(void *, s32, s32, s32);

u32 func_02038b00(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    void *p = func_02038ab4(a, b);
    if (p == 0) return 0;
    return func_0203a14c(p, c, d, e);
}
