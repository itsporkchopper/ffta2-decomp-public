#include "battle_action.h"

extern BattleUnitResult *Battle_GetPrimaryActionUnitList(u32 actionResultNode);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(u32 actionResultNode, BattleUnitResult *unitResultNode);

u32 BattleVisual_BuildFlaggedActionUnitMask(u32 actionResultNode)
{
    u32 flaggedUnitMask = 0;
    u32 i = 0;
    BattleUnitResult *unitResult = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto cond;
    body:
    {
        if (unitResult->reflectionRequested) flaggedUnitMask |= 1 << i;
        unitResult = Battle_GetNextActionUnitEntry(actionResultNode, unitResult);
        i++;
    }
    cond:
    if (unitResult != 0) goto body;
    return flaggedUnitMask;
}
