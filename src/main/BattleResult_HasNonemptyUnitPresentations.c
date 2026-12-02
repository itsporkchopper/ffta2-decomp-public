#include "battle_action.h"
#pragma opt_strength_reduction off
s32 BattleResult_HasNonemptyUnitPresentations(BattleUnitResult *p)
{
    volatile BattleUnitResult *o = (volatile BattleUnitResult *)p;
    s32 i = 0;
    goto cond;
body:
    if ((p->steps[i].presentationFlags & 0x80) == 0) return 1;
    i++;
cond:
    if (i < o->presentationCount) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
