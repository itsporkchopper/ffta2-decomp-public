#include "battle_action.h"
#pragma opt_strength_reduction off

s32 BattleResult_PassesAbilityLearningStepGate(BattleUnitResult *s)
{
    s32 i;
    if (s->relocationDestinationPresent) return 1;
    i = 0;
    goto cond;
body:
    if (s->steps[i].presentationFlags & 0x80) return 0;
    i++;
cond:
    if (i < ((volatile BattleUnitResult *)s)->presentationCount) goto body;
    return 1;
}
