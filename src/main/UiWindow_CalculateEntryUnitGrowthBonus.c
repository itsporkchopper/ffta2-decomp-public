#pragma opt_lifetimes off
#include "types.h"
extern u32 BattleSlot_GetProperty(void *, u32);
extern s32 MenuWidget_GetEntryResultBonusSelector(void);
u16 UiWindow_CalculateEntryUnitGrowthBonus(s32 growthGain, void *battleSlot)
{
    u32 baseBonus;
    u32 scaledGain;
    s32 selectorBonus;
    s32 selectorTenths;
    u32 scalePercent;
    if (battleSlot == 0) return 0;
    baseBonus = BattleSlot_GetProperty(battleSlot, 0x3b);
    if (growthGain == 0) return baseBonus;
    scaledGain = 0;
    scalePercent = BattleSlot_GetProperty(battleSlot, 0x35);
    if (scalePercent != 0) {
        scaledGain = (growthGain * 0x14) / 100;
        scaledGain = (scaledGain * scalePercent) / 100;
        if (scaledGain == 0) scaledGain = 1;
    }
    selectorBonus = 0;
    selectorTenths = 0;
    switch (MenuWidget_GetEntryResultBonusSelector()) {
    case 0x36: selectorTenths = 1; break;
    case 0x37: selectorTenths = 2; break;
    case 0x38: selectorTenths = 3; break;
    }
    if (selectorTenths != 0) {
        selectorBonus = (growthGain * selectorTenths) / 10;
        if (selectorBonus == 0) selectorBonus = 1;
    }
    {
        s32 totalBonus = baseBonus + scaledGain;
        totalBonus = totalBonus + selectorBonus;
        if (totalBonus > 0x3e7) totalBonus = 0x3e7;
        return totalBonus;
    }
}
