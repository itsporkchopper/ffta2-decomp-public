#include "battle_action.h"

extern s32 Battle_FindAiActionCandidateIndex(UnitAiRuntime *aiContext, s32 candidateIndex, s32 targetUnit, s32 abilityId);

s32 Battle_FindNextAiActionCandidateByAbility(UnitAiRuntime *aiContext, s32 previousCandidateIndex, s32 abilityId)
{
    return Battle_FindAiActionCandidateIndex(aiContext, previousCandidateIndex + 1, 0, abilityId);
}
