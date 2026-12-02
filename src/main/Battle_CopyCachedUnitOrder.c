#include "battle_context.h"

#pragma opt_strength_reduction off

extern s32 abs(s32 x);
extern BattleContext *Battle_GetContext(void);

void Battle_CopyCachedUnitOrder(s32 *unitsOut, s32 startIndex, s32 unitCount)
{
    s32 i = 0;
    s32 leadingZeroCount;
    if (startIndex < 0) {
        leadingZeroCount = abs(startIndex);
        goto c0;
b0:
        unitsOut[i] = 0;
        i++;
c0:
        if (i < leadingZeroCount) goto b0;
    }
    if (startIndex < 0) startIndex = 0;
    goto cond;
body:
    unitsOut[i] = Battle_GetContext()->actorManager.unitOrder[startIndex];
    startIndex++;
    i++;
cond:
    if (i < unitCount && startIndex < 0x18) goto body;
}
