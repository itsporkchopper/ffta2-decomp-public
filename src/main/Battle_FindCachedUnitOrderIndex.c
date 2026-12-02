#include "battle_context.h"

#pragma opt_strength_reduction off

extern s32 abs(s32 x);
extern BattleContext *Battle_GetContext(void);

s32 Battle_FindCachedUnitOrderIndex(s32 unit, s32 start)
{
    s32 i, cachedUnit;
    if (start < 0) i = 0;
    else i = start;
    goto cond;
body:
    cachedUnit = Battle_GetContext()->actorManager.unitOrder[i];
    if (cachedUnit == unit) {
        if (start < 0) i += abs(start);
        return i;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return -1;
}
