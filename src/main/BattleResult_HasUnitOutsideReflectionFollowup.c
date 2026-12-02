#include "battle_action.h"
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(u32 actionResultNode);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(u32 actionResultNode, BattleUnitResult *n);
s32 BattleResult_HasUnitOutsideReflectionFollowup(u32 actionResultNode, u32 unit)
{
    s32 previousEntryReflected = 0;
    BattleUnitResult *unitResult = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto cond;
body:
    if (previousEntryReflected == 0 && unitResult->unit == unit) return 1;
    if (unitResult->reflectionRequested) previousEntryReflected = 1; else previousEntryReflected = 0;
    unitResult = Battle_GetNextActionUnitEntry(actionResultNode, unitResult);
cond:
    if (unitResult != 0) goto body;
    return 0;
}
