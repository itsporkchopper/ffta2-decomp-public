#include "types.h"
extern u8 *Unit_GetProperty(u32 unit, u32 propertyId);
void Unit_RecordAiFilterModeOneReclassificationBlock(u32 unit)
{
    u8 *battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot != 0)
        battleSlot[0x3f] |= 0x2;
}
