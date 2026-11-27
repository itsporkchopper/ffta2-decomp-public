#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern void Unit_RemoveFromBattleWithActor();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
void Battle_RemoveAllUnits(void)
{
    u8 *p;
    u32 h;
    s32 i;
    p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    h = BattleSlot_GetProperty(p, 0x4a);
    if (!z6(h)) Unit_RemoveFromBattleWithActor(h);
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
