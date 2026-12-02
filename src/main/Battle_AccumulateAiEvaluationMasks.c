#include "battle_action.h"
typedef struct { u8 pad[0x10]; u32 unitFlagRemovalBits[3]; u32 unitFlagAdditionBits[3]; u32 pad2; } AbilityEffectResultView;
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Battle_AccumulateAiEvaluationMasks(AiActionCandidate *candidate, AbilityEffectResultView *effectResults, s32 resultCount)
{
    s32 i;
    u32 j;
    i = 0;
    goto c0;
b0:
    j = 0;
    goto c1;
b1:
    candidate->unitFlagAdditionMask[j] |= effectResults[i].unitFlagAdditionBits[j];
    j++;
c1:
    if (j < 3) goto b1;
    j = 0;
    goto c2;
b2:
    candidate->unitFlagRemovalMask[j] |= effectResults[i].unitFlagRemovalBits[j];
    j++;
c2:
    if (j < 3) goto b2;
    i++;
c0:
    if (i < resultCount) goto b0;
}
