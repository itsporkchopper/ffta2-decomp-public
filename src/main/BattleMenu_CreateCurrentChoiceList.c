#include "types.h"
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 UiTextPanel_GetStateById(s32 panelId);
extern void UiTextPanel_Show(s32 horizontalGroupIndex, s32 panelId, s32 messageId, s32 verticalSlotIndex);
extern void UiTextPanel_SetNormalBrightnessById(s32 panelId, s32 normalBrightnessEnabled);
extern u32 Obj_CreateListWindow(void *listConfiguration, u8 *choiceListData);
extern void Obj_DisableChoiceById(u32 objectId, s32 choiceIndex);
extern void Obj_SetCancelKeyMaskById(u32 objectId, s32 cancelKeyMask);
extern void Obj_SetCurrentById(u32 objectId);
extern s32 BitArray_Test(u8 *bitArray, s32 bitIndex);
extern s32 (*const gBattleMenuChoiceBuilders[])(void *self, void *w, u8 *b);
extern struct { u16 rememberedChoiceValue; u16 p; } gBattleMenuFirstRememberedChoiceValue[];
extern struct { u8 rememberedChoiceDisplayRow; u8 p[3]; } gBattleMenuFirstRememberedChoiceDisplayRow[];
typedef struct {
    u8 pad0[0x5ac];
    u32 f5ac;
    u8 pad1[0x7de - 0x5b0];
    u16 h7de;
} Dummy;
typedef struct {
    u8 pad0[0x84];
    u32 f84;
    u8 pad1[0x5ac - 0x88];
    u32 f5ac;
    u8 pad2[0x7de - 0x5b0];
    u16 h7de;
    u16 pad7e0;
} S;
typedef struct {
    u8 pad0[0x7e0];
    u32 lo : 8;
    u32 choiceTypeIndex : 7;
} BattleChoiceTypeIndexView;
typedef struct {
    u32 configuredListLayoutMode;
    u32 configuredWidthMode;
    u32 configuredTransitionMode;
    u32 placementCornerMode;
    u32 configuredFrameStyle;
    u16 placementOffsetX;
    s16 placementOffsetY;
    u8 pad18[3];
    u8 configuredInitialChoice;
    u8 preferredSelectionRow;
    u8 pad1d[3];
    u32 primaryTitleSelector;
    u32 secondaryTitleSelector;
    u8 pad28[0x38 - 0x28];
    u8 b38;
    u8 pad39[0x48 - 0x39];
    union {
        u32 w;
        struct { u32 f0 : 1; } b;
    } w48;
} BattleChoiceListCreationConfigView;
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 BattleMenu_CreateCurrentChoiceList(u8 *choiceHostBytes, s32 flag)
{
    s32 initialChoiceIndex;
    s32 choiceTypeIndex;
    u8 *choiceListData;
    u8 *choiceHost;
    s32 r6;
    BattleChoiceListCreationConfigView listConfiguration;
    s32 rememberedDisplayRow;
    s32 i;
    s32 additionalPanelState;
    s32 choiceCount;
    s32 panelState;
    r6 = 0xb0;
    choiceHost = choiceHostBytes;
    choiceListData = choiceHost + 0x88;
    MI_CpuFill8(&listConfiguration, 0, 0x4c);
    listConfiguration.primaryTitleSelector = 0;
    listConfiguration.secondaryTitleSelector = 0;
    MI_CpuFill8(choiceListData, 0, 0x510);
    choiceListData[0x50c] |= 2;
    *(u32 *)(choiceListData + 0x508) = 5;
    listConfiguration.configuredWidthMode = 1;
    listConfiguration.configuredTransitionMode = 1;
    listConfiguration.placementCornerMode = 3;
    panelState = UiTextPanel_GetStateById(0x10);
    if (panelState == 0 || panelState >= 5) {
        UiTextPanel_Show(0, 0x10, 0x233b, 0);
    }
    if (((BattleChoiceTypeIndexView *)choiceHost)->choiceTypeIndex == 0) {
        additionalPanelState = UiTextPanel_GetStateById(0x20);
        if (additionalPanelState == 0 || additionalPanelState >= 5) {
            UiTextPanel_Show(0, 0x20, 0x23a4, 1);
            UiTextPanel_SetNormalBrightnessById(0x20, (*(u32 *)(choiceHost + 0x5ac) & 1) != 0);
            r6 = 0xa0;
        }
    }
    listConfiguration.placementOffsetX = 0;
    listConfiguration.placementOffsetY = r6 - 0xc4;
    choiceCount = gBattleMenuChoiceBuilders[((BattleChoiceTypeIndexView *)choiceHost)->choiceTypeIndex](choiceHost, &listConfiguration, choiceListData);
    if (flag == 0) listConfiguration.w48.b.f0 = 1;
    listConfiguration.w48.w |= 0xe;
    *(u16 *)(choiceHost + 0x7de) = choiceCount;
    initialChoiceIndex = 0;
    rememberedDisplayRow = 0;
    choiceListData[0] = choiceCount;
    i = 0;
    goto c1;
b1:
    {
        r6 = ((BattleChoiceTypeIndexView *)choiceHost)->choiceTypeIndex;
        if (*(u16 *)(choiceListData + i * 2 + 0x408) == gBattleMenuFirstRememberedChoiceValue[r6].rememberedChoiceValue) {
            initialChoiceIndex = i & 0xff;
            rememberedDisplayRow = gBattleMenuFirstRememberedChoiceDisplayRow[r6].rememberedChoiceDisplayRow;
            goto d1;
        }
        i++;
    }
c1:
    if (i < choiceCount) goto b1;
d1:
    listConfiguration.configuredInitialChoice = initialChoiceIndex;
    i = 0x48;
    listConfiguration.preferredSelectionRow = rememberedDisplayRow;
    listConfiguration.b38 = i;
    *(u32 *)(choiceHost + 0x84) = Obj_CreateListWindow(&listConfiguration, choiceListData);
    i = 0;
    goto c2;
b2:
    if (BitArray_Test(choiceHost + 0x3c4 + 0x400, i) != 0) Obj_DisableChoiceById(*(u32 *)(choiceHost + 0x84), i & 0xff);
    i++;
c2:
    if (i < choiceCount) goto b2;
    choiceTypeIndex = ((BattleChoiceTypeIndexView *)choiceHost)->choiceTypeIndex;
    if (choiceTypeIndex != 0xc && choiceTypeIndex != 0xb && choiceTypeIndex != 6) goto other;
    Obj_SetCancelKeyMaskById(*(u32 *)(choiceHost + 0x84), 2);
    goto fin;
other:
    Obj_SetCancelKeyMaskById(*(u32 *)(choiceHost + 0x84), 0x102);
fin:
    Obj_SetCurrentById(*(u32 *)(choiceHost + 0x84));
    return 1;
}
