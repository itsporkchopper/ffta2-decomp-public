#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *, s32);
extern void Unit_MarkAdjacentTileFlagCodes(void *);

void Unit_MarkAllBattleSlotAdjacentTileCodes(void)
{
    u8 *p = BattleSlot_GetArray();
    s32 i = 0;
    goto cond;
body:
    Unit_MarkAdjacentTileFlagCodes(BattleSlot_GetProperty(p, 0x4a));
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
