#include "types.h"

extern u32 Battle_GetPrimaryActionUnitList(void *);
extern u32 Battle_GetNextActionUnitEntry(void *, u32);

u32 Battle_CountActionUnitEntries(void *a)
{
    u32 n = 0;
    u32 p = Battle_GetPrimaryActionUnitList(a);
    goto cond;
body:
    n++;
    p = Battle_GetNextActionUnitEntry(a, p);
cond:
    if (p != 0) goto body;
    return n;
}
