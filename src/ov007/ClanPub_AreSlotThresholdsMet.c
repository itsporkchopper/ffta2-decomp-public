#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);
extern BOOL ClanPub_AreCappedThresholdsMet(u16 *p, s32 a, s32 lim);

BOOL ClanPub_AreSlotThresholdsMet(u32 *slotEvaluation, u16 *thresholds)
{
    u32 growthStageLimit = Unit_GetProperty(slotEvaluation[0], 0xe);
    return ClanPub_AreCappedThresholdsMet(thresholds, ((u8 *)slotEvaluation)[8], growthStageLimit);
}
