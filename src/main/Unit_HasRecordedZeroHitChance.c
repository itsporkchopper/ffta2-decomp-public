#include "types.h"
extern u8 Unit_GetRecordedBattleOutcomeByte(u32 unit, u32 outcomeByteIndex);
BOOL Unit_HasRecordedZeroHitChance(u32 unit)
{
    return (Unit_GetRecordedBattleOutcomeByte(unit, 3) & 0x40) != 0;
}
