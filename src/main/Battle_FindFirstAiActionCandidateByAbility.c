#include "battle_action.h"

extern s32 Battle_FindAiActionCandidateIndex(UnitAiRuntime *aiContext, s32 candidateIndex, s32 targetUnit, s32 abilityId);

s32 Battle_FindFirstAiActionCandidateByAbility(UnitAiRuntime *aiContext, s32 abilityId)
{
    return Battle_FindAiActionCandidateIndex(aiContext, 0, 0, abilityId);
}
