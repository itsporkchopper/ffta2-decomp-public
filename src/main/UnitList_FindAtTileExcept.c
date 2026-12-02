#pragma opt_propagation off
#include "types.h"

extern u32 Unit_GetBattleSlotProperty(void *, s32);

void *UnitList_FindAtTileExcept(void **units, s32 unitCount, s32 tileX, s32 tileY, void *skip)
{
    void *s;
    s32 i;
    u8 x;
    u8 y;
    i = 0;
    goto cond;
body:
    if (units[i] != (s = skip)) {
        x = Unit_GetBattleSlotProperty(units[i], 0x2e);
        y = Unit_GetBattleSlotProperty(units[i], 0x2f);
        if (tileX == x && tileY == y) {
            return units[i];
        }
    }
    i++;
cond:
    if (i < unitCount) goto body;
    return 0;
}
