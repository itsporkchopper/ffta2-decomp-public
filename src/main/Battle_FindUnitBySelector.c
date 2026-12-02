#include "types.h"

extern void *BattleSlot_FindByUnitSelector(s32 selector);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 propertyId);

u32 Battle_FindUnitBySelector(s32 selector)
{
    return BattleSlot_GetProperty(BattleSlot_FindByUnitSelector(selector), 0x4a);
}
