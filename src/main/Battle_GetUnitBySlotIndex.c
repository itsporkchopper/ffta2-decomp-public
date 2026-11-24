#include "types.h"

extern void *BattleSlot_GetByOneBasedIndex(s32 id);
extern u32 BattleSlot_GetProperty(void *r, s32 id);

u32 Battle_GetUnitBySlotIndex(s32 id)
{
    return BattleSlot_GetProperty(BattleSlot_GetByOneBasedIndex(id), 0x4a);
}
