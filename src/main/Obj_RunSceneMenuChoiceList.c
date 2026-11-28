#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct UiSceneMenuTaskContextPrefixView { u8 pad[0xc]; void (*yieldFrames)(u32); } UiSceneMenuTaskContextPrefixView;
typedef struct UiSceneMenuChoiceDataView {
    u8 choiceCount; u8 p1[3]; u32 choiceTextAddresses[5]; u8 pad[0x3f0]; u16 choiceIds[5]; u8 pad2[0xfe];
} UiSceneMenuChoiceDataView;
typedef struct UiSceneMenuListParameters {
    u32 f0; u32 widthMode; u32 placementMode; u32 placementAnchorMode; u32 f10; u16 xPlacementOperand; u16 yPlacementOperand; u8 pad18[2];
    u8 visibleRowCount; u8 initialChoiceIndex; u8 preferredCursorRow; u8 pad1d[3]; u32 f20; u32 f24; u8 pad28[0x10];
    u8 minimumWidthPixels; u8 pad39[0x13];
} UiSceneMenuListParameters;
typedef struct F { u32 lo : 12; s32 f : 1; u32 rest : 19; } F;
typedef struct UiSceneMenuLoadParametersPrefixView { u8 pad[0x11]; u8 thirdChoiceLabelVariant; } UiSceneMenuLoadParametersPrefixView;
typedef struct UiSceneMenuNumericWindowParameters { u32 w[3]; u16 xPlacementOperand; u16 yPlacementOperand; } UiSceneMenuNumericWindowParameters;

extern UiSceneMenuLoadParametersPrefixView *SaveData_GetSceneLoadParameters(void);
extern F *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiTextPanel_GetMinimumGroupY(s32);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
extern u32 Obj_CreateListWindow(UiSceneMenuListParameters *b, UiSceneMenuChoiceDataView *a);
extern void Obj_SetCurrentById(u32 h);
extern void Obj_RequestOpenById(u32 h);
extern void Obj_DisableChoiceById(u32 h, u32 f);
extern s32 Language_GetLeadingByteOne(void);
extern s32 Language_GetLeadingByteZero(void);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedCategorySevenEntries(void);
extern void UiWindow_GetOrCreateNumericWindow(u32 z, UiSceneMenuNumericWindowParameters *q);
extern u32 Obj_GetStateById(u32 h);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void Obj_RequestCloseById(u32 h);
extern s32 Obj_GetSelectedItemById(u32 h);
extern void Obj_DestroyById(u32 *h);

s32 Obj_RunSceneMenuChoiceList(UiSceneMenuTaskContextPrefixView *taskContext, u16 initialChoiceId)
{
    UiSceneMenuLoadParametersPrefixView *sceneLoadParameters;
    UiSceneMenuListParameters listParameters;
    UiSceneMenuChoiceDataView choiceData;
    UiSceneMenuNumericWindowParameters numericWindowParameters;
    u32 listWindowId;
    s32 selectedChoiceId;
    u8 choiceCount;
    s32 choiceIndex;

    sceneLoadParameters = SaveData_GetSceneLoadParameters();
    selectedChoiceId = -1;
    MI_CpuFill8(&listParameters, 0, 0x4c);
    listParameters.f20 = 0;
    listParameters.f24 = 0;
    MI_CpuFill8(&choiceData, 0, 0x510);
    listParameters.widthMode = 1;
    listParameters.placementMode = 1;
    listParameters.placementAnchorMode = 3;
    listParameters.xPlacementOperand = 0;
    listParameters.yPlacementOperand = UiTextPanel_GetMinimumGroupY(0) - 0xd4;
    choiceData.choiceTextAddresses[0] = Msg_GetString(0x23c4, 0, 0);
    choiceData.choiceIds[0] = 0;
    choiceData.choiceTextAddresses[1] = Msg_GetString(0x2399, 0, 0);
    choiceData.choiceIds[1] = 1;
    choiceData.choiceTextAddresses[2] = Msg_GetString((u16)(sceneLoadParameters->thirdChoiceLabelVariant != 0 ? 0x23c7 : 0x239a), 0, 0);
    choiceData.choiceIds[2] = 2;
    choiceData.choiceTextAddresses[3] = Msg_GetString(0x2348, 0, 0);
    choiceData.choiceIds[3] = 3;
    choiceData.choiceTextAddresses[4] = Msg_GetString(0x23d4, 0, 0);
    choiceData.choiceIds[4] = 4;
    choiceCount = 5;
    choiceData.choiceCount = choiceCount;
    listParameters.visibleRowCount = choiceCount;
    listParameters.initialChoiceIndex = 0;
    listParameters.preferredCursorRow = 0;
    listParameters.f20 = 7;
    listParameters.minimumWidthPixels = 0x48;
    choiceIndex = 0;
    goto cond;
body:
    if (initialChoiceId == choiceData.choiceIds[choiceIndex]) {
        listParameters.initialChoiceIndex = choiceIndex;
        goto out;
    }
    choiceIndex++;
cond:
    if (choiceIndex < choiceData.choiceCount) goto body;
out:
    listWindowId = Obj_CreateListWindow(&listParameters, &choiceData);
    Obj_SetCurrentById(listWindowId);
    Obj_RequestOpenById(listWindowId);
    if (SaveData_GetSecondaryBlockThunk()->f == 0) Obj_DisableChoiceById(listWindowId, 0);
    if (Language_GetLeadingByteOne() != 0) Obj_DisableChoiceById(listWindowId, 1);
    if (Language_GetLeadingByteZero() != 0) Obj_DisableChoiceById(listWindowId, 1);
    if (Language_GetLeadingByteOne() != 0) Obj_DisableChoiceById(listWindowId, 2);
    if (Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedCategorySevenEntries() == 0) Obj_DisableChoiceById(listWindowId, 4);
    MI_CpuFill8(&numericWindowParameters, 0, 0x10);
    numericWindowParameters.w[2] = 0;
    numericWindowParameters.xPlacementOperand = 0xfff;
    numericWindowParameters.yPlacementOperand = 0xfff;
    UiWindow_GetOrCreateNumericWindow(0, &numericWindowParameters);
    for (;;) {
        switch (Obj_GetStateById(listWindowId)) {
        case 7:
            UiWindow_RequestDefaultNumericWindowClose();
            Obj_RequestCloseById(listWindowId);
            selectedChoiceId = Obj_GetSelectedItemById(listWindowId);
            break;
        case 9:
            selectedChoiceId = -1;
            UiWindow_RequestDefaultNumericWindowClose();
            Obj_RequestCloseById(listWindowId);
            break;
        case 5:
            Obj_DestroyById(&listWindowId);
            break;
        case 6:
            return selectedChoiceId;
        }
        taskContext->yieldFrames(1);
    }
}
