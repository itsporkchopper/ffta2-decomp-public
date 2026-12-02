#include "types.h"

extern u32 Battle_GetPrimaryActionUnitList(void *);
extern u32 Battle_GetNextActionUnitEntry(void *, u32);

u32 Battle_GetActionUnitEntryByIndex(void *actionContext, u32 entryIndex)
{
    u32 i = 0;
    u32 unitResultNode = Battle_GetPrimaryActionUnitList(actionContext);
    goto cond;
body:
    if (i == entryIndex) return unitResultNode;
    unitResultNode = Battle_GetNextActionUnitEntry(actionContext, unitResultNode);
    i++;
cond:
    if (unitResultNode != 0) goto body;
    return 0;
}
