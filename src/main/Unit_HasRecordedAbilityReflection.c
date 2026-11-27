#include "types.h"
extern u8 Unit_GetRecordedBattleOutcomeByte(u32 a, u32 b);
BOOL Unit_HasRecordedAbilityReflection(u32 a)
{
    return (Unit_GetRecordedBattleOutcomeByte(a, 3) & 0x4) != 0;
}
