#include "types.h"

extern u32 func_0207b998(void *);
extern u32 func_0207b9a0(void *, u32);

u32 Battle_CountActionUnitEntries(void *a)
{
    u32 n = 0;
    u32 p = func_0207b998(a);
    goto cond;
body:
    n++;
    p = func_0207b9a0(a, p);
cond:
    if (p != 0) goto body;
    return n;
}
