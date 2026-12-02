#include "types.h"

extern s32 ClanPub_GetUnitEvaluationComparisonValue(u32 unit);

u8 ClanPub_GetMemberSlotEvaluationComparisonByte(u32 unit)
{
    return ClanPub_GetUnitEvaluationComparisonValue(unit);
}
