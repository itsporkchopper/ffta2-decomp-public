#include "save_data.h"
#include "obj_window.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct UiSceneMenuTaskContextPrefixView { u8 pad[0xc]; void (*yieldFrames)(u32); } UiSceneMenuTaskContextPrefixView;
typedef struct UiSceneMenuNumericWindowParameters { u32 w[3]; u16 xPlacementOperand; u16 yPlacementOperand; } UiSceneMenuNumericWindowParameters;

extern u8 *SaveData_GetSceneLoadParameters(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiTextPanel_GetMinimumGroupY(s32);
extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, u32 out2);
extern u32 Obj_CreateListWindow(ObjListWindowCreateInfo *config, ObjListWindowRowData *listData);
extern void Obj_SetCurrentById(u32 objectId);
extern void Obj_RequestOpenById(u32 objectId);
extern void Obj_DisableChoiceById(u32 objectId, u32 i);
extern s32 Language_GetLeadingByteOne(void);
extern s32 Language_GetLeadingByteZero(void);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedConsumableEntries(void);
extern void UiWindow_GetOrCreateNumericWindow(u32 z, UiSceneMenuNumericWindowParameters *configuration);
extern u32 Obj_GetStateById(u32 windowId);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void Obj_RequestCloseById(u32 windowId);
extern s32 Obj_GetSelectedItemById(u32 objectId);
extern void Obj_DestroyById(u32 *objectIdInOut);

s32 Obj_RunSceneMenuChoiceList(UiSceneMenuTaskContextPrefixView *taskContext, u16 initialChoiceId)
{
    SaveSceneLoadParameters *sceneLoadParameters;
    ObjListWindowCreateInfo listParameters;
    ObjListWindowRowData choiceData;
    UiSceneMenuNumericWindowParameters numericWindowParameters;
    u32 listWindowId;
    s32 selectedChoiceId;
    u8 choiceCount;
    s32 choiceIndex;

    sceneLoadParameters = (SaveSceneLoadParameters *)SaveData_GetSceneLoadParameters();
    selectedChoiceId = -1;
    MI_CpuFill8(&listParameters, 0, 0x4c);
    listParameters.primaryTitleSelector = 0;
    listParameters.secondaryTitleSelector = 0;
    MI_CpuFill8(&choiceData, 0, 0x510);
    listParameters.widthMode = 1;
    listParameters.transitionMode = 1;
    listParameters.placementCornerMode = 3;
    listParameters.xOffsetPixels = 0;
    listParameters.yOffsetPixels = UiTextPanel_GetMinimumGroupY(0) - 0xd4;
    choiceData.primaryTexts[0] = Msg_GetString(0x23c4, 0, 0);
    choiceData.rowItemIds[0] = 0;
    choiceData.primaryTexts[1] = Msg_GetString(0x2399, 0, 0);
    choiceData.rowItemIds[1] = 1;
    choiceData.primaryTexts[2] = Msg_GetString((u16)(sceneLoadParameters->queuedActionMode != 0 ? 0x23c7 : 0x239a), 0, 0);
    choiceData.rowItemIds[2] = 2;
    choiceData.primaryTexts[3] = Msg_GetString(0x2348, 0, 0);
    choiceData.rowItemIds[3] = 3;
    choiceData.primaryTexts[4] = Msg_GetString(0x23d4, 0, 0);
    choiceData.rowItemIds[4] = 4;
    choiceCount = 5;
    choiceData.rowCount = choiceCount;
    listParameters.visibleRowCount = choiceCount;
    listParameters.initialChoice = 0;
    listParameters.preferredSelectionRow = 0;
    listParameters.primaryTitleSelector = 7;
    listParameters.minimumWidthPixels = 0x48;
    choiceIndex = 0;
    goto cond;
body:
    if (initialChoiceId == choiceData.rowItemIds[choiceIndex]) {
        listParameters.initialChoice = choiceIndex;
        goto out;
    }
    choiceIndex++;
cond:
    if (choiceIndex < choiceData.rowCount) goto body;
out:
    listWindowId = Obj_CreateListWindow(&listParameters, &choiceData);
    Obj_SetCurrentById(listWindowId);
    Obj_RequestOpenById(listWindowId);
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartTextRequested == 0) Obj_DisableChoiceById(listWindowId, 0);
    if (Language_GetLeadingByteOne() != 0) Obj_DisableChoiceById(listWindowId, 1);
    if (Language_GetLeadingByteZero() != 0) Obj_DisableChoiceById(listWindowId, 1);
    if (Language_GetLeadingByteOne() != 0) Obj_DisableChoiceById(listWindowId, 2);
    if (Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedConsumableEntries() == 0) Obj_DisableChoiceById(listWindowId, 4);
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
