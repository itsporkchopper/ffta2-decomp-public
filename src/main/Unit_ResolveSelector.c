#include "types.h"
extern u32 Battle_FindUnitBySelectionPolicy(s32 selector);
extern u32 Battle_FindUnitBySelector(s32 selector);
extern u32 Battle_GetUnitBySlotIndex(s32 slotNumber);
extern u32 Battle_GetContextUnit(void);
extern u32 Battle_FindUnitByTemplate(s32 templateId);
u32 Unit_ResolveSelector(u32 selector)
{
    if (selector >= 0xf8) return Battle_FindUnitBySelectionPolicy(selector);
    if (selector >= 0xc0) return Battle_FindUnitBySelector(selector);
    if (selector >= 0x80) return Battle_GetUnitBySlotIndex((u8)(selector - 0x80) + 1);
    if (selector >= 0x7f) return Battle_GetContextUnit();
    return Battle_FindUnitByTemplate(selector);
}
