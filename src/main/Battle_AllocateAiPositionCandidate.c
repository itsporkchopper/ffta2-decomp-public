#include "battle_action.h"

UnitAiPositionCandidate *Battle_AllocateAiPositionCandidate(UnitAiRuntime *aiContext)
{
    u32 candidateIndex = aiContext->positionCandidateCount;
    if (candidateIndex >= 0x200) {
        return 0;
    }
    aiContext->positionCandidateCount = candidateIndex + 1;
    return &aiContext->positionCandidates[candidateIndex];
}
