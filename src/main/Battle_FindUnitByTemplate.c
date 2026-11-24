#include "types.h"

extern void *BattleSlot_FindByUnitTemplate(s32 id);
extern u32 BattleSlot_GetProperty(void *r, s32 id);

u32 Battle_FindUnitByTemplate(s32 id)
{
    return BattleSlot_GetProperty(BattleSlot_FindByUnitTemplate(id), 0x4a);
}
