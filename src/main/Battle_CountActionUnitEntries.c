#include "types.h"

extern u32 Battle_GetPrimaryActionUnitList(void *);
extern u32 Battle_GetNextActionUnitEntry(void *, u32);

u32 Battle_CountActionUnitEntries(void *actionResultNode)
{
    u32 primaryUnitResultCount = 0;
    u32 unitResultNode = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto cond;
body:
    primaryUnitResultCount++;
    unitResultNode = Battle_GetNextActionUnitEntry(actionResultNode, unitResultNode);
cond:
    if (unitResultNode != 0) goto body;
    return primaryUnitResultCount;
}
