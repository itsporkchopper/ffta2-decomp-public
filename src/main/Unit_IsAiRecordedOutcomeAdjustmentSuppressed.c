#include "types.h"
extern u8 Unit_GetRecordedBattleOutcomeByte(u32 a, u32 b);
BOOL Unit_IsAiRecordedOutcomeAdjustmentSuppressed(u32 a)
{
    return (Unit_GetRecordedBattleOutcomeByte(a, 3) & 0x20) != 0;
}
