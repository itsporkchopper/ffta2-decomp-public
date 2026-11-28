#include "types.h"
extern u8 *Unit_GetProperty(u32 unit, u32 propertyId);
u32 Unit_GetRecordedBattleOutcomeByte(u32 unit, u32 outcomeByteIndex)
{
    u8 *battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot == 0)
        return 0;
    return (battleSlot + outcomeByteIndex)[0x3c];
}
