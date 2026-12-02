#include "types.h"

extern void *BattleSlot_GetByOneBasedIndex(s32 slotNumber);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 propertyId);

u32 Battle_GetUnitBySlotIndex(s32 slotNumber)
{
    return BattleSlot_GetProperty(BattleSlot_GetByOneBasedIndex(slotNumber), 0x4a);
}
