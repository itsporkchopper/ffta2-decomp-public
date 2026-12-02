#include "battle_action.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

s16 BattleResult_SumPresentationValueChanges(BattleUnitResult *o, s16 *b)
{
    s32 i;
    s16 sum;
    s32 j;
    i = sum = 0;
    *b = sum;
    goto cond;
body:
    if ((o->steps[i].presentationFlags & 1) == 0) goto next;
    if ((o->steps[i].presentationFlags & 8) == 0) goto next;
    if ((o->steps[i].presentationFlags & 6) == 0) goto next;
    j = 0;
    goto cond2;
body2:
    if (o->steps[i].values[j].valueChannel == 1) {
        if (o->steps[i].values[j].valueOperation == 1) sum = sum + o->steps[i].values[j].valueMagnitude;
        if (o->steps[i].values[j].valueOperation == 2) sum = sum - o->steps[i].values[j].valueMagnitude;
    }
    if (o->steps[i].values[j].valueChannel == 2) {
        if (o->steps[i].values[j].valueOperation == 1) *b = *b + o->steps[i].values[j].valueMagnitude;
        if (o->steps[i].values[j].valueOperation == 2) *b = *b - o->steps[i].values[j].valueMagnitude;
    }
    j++;
cond2:
    if (j < o->steps[i].valueCount) goto body2;
next:
    i++;
cond:
    if (i < o->presentationCount) goto body;
    return sum;
}
