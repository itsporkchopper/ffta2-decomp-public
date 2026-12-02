#include "types.h"

extern void *BattleSlot_FindBySelectionPolicy(s32 selector);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 propertyId);

u32 Battle_FindUnitBySelectionPolicy(s32 selector)
{
    return BattleSlot_GetProperty(BattleSlot_FindBySelectionPolicy(selector), 0x4a);
}
