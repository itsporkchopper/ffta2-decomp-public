#include "battle_action.h"

UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext)
{
    return &aiContext->abilityLists[aiContext->workingListBank];
}
