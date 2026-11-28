#include "types.h"
extern u32 Battle_GetCurrentAiActionList(u32 aiContext);
extern u32 Battle_FindAiAbilityUnitRecordInList(u32 actionList, u32 abilityId, u32 targetUnit);
u32 Battle_FindAiAbilityUnitRecord(u32 aiContext, u32 abilityId, u32 targetUnit)
{
    return Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList(aiContext), abilityId, targetUnit);
}
