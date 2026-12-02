#include "battle_action.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
void Battle_MoveUnitDisplacementMarkToFinalStep(BattleUnitResult *unitResultNode)
{
    s32 i;
    s32 last;
    s32 displacementMarkFound;
    i = displacementMarkFound = 0;
    last = unitResultNode->presentationCount - 1;
    goto cond;
body:
    if (*(u16 *)((u8 *)&unitResultNode->steps[0].presentationFlags + i * 0x38) & 0x400) displacementMarkFound = 1;
    *(u16 *)((u8 *)&unitResultNode->steps[0].presentationFlags + i * 0x38) &= ~0x400;
    i++;
cond:
    if (i < last) goto body;
    if (displacementMarkFound != 0) {
        unitResultNode->steps[last].presentationFlags |= 0x400;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
