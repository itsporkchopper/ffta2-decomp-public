#include "battle_action.h"

extern s32 Battle_FindAiActionCandidateIndex(UnitAiRuntime *aiContext, s32 candidateIndex, s32 targetUnit, s32 abilityId);

s32 Battle_FindNextAiActionCandidateForUnit(UnitAiRuntime *aiContext, s32 candidateIndex, s32 targetUnit)
{
    return Battle_FindAiActionCandidateIndex(aiContext, candidateIndex + 1, targetUnit, -1);
}
