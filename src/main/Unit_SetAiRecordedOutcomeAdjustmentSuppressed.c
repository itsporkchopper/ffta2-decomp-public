#include "types.h"
extern u8 *Unit_GetProperty(u32 unit, u32 propertyId);
void Unit_SetAiRecordedOutcomeAdjustmentSuppressed(u32 unit, s32 suppressed)
{
    u8 *battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot == 0)
        return;
    battleSlot[0x3f] &= ~0x20;
    if (suppressed != 0)
        battleSlot[0x3f] |= 0x20;
}
