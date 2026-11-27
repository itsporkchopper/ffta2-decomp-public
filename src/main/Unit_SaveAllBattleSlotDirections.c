#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern void Unit_SaveBattleSlotDirection();
void Unit_SaveAllBattleSlotDirections(void)
{
    u8 *p = BattleSlot_GetArray();
    s32 i = 0;
    goto cond;
body:
    Unit_SaveBattleSlotDirection(p);
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
