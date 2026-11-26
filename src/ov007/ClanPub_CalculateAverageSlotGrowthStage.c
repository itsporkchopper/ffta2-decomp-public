#include "types.h"

typedef struct ClanPubUnitSlotAccess { u32 unit; u32 b; u32 c; } ClanPubUnitSlotAccess;
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 _u32_div_f(u32 a, u32 b);

#pragma opt_strength_reduction off
u8 ClanPub_CalculateAverageSlotGrowthStage(ClanPubUnitSlotAccess *slots)
{
    u32 growthStageSum;
    u8 nonzeroSlotCount;
    s32 slotIndex;
    slotIndex = growthStageSum = nonzeroSlotCount = 0;
    goto cond;
body:
    if (slots[slotIndex].unit != 0) {
        growthStageSum += Unit_GetProperty(slots[slotIndex].unit, 0xe);
        nonzeroSlotCount++;
    }
    slotIndex++;
cond:
    if (slotIndex < 6) goto body;
    return _u32_div_f(growthStageSum, nonzeroSlotCount);
}
#pragma opt_strength_reduction reset
