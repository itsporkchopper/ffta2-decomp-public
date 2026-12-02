#include "battle_action.h"
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern AiActionCandidate *Battle_FindAiAbilityUnitRecordInList(AiActionList *actionList, u32 abilityId, u32 targetUnit);
AiActionCandidate *Battle_FindAiAbilityUnitRecord(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit)
{
    return Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList(aiContext), abilityId, targetUnit);
}
