#include "clan_pub.h"

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern BOOL ClanPub_AreCappedThresholdsMet(u16 *thresholds, s32 adjustment, s32 lim);

BOOL ClanPub_AreSlotThresholdsMet(ClanPubSlotEvaluation *slotEvaluation, u16 *thresholds)
{
    u32 growthStageLimit = Unit_GetProperty(slotEvaluation->unit, 0xe);
    return ClanPub_AreCappedThresholdsMet(thresholds, slotEvaluation->evaluationValue, growthStageLimit);
}
