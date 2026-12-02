#include "battle_action.h"

UnitAiPositionCandidate *Battle_GetAiPositionCandidate(UnitAiRuntime *aiRuntime, s32 candidateIndex)
{
    if (aiRuntime->positionCandidateCount <= candidateIndex) {
        return 0;
    }
    return &aiRuntime->positionCandidates[candidateIndex];
}
