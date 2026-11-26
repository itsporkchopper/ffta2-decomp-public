#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);
extern BOOL func_ov007_02133120(u16 *p, s32 a, s32 lim);

BOOL ClanPub_AreSlotThresholdsMet(u32 *slotEvaluation, u16 *thresholds)
{
    u32 growthStageLimit = Unit_GetProperty(slotEvaluation[0], 0xe);
    return func_ov007_02133120(thresholds, ((u8 *)slotEvaluation)[8], growthStageLimit);
}
