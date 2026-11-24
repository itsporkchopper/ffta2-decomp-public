#include "types.h"

extern void *BattleSlot_FindBySelectionPolicy(s32 id);
extern u32 BattleSlot_GetProperty(void *r, s32 id);

u32 Battle_FindUnitBySelectionPolicy(s32 id)
{
    return BattleSlot_GetProperty(BattleSlot_FindBySelectionPolicy(id), 0x4a);
}
