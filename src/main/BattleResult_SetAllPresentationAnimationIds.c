#include "battle_action.h"
#pragma opt_strength_reduction off
void BattleResult_SetAllPresentationAnimationIds(BattleUnitResult *o, u16 v)
{
    s32 i = 0;
    goto cond;
body:
    o->steps[i].presentationAnimationId = v;
    i++;
cond:
    if (i < o->presentationCount) goto body;
}
#pragma opt_strength_reduction reset
