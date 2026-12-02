#pragma opt_lifetimes off
#include "ui_object.h"
typedef struct { s32 maximumBonusSelected : 1; s32 hideBonusDisplay : 1; s32 rest : 30; } UiUnitGrowthResultControlBitsView;
typedef struct { u16 pulseCountdown; u8 imageElementTableIndex; u8 pad; } UiPulsingImageOpacityStateView;
typedef struct { u8 pad[0x14]; u8 b14; } UiUnitGrowthResultUnitPrefixView;
typedef struct {
    u8 pad[0x80];
    UiUnitGrowthResultUnitPrefixView *unit;
    u8 pad84;
    u8 unitResultIndex;
    u8 pad86;
    u8 growthGain;
    u16 growthBonus;
    UiPulsingImageOpacityStateView pulsingImageStates[3];
    u8 pad96[2];
    UiUnitGrowthResultControlBitsView resultFlags;
} UiUnitGrowthResultApplicationView;
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetVisibleWithChildren(UiElement *element, u32 visible);
extern void UiNumber_SetValue(UiElement *element, u32 formatFlags, u32 value);
extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern void UiText_SetMessage(UiElement *element, u32 messageId, u32 b);
extern void Unit_AddGrowthProgress(void *unit, u32 progress);
void UiWindow_ApplyAndDisplayUnitGrowthResults(UiUnitGrowthResultApplicationView *window)
{
    u8 *pulseStateByteBase;
    s32 nextPulseIndex;
    u32 r5;
    s32 pulseIndex;
    UiElement *element;
    u32 initialDisplayedGrowthStage;
    if (window->resultFlags.maximumBonusSelected != 0) {
        UiUnitGrowthResultUnitPrefixView *unit = window->unit;
        if (unit->b14 < 0x14) unit->b14++;
        element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0);
        pulseIndex = 0;
        goto c;
    b:
        pulseStateByteBase = (u8 *)window + 0x8a;
        nextPulseIndex = pulseIndex + 1;
        window->pulsingImageStates[pulseIndex].pulseCountdown = nextPulseIndex * 12;
        *(u16 *)(pulseStateByteBase + (pulseIndex << 2)) += window->unitResultIndex;
        window->pulsingImageStates[pulseIndex].imageElementTableIndex = (pulseIndex + window->unitResultIndex) % 3;
        pulseIndex = nextPulseIndex;
    c:
        if (pulseIndex < 3) goto b;
    } else {
        element = UiElement_FindById(&((UiObj *)window)->elementStorage, 8);
    }
    UiElement_SetVisibleWithChildren(element, 0);
    r5 = (u16)Unit_GetProperty(window->unit, 9);
    UiText_SetMessage(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x2a), r5, 0);
    UiNumber_SetValue(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x1a), 0, window->growthGain);
    if (window->resultFlags.hideBonusDisplay != 0) {
        UiElement_SetVisibleWithChildren(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x1d), 0);
    } else {
        UiNumber_SetValue(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x36), 0, window->growthBonus);
        element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x1e);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x1f);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x20);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
    }
    initialDisplayedGrowthStage = Unit_GetProperty(window->unit, 0xe) & 0xff;
    if (initialDisplayedGrowthStage > 0x63) initialDisplayedGrowthStage = 0x63;
    UiNumber_SetValue(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x22), 0, initialDisplayedGrowthStage);
    Unit_AddGrowthProgress(window->unit, window->growthGain + window->growthBonus);
    r5 = Unit_GetProperty(window->unit, 0xe) & 0xff;
    if ((s32)r5 > (s32)initialDisplayedGrowthStage) {
        if (r5 > 0x63) r5 = 0x63;
        UiNumber_SetValue(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x3a), 0, r5);
        element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x26);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x27);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        *(u32 *)&window->resultFlags |= 4;
        return;
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x25), 0);
}
