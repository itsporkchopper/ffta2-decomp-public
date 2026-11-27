#include "types.h"
extern u32 Unit_GetBattleSlotProperty(void *a, s32 b);
extern u32 Battle_GetUnitBySlotIndex(u32 a);
u32 Unit_GetSecondBattleRelationPartner(void *o)
{
    u8 v = Unit_GetBattleSlotProperty(o, 0x43);
    if (v == 0) return 0;
    return Battle_GetUnitBySlotIndex(v);
}
