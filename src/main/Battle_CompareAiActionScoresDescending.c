#include "battle_action.h"
s32 Battle_CompareAiActionScoresDescending(AiActionCandidate **leftCandidateEntry, AiActionCandidate **rightCandidateEntry)
{
    AiActionCandidate *leftCandidate = *leftCandidateEntry;
    AiActionCandidate *rightCandidate = *rightCandidateEntry;
    if (leftCandidate == rightCandidate) return 0;
    if (leftCandidate->score > rightCandidate->score) return -1;
    if (leftCandidate->score < rightCandidate->score) return 1;
    if (leftCandidate->averageHitChance > rightCandidate->averageHitChance) return -1;
    if (leftCandidate->averageHitChance < rightCandidate->averageHitChance) return 1;
    return 0;
}
