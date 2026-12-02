#include "clan_pub.h"

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 _u32_div_f(u32 a, u32 b);

#pragma opt_strength_reduction off
u8 ClanPub_CalculateAverageSlotGrowthStage(ClanPubEntryEvaluation *evaluation)
{
    u32 growthStageSum;
    u8 nonzeroSlotCount;
    s32 slotIndex;
    slotIndex = growthStageSum = nonzeroSlotCount = 0;
    goto cond;
body:
    if (evaluation->slots[slotIndex].unit != 0) {
        growthStageSum += Unit_GetProperty(evaluation->slots[slotIndex].unit, 0xe);
        nonzeroSlotCount++;
    }
    slotIndex++;
cond:
    if (slotIndex < CLAN_PUB_SLOT_COUNT) goto body;
    return _u32_div_f(growthStageSum, nonzeroSlotCount);
}
#pragma opt_strength_reduction reset
