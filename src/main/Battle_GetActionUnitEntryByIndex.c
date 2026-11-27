#include "types.h"

extern u32 func_0207b998(void *);
extern u32 func_0207b9a0(void *, u32);

u32 Battle_GetActionUnitEntryByIndex(void *a, u32 idx)
{
    u32 i = 0;
    u32 p = func_0207b998(a);
    goto cond;
body:
    if (i == idx) return p;
    p = func_0207b9a0(a, p);
    i++;
cond:
    if (p != 0) goto body;
    return 0;
}
