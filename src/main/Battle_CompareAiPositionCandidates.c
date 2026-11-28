#include "types.h"

typedef struct { u8 pad[7]; u8 randomTieBreakKey; } AiPositionCandidateTieBreakView;

extern s32 Battle_CompareAiTileCandidatesByPrimaryMode(AiPositionCandidateTieBreakView *leftCandidate, AiPositionCandidateTieBreakView *rightCandidate);
extern s32 Battle_CompareAiTileCandidatesBySecondaryMode(AiPositionCandidateTieBreakView *leftCandidate, AiPositionCandidateTieBreakView *rightCandidate);

s32 Battle_CompareAiPositionCandidates(AiPositionCandidateTieBreakView *leftCandidate, AiPositionCandidateTieBreakView *rightCandidate)
{
    u32 leftTieBreakKey, rightTieBreakKey;
    s32 comparisonResult = Battle_CompareAiTileCandidatesByPrimaryMode(leftCandidate, rightCandidate);
    if (comparisonResult == 0) {
        comparisonResult = Battle_CompareAiTileCandidatesBySecondaryMode(leftCandidate, rightCandidate);
    }
    if (comparisonResult != 0) {
        return comparisonResult;
    }
    rightTieBreakKey = rightCandidate->randomTieBreakKey;
    leftTieBreakKey = leftCandidate->randomTieBreakKey;
    if (leftTieBreakKey > rightTieBreakKey) {
        return -1;
    }
    if (leftTieBreakKey < rightTieBreakKey) {
        return 1;
    }
    return comparisonResult;
}
