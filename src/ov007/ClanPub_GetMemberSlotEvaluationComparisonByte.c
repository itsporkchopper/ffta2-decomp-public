#include "types.h"

extern s32 ClanPub_GetUnitEvaluationComparisonValue(u32 a);

u8 ClanPub_GetMemberSlotEvaluationComparisonByte(u32 a)
{
    return ClanPub_GetUnitEvaluationComparisonValue(a);
}
