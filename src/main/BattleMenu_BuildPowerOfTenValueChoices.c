#include "types.h"
extern struct { u32 pad[1]; u32 rootAbilityId; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 messageId, s32 textOutAddress, s32 c);
extern u32 Unit_GetProperty(u32 unit, s32 propertyId);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void BattleMenu_DisableEntry(void *self, s32 choiceIndex);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern s32 UiTextPanel_GetMinimumGroupY(s32 horizontalGroupIndex);
extern void UiWindow_GetOrCreateNumericWindow(s32 displayType, void *configuration);
typedef struct {
    u8 pad0[0x7c];
    u32 unit;
    u8 pad1[0x5c4 - 0x80];
    u32 choiceValues[4];
} BattlePowerOfTenChoiceHostPrefixView;
typedef struct {
    u32 configuredListLayoutMode;
    u8 pad4[0x16 - 4];
    s16 placementOffsetY;
    u8 pad18[0x1a - 0x18];
    u8 configuredVisibleRowCount;
    u8 pad1b[0x20 - 0x1b];
    u32 primaryTitleSelector;
    u8 pad24[0x34 - 0x24];
    u32 extraTextAddress;
} BattlePowerOfTenListConfigPrefixView;
static inline s32 chk(u32 unit, s32 propertyMask)
{
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}
#pragma opt_strength_reduction off
s32 BattleMenu_BuildPowerOfTenValueChoices(BattlePowerOfTenChoiceHostPrefixView *choiceHost, BattlePowerOfTenListConfigPrefixView *listConfiguration, u8 *choiceListData)
{
    struct {
        u32 valueSourceMode;
        u32 localValue;
        u32 placementMode;
        u16 xPlacementOperand;
        u16 yPlacementOperand;
    } numericWindowConfiguration;
    s32 valueChoiceIndex;
    s32 choiceIndex;
    u32 powerOfTenValue;
    u32 v;
    powerOfTenValue = 10;
    choiceIndex = 0;
    v = Unit_GetProperty(choiceHost->unit, 0xe) & 0xff;
    valueChoiceIndex = choiceIndex;
    goto cond;
body:
    {
        u32 unit;
        s32 useUnitPropertyThresholds;
        *(u32 *)(choiceListData + choiceIndex * 4 + 4) = Msg_GetString((u16)(valueChoiceIndex + 0x38c + 0x2000), 0, 0);
        *(u16 *)(choiceListData + choiceIndex * 2 + 0x408) = valueChoiceIndex + 0xa;
        unit = choiceHost->unit;
        useUnitPropertyThresholds = 1;
        if (!chk(unit, 1)) {
            if (!chk(unit, 4)) useUnitPropertyThresholds = 0;
        }
        if (useUnitPropertyThresholds) {
            if (valueChoiceIndex == 1 && v < 0xb) {
                BattleMenu_DisableEntry(choiceHost, choiceIndex);
            } else if (valueChoiceIndex == 2 && v < 0x15) {
                BattleMenu_DisableEntry(choiceHost, choiceIndex);
            } else if (valueChoiceIndex == 3 && v < 0x28) {
                BattleMenu_DisableEntry(choiceHost, choiceIndex);
            }
        } else {
            if (powerOfTenValue > *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc)) BattleMenu_DisableEntry(choiceHost, choiceIndex);
        }
        choiceHost->choiceValues[choiceIndex] = powerOfTenValue;
        powerOfTenValue = powerOfTenValue * 10;
        choiceIndex++;
        valueChoiceIndex++;
    }
cond:
    if (valueChoiceIndex < 4) goto body;
    listConfiguration->configuredListLayoutMode = 2;
    listConfiguration->extraTextAddress = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->configuredVisibleRowCount = choiceIndex > 5 ? 5 : choiceIndex;
    MI_CpuFill8(&numericWindowConfiguration, 0, 0x10);
    numericWindowConfiguration.placementMode = 2;
    numericWindowConfiguration.xPlacementOperand = 0xfff;
    numericWindowConfiguration.yPlacementOperand = UiTextPanel_GetMinimumGroupY(0) + 8;
    UiWindow_GetOrCreateNumericWindow(0, &numericWindowConfiguration);
    listConfiguration->placementOffsetY = listConfiguration->placementOffsetY - 0x10;
    return choiceIndex;
}
