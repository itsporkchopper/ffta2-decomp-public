#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f6;
    u16 f4pad;
} X;

typedef struct {
    u8 f0;
    u8 pad1[2];
    u8 selectedContentCode;
    u8 selectionResultCode;
    u8 pad5;
    u16 selectedContentId;
    u8 pad8[0x450];
    s32 f458;
    s32 compositePageSelectionAddress;
} CompositeGridFlowModelPrefixView;

typedef struct {
    u32 f0;
    u32 f4;
    CompositeGridFlowModelPrefixView *flowModel;
} CompositeGridFlowRegistryPrefixView;

typedef struct {
    u8 pad[0x7c];
    u8 flowState;
    u8 flowResultCode;
    u8 pad7e[2];
    s32 b0 : 1;
    s32 compositeRefreshPending : 1;
    u8 pad84[0x18];
    s32 compositeMenu;
    s32 entryGrid;
} CompositeGridFlowControllerPrefixView;

typedef struct {
    u8 resultCode;
    u8 contentCode;
    u16 contentId;
} CompositeGridSelectionResultView;

extern CompositeGridFlowRegistryPrefixView gMenuWidgetGridContentFlowObject;

extern s32 MenuWidget_TryReadContentSelectionResult(s32, CompositeGridSelectionResultView *);
extern void MenuWidget_TryCopyCompositePageSelection(s32, void *);
extern void MenuWidget_RequestGridObjectTreeClose(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern s32 MenuWidget_CanProcessEntryGridInput(s32);
extern s32 MenuWidget_IsCompositeContentRefreshIdle(s32);
extern void MenuWidget_SetCompositeInputEnabled(s32, s32);
extern s32 MenuWidget_CanChangeCompositeEntry(s32);
extern u32 MenuWidget_ReadGridEntryCycleInput(CompositeGridFlowControllerPrefixView *);
extern s32 MenuWidget_GetEntryGridDisplayCode(s32, u32);
extern void MenuWidget_ReconfigureCompositeMenu(s32, s32, u32, void *);
extern void MenuWidget_TrySelectGridEntryById(s32, u32);
extern void Sound_PlayMenuEffect(s32);

s32 MenuWidget_ProcessCompositeGridSelection(CompositeGridFlowControllerPrefixView *flowController)
{
    CompositeGridSelectionResultView selectionResult;
    u16 compositePageSelection;
    u32 nextEntryId;
    s32 entryDisplayCode;
    if (MenuWidget_TryReadContentSelectionResult(flowController->compositeMenu, &selectionResult) != 0) {
        gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = selectionResult.resultCode;
        gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = selectionResult.contentCode;
        gMenuWidgetGridContentFlowObject.flowModel->selectedContentId = selectionResult.contentId;
        MenuWidget_TryCopyCompositePageSelection(flowController->compositeMenu, (u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x458);
        if (selectionResult.resultCode == 5) {
            gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress = (s32)((u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x458);
            MenuWidget_RequestGridObjectTreeClose(flowController->entryGrid);
            flowController->flowResultCode = 1;
            Graphics_RequestScreenFade(1, 3, 0x10, 0);
        } else {
            gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress = 0;
        }
        return 0x14;
    }
    if (MenuWidget_CanProcessEntryGridInput(flowController->entryGrid) == 0) return 0;
    if (flowController->compositeRefreshPending != 0) {
        if (MenuWidget_IsCompositeContentRefreshIdle(flowController->compositeMenu) == 0) return 0;
        MenuWidget_SetCompositeInputEnabled(flowController->compositeMenu, 1);
        flowController->compositeRefreshPending = 0;
    } else {
        if (MenuWidget_CanChangeCompositeEntry(flowController->compositeMenu) == 0) return 0;
        nextEntryId = MenuWidget_ReadGridEntryCycleInput(flowController);
        if (nextEntryId == 0xffff) return 0;
        MenuWidget_TryCopyCompositePageSelection(flowController->compositeMenu, &compositePageSelection);
        entryDisplayCode = MenuWidget_GetEntryGridDisplayCode(flowController->entryGrid, nextEntryId);
        MenuWidget_SetCompositeInputEnabled(flowController->compositeMenu, 0);
        MenuWidget_ReconfigureCompositeMenu(flowController->compositeMenu, entryDisplayCode, nextEntryId, &compositePageSelection);
        flowController->compositeRefreshPending = 1;
        MenuWidget_TrySelectGridEntryById(flowController->entryGrid, nextEntryId);
        Sound_PlayMenuEffect(8);
    }
    return 0;
}
