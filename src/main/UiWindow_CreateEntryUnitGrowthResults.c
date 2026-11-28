#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { s32 b0 : 1; s32 rest : 31; } Fs;
typedef struct { u32 maximumBonusSelected : 1; u32 hideBonusDisplay : 1; u32 rest : 30; } UiEntryGrowthResultParameterFlags;
typedef struct {
    u32 unit;
    u8 unitResultCount;
    u8 unitResultIndex;
    u8 resultCode;
    u8 growthGain;
    u16 growthBonus;
    u16 pada;
    UiEntryGrowthResultParameterFlags resultFlags;
    u32 layoutDataAddress;
} UiEntryUnitGrowthResultParameters;
typedef struct { u8 pad[4]; u8 battleSlotIndexPlusOne; } UiEntryGrowthUnitSlotPrefixView;
typedef struct { u8 pad[0xc]; u8 growthBonusScalePercent; u8 pad2[0xf]; u8 baseGrowthBonus; } UiEntryGrowthBonusSlotPrefixView;
typedef struct {
    u8 pad[0x1c];
    s16 rectX;
    s16 rectY;
    u16 rectWidth;
    u16 rectHeight;
} UiEntryGrowthResultRectPrefixView;
typedef struct {
    u8 pad[0x80];
    u16 entryId;
    u8 pad82[2];
    u8 resultCode;
    u8 baseGrowthGain;
    u8 unitResultCount;
    u8 pad87[5];
    Fs f8c;
    u8 pad90[4];
    UiEntryGrowthResultRectPrefixView *unitResultChildren[6];
    u32 layoutDataAddress;
} UiEntryGrowthResultsBuildWindowPrefixView;
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern s32 UnitList_CollectUnits(s32 collectionMode, s32 selectionArgument, void *unitsOut, s32 requestedUnitLimit);
extern u32 UiWindow_CalculateEntryUnitGrowthGain(u32 baseGrowthGain, u32 unit, u32 resultCode, s32 d);
extern UiEntryGrowthBonusSlotPrefixView *Unit_GetProperty(void *unit, u32 propertyId);
extern u16 UiWindow_CalculateEntryUnitGrowthBonus(u32 growthGain, void *battleSlot);
extern s32 SaveData_GetByteVariable(u32 variableId);
extern void SaveData_SetByteVariable(u32 variableId, u32 value);
extern UiEntryGrowthResultRectPrefixView *UiWindow_CreateUnitGrowthResult(UiEntryUnitGrowthResultParameters *parameters);
static inline BOOL fl8(u32 unit)
{
    return ((u32)Unit_GetProperty((void *)unit, 8) & 0x800) != 0;
}
void UiWindow_CreateEntryUnitGrowthResults(UiEntryGrowthResultsBuildWindowPrefixView *window)
{
    UiEntryUnitGrowthResultParameters unitResultParameters[6];
    u32 entryUnits[6];
    u32 bonusSelectionUnits[6];
    u32 battleSlotIndexPlusOne;
    UiEntryGrowthBonusSlotPrefixView *battleSlot;
    UiEntryGrowthResultRectPrefixView *resultChild;
    u32 unit;
    u32 maximumSelectedBonus;
    s32 unitResultIndex;
    UiEntryUnitGrowthResultParameters *resultParameters;
    s32 savedBonusVariableId;
    s32 bonusSelectionUnitCount;
    s32 bonusSelectionIndex;
    MI_CpuFill8(unitResultParameters, 0, 0x78);
    window->unitResultCount = UnitList_CollectUnits(1, window->entryId, entryUnits, 6);
    bonusSelectionUnitCount = UnitList_CollectUnits(4, 0, bonusSelectionUnits, 6) & 0xff;
    maximumSelectedBonus = 0;
    unitResultIndex = 0;
    goto c1;
b1:
    unit = entryUnits[unitResultIndex];
    resultParameters = &unitResultParameters[unitResultIndex];
    resultParameters->unit = unit;
    resultParameters->unitResultCount = window->unitResultCount;
    resultParameters->unitResultIndex = unitResultIndex;
    resultParameters->resultCode = window->resultCode;
    resultParameters->resultFlags.hideBonusDisplay = window->f8c.b0;
    resultParameters->layoutDataAddress = window->layoutDataAddress;
    resultParameters->growthGain = UiWindow_CalculateEntryUnitGrowthGain(window->baseGrowthGain, unit, window->resultCode, window->f8c.b0);
    battleSlot = Unit_GetProperty((void *)unit, 1);
    if (battleSlot != 0) {
        resultParameters->growthBonus = UiWindow_CalculateEntryUnitGrowthBonus(resultParameters->growthGain, battleSlot);
        battleSlot->baseGrowthBonus = 0;
        battleSlot->growthBonusScalePercent = 0;
    }
    if (fl8(unit) && (battleSlotIndexPlusOne = ((UiEntryGrowthUnitSlotPrefixView *)unit)->battleSlotIndexPlusOne) != 0) {
        resultParameters->growthBonus = resultParameters->growthBonus + SaveData_GetByteVariable((u16)(battleSlotIndexPlusOne + 0x194));
    }
    bonusSelectionIndex = 0;
    goto c2;
b2:
    if (unit == bonusSelectionUnits[bonusSelectionIndex]) {
        resultParameters->resultFlags.maximumBonusSelected = 1;
        if (resultParameters->growthBonus > maximumSelectedBonus) maximumSelectedBonus = resultParameters->growthBonus;
        goto d2;
    }
    bonusSelectionIndex++;
c2:
    if (bonusSelectionIndex < bonusSelectionUnitCount) goto b2;
d2:
    unitResultIndex++;
c1:
    if (unitResultIndex < window->unitResultCount) goto b1;
    savedBonusVariableId = 0x195;
    goto c3;
b3:
    SaveData_SetByteVariable((u16)savedBonusVariableId, 0);
    savedBonusVariableId++;
c3:
    if (savedBonusVariableId <= 0x195 + 0x11) goto b3;
    unitResultIndex = 0;
    goto c4;
b4:
    resultParameters = &unitResultParameters[unitResultIndex];
    if (((s32)(*(u32 *)&resultParameters->resultFlags << 31) >> 31) != 0) {
        if (resultParameters->growthBonus < maximumSelectedBonus) *(u32 *)&resultParameters->resultFlags &= ~1;
    }
    unitResultIndex++;
c4:
    if (unitResultIndex < window->unitResultCount) goto b4;
    unitResultIndex = 0;
    goto c5;
b5:
    resultChild = UiWindow_CreateUnitGrowthResult(&unitResultParameters[unitResultIndex]);
    window->unitResultChildren[unitResultIndex] = resultChild;
    if (unitResultIndex % 2 != 0) {
        resultChild->rectX = resultChild->rectX + resultChild->rectWidth;
    }
    if (unitResultIndex >= 2) {
        resultChild->rectY = resultChild->rectHeight * (unitResultIndex / 2) + resultChild->rectY;
    }
    unitResultIndex++;
c5:
    if (unitResultIndex < window->unitResultCount) goto b5;
}
