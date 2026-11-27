#include "types.h"

extern u32 Battle_GetPrimaryActionUnitList(void *);
extern u32 Battle_GetNextActionUnitEntry(void *, u32);

u32 Battle_GetActionUnitEntryByIndex(void *a, u32 idx)
{
    u32 i = 0;
    u32 p = Battle_GetPrimaryActionUnitList(a);
    goto cond;
body:
    if (i == idx) return p;
    p = Battle_GetNextActionUnitEntry(a, p);
    i++;
cond:
    if (p != 0) goto body;
    return 0;
}
