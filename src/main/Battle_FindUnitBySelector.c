#include "types.h"

extern void *BattleSlot_FindByUnitSelector(s32 id);
extern u32 BattleSlot_GetProperty(void *r, s32 id);

u32 Battle_FindUnitBySelector(s32 id)
{
    return BattleSlot_GetProperty(BattleSlot_FindByUnitSelector(id), 0x4a);
}
