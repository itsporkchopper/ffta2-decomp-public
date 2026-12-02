#include "types.h"

extern void *BattleSlot_FindByUnitTemplate(s32 templateId);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 propertyId);

u32 Battle_FindUnitByTemplate(s32 templateId)
{
    return BattleSlot_GetProperty(BattleSlot_FindByUnitTemplate(templateId), 0x4a);
}
