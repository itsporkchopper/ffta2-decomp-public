#include "pad.h"
#include "resource_load_descriptor.h"
#include "entry_data.h"
#include "menu_widget_flow.h"

typedef struct {
    u32 field00;
    u32 field04;
    s32 taskState;
} MenuWidgetCompositeListOverlayTask;

typedef struct {
    u32 messageCode;
} MenuWidgetGridContentFlowMessage;

typedef struct {
    MenuWidgetGridContentFlowController *controller;
    u32 elementsHidden;
    MenuWidgetGridContentFlowModel *flowModel;
} MenuWidgetGridContentFlowRegistry;

// linker-alias: gMenuWidgetCompositeListElementsHidden gMenuWidgetGridContentFlowObject 4 .bss
// linker-alias: gMenuWidgetCompositeListState gMenuWidgetGridContentFlowObject 8 .bss
MenuWidgetGridContentFlowRegistry gMenuWidgetGridContentFlowObject;
extern u8 gMenuWidgetGridContentFlowLayoutKeyStorage[];
extern u8 gMenuWidgetGridContentFlowLayoutLoadKeyStorage[];
extern u8 gMenuWidgetGridContentItemSelectionLayoutLoadKeyStorage[];
extern u8 gMenuWidgetCompositeListHelpLayoutKeyStorage[];
extern u8 gMenuWidgetGridContentFlowInitialStatePrefix[];
extern u32 gUiWindowSharedHelpLayoutResource;

extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern s32 ItemSelect_CreateWindow(s32, s32);
extern s32 ItemSelect_PollAndDestroyClosedWindow(s32);
extern s32 ItemSelect_TryConsumeResult(s32, void *);
extern s32 MenuWidget_CanChangeCompositeEntry(s32);
extern s32 MenuWidget_CanProcessEntryGridInput(s32);
extern s32 MenuWidget_CreateCompositeMenu(u8, u16, void *, s32);
extern s32 MenuWidget_CreateEntryGrid(void *, s32);
extern s32 MenuWidget_CreateIndexedMessageHost(u8);
extern s32 MenuWidget_CreateListSelectionHost(u8, MenuWidgetListSelectionWorkspace *, s32);
extern s32 MenuWidget_CreateValueChoiceHost(u8, MenuWidgetGridContentChoiceList *);
extern s32 MenuWidget_DestroyGridObjectWhenClosed(s32);
extern s32 MenuWidget_DestroyIfClosed(s32);
extern s32 MenuWidget_DestroyObjectWhenClosed(s32);
extern s32 MenuWidget_GetEntryGridDisplayCode(s32, u32);
extern s32 MenuWidget_IsCompositeContentRefreshIdle(s32);
extern s32 MenuWidget_IsGridObjectReady(s32);
extern s32 MenuWidget_TryGetIndexedMessageHostResult(s32, void *);
extern s32 MenuWidget_TryReadContentSelectionResult(s32 menu, void *resultOut);
extern s32 MenuWidget_TryReadEntryGridResult(s32, void *);
extern s32 MenuWidget_TryReadValueChoiceHostResult(s32, void *);
extern s32 ResourceLoad_GetFilePayloadByKey(s32, void *);
extern s32 UiWindow_DestroyChoiceHostIfClosed(s32);
extern u32 MenuWidget_CollectFilteredEntryIdsThunk(u32, void *, u32);
extern u32 MenuWidget_GetCurrentGridCellEntryId(s32);
extern u32 MenuWidget_GetEntryGridOrder(u32);
extern u32 MenuWidget_GetListPresetVisibleRowCount(u8);
extern u32 MenuWidget_GetNextGridEntryId(s32);
extern u32 MenuWidget_GetPreviousGridEntryId(s32);
extern u32 MenuWidget_GetStoredGridEntryId(s32);
extern u8 gMenuWidgetGridContentFlowSelectorByChoiceType[];
extern u8 gMenuWidgetGridContentItemSelectionLayoutKeyStorage[];
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern void ItemSelect_RequestCloseTree(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuWidget_BuildGridContentChoiceAvailability(MenuWidgetGridContentChoiceList *);
extern void MenuWidget_CloseTree(s32);
extern void MenuWidget_CopyGridSelectionAndScroll(s32, MenuWidgetGridSelectionAndScroll *);
extern void MenuWidget_CopyListSelectionSnapshot(s32, MenuWidgetListSelectionSnapshot *);
extern void MenuWidget_Dismiss(s32);
extern void MenuWidget_MapTouchHitToPadInput(s32, u16 *, u16 *, s32);
extern void MenuWidget_ReconfigureCompositeMenu(s32, s32, u32, void *);
extern void MenuWidget_RequestGridDetailsHidden(s32, s32);
extern void MenuWidget_RequestGridObjectTreeClose(s32);
extern void MenuWidget_RequestIndexedMessageHostClose(s32);
extern void MenuWidget_RequestValueChoiceHostClose(s32);
extern void MenuWidget_SetCompositeInputEnabled(s32, s32);
extern void MenuWidget_SetEntryGridMaskedIconsVisible(s32, s32);
extern void MenuWidget_SetVariantSelector(s32);
extern void MenuWidget_TryCopyCompositePageSelection(s32, void *);
extern void MenuWidget_TrySelectGridEntryById(s32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void *UiObj_Create(void *objectStorage, u32 size, u32 handlerAddress, void *initMessage);
extern void UiObj_RequestDestroy(u32);
extern void UiObj_SetRect(MenuWidgetGridContentFlowController *, s32, s32, u32, u32);
extern void UiObj_ShowTree(MenuWidgetGridContentFlowController *);
extern void UiObj_Destroy(u32);
extern s32 Stub_ReturnZero(MenuWidgetGridContentFlowController *, u32);
extern void MenuWidget_SetResourceSource(u32);
extern void MenuWidget_SetEntryFlowMode(u32);
extern void ItemSelect_SetSelectionConfirmationSuppressed(u32);
extern void MenuWidget_RefreshAllEntryConditionStates(void);
extern s32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32);
extern void ResourceLoad_RequestDestroy(u32);
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void EventScript_SetOverlayLoadHandshakeState(u32);
extern s32 EventScript_IsQueueActive(void);
extern void EventScript_StartQueuedModeScript(u32);
extern void Overlay_LoadSlot(u32);
extern void Overlay_UnloadCurrent(void);
extern u32 UiLayout_Load(void *, u32);
extern s32 MsgGroup_GetLoadState(u32);
extern void Msg_LoadGroup(u32, u32, u32);
extern void MsgGroup_Unload(u32);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiResource_FreeLoadedData(u32);
extern void UiTextPanel_AcquireGroup(void);
extern void UiTextPanel_ReleaseGroup(void);
extern void *Mem_AllocFromHeap(u32, u32, u32, u32);
extern void Mem_Free(void *);
extern void MI_CpuCopy8(void *, void *, u32);
extern u16 *Scene_GetPreviousState(void);
extern void Graphics_SetNextScreenFadeSuppressed(u32, u32);
extern s32 MenuGraphics_BeginSharedSubDisplaySetup(void);
extern void MenuGraphics_StartSubDisplayMessageTransition(u32);
extern s32 MenuGraphics_PollSharedResourceFadeIn(void);
extern s32 MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask(void);
extern void ClanPub_Create(u32, void *);
extern u8 ClanPub_GetCloseStatus(void);
extern void ClanPub_CopySnapshot(void *);
extern void ClanPub_DestroyIfClosed(void);

#pragma opt_common_subs off
s32 MenuWidget_CanStepCompositeListSelection(const void *flowController)
{
    u32 entryIdBuffer;
    u8 choiceValue;
    MenuWidgetGridContentFlowModel *flowModel;
    if (flowController == 0) return 0;
    flowModel = gMenuWidgetGridContentFlowObject.flowModel;
    choiceValue = flowModel->choiceValue;
    if (choiceValue == 0) goto L1;
    if (choiceValue == 1) goto L2;
    if (choiceValue != 3) goto Lend;
L1:
    if (flowModel->listSelection.recordCount == 0) return 0;
    if (gMenuWidgetGridContentFlowObject.flowModel->listSelection.records[gMenuWidgetGridContentFlowObject.flowModel->listSelection.selectedRecordIndex].valueCount >= 2) return 1;
    goto Lend;
L2:
    if (MenuWidget_CollectFilteredEntryIdsThunk(0x40000000, &entryIdBuffer, 2) >= 2) return 1;
Lend:
    return 0;
}
#pragma opt_common_subs reset

s32 MenuWidget_StepCompositeListSelection(MenuWidgetGridContentFlowController *flowController)
{
    u16 padInput[2];
    MenuWidgetListSelectionRecord *listState;
    s32 visibleRowCount;
    u32 selectedEntryIndex;
    s32 selectedEntryId;
    padInput[1] = Pad_GetPressed();
    padInput[0] = Pad_GetRepeat();
    if (MenuWidget_CanStepCompositeListSelection(flowController) == 0) return -1;
    listState = &gMenuWidgetGridContentFlowObject.flowModel->listSelection.records[gMenuWidgetGridContentFlowObject.flowModel->listSelection.selectedRecordIndex];
    visibleRowCount = MenuWidget_GetListPresetVisibleRowCount(gMenuWidgetGridContentFlowObject.flowModel->listPreset);
    MenuWidget_MapTouchHitToPadInput(flowController->compositeMenu, &padInput[1], &padInput[0], 0x100);
    if (padInput[0] & 0x200) {
        if (listState->selectedIndex == 0) {
            if (padInput[1] & 0x200) {
                listState->selectedIndex = listState->valueCount - 1;
                listState->firstVisibleIndex = listState->valueCount - visibleRowCount;
            } else {
                return -1;
            }
        } else {
            listState->selectedIndex = listState->selectedIndex - 1;
            if (listState->selectedIndex < listState->firstVisibleIndex) listState->firstVisibleIndex = listState->selectedIndex;
        }
    } else if (padInput[0] & 0x100) {
        if (listState->selectedIndex == listState->valueCount - 1) {
            if (padInput[1] & 0x100) {
                listState->selectedIndex = 0;
                listState->firstVisibleIndex = 0;
            } else {
                return -1;
            }
        } else {
            listState->selectedIndex = listState->selectedIndex + 1;
            if (listState->selectedIndex >= listState->firstVisibleIndex + visibleRowCount) listState->firstVisibleIndex = listState->selectedIndex - (visibleRowCount - 1);
        }
    } else {
        return -1;
    }
    selectedEntryIndex = listState->selectedIndex;
    switch (gMenuWidgetGridContentFlowObject.flowModel->listPreset) {
    case 0:
    case 4:
    case 5:
        selectedEntryId = ((u8 *)listState->values)[selectedEntryIndex];
        break;
    default:
        selectedEntryId = ((u16 *)listState->values)[selectedEntryIndex];
    }
    listState->selectionRowOffset = selectedEntryIndex - listState->firstVisibleIndex;
    return (s16)selectedEntryId;
}

u32 MenuWidget_ReadGridEntryCycleInput(MenuWidgetGridContentFlowController *flowController)
{
    u16 padInput[2];
    u32 r6;
    u32 nextEntryOrder;
    s32 currentCellEntryId;
    s32 selectPrevious;
    s32 canCycle;
    u32 nextEntryId;
    padInput[1] = Pad_GetPressed();
    padInput[0] = Pad_GetRepeat();
    selectPrevious = 0;
    canCycle = selectPrevious;
    MenuWidget_MapTouchHitToPadInput(flowController->compositeMenu, &padInput[1], &padInput[0], 0x100);
    if (padInput[0] & 0x200) {
        nextEntryId = MenuWidget_GetPreviousGridEntryId(flowController->entryGrid);
        selectPrevious = 1;
    } else if (padInput[0] & 0x100) {
        nextEntryId = MenuWidget_GetNextGridEntryId(flowController->entryGrid);
    } else {
        return 0xffff;
    }
    r6 = MenuWidget_GetStoredGridEntryId(flowController->entryGrid);
    if (nextEntryId == r6) {
        currentCellEntryId = MenuWidget_GetCurrentGridCellEntryId(flowController->entryGrid);
        if (currentCellEntryId == r6) return 0xffff;
    }
    r6 = MenuWidget_GetEntryGridOrder(r6);
    nextEntryOrder = MenuWidget_GetEntryGridOrder(nextEntryId);
    if (nextEntryOrder != 0xffff) {
        if (selectPrevious != 0) {
            if (nextEntryOrder > r6) {
                if (padInput[1] & 0x200) canCycle = 1;
            } else {
                canCycle = 1;
            }
        } else {
            if (nextEntryOrder < r6) {
                if (padInput[1] & 0x100) canCycle = 1;
            } else {
                canCycle = currentCellEntryId = 1;
            }
        }
    }
    if (canCycle == 0) nextEntryId = 0xffff;
    return nextEntryId;
}

#pragma opt_propagation off

typedef struct {
    u32 b0 : 1;
} F;

s32 MenuWidget_EnterGridContentFlowState(MenuWidgetGridContentFlowController *flowController, u32 newState)
{
    F compositeMenuFlags;
    F entryGridFlags;
    s32 preset;
    if (flowController == 0) return 0;
    if (flowController->flowState == newState) return 1;
    switch (newState) {
    case 2:
    case 3:
        MenuWidget_BuildGridContentChoiceAvailability(&flowController->choices);
        flowController->choiceHost = MenuWidget_CreateValueChoiceHost(gMenuWidgetGridContentFlowObject.flowModel->choiceValue, &flowController->choices);
        break;
    case 5:
        MenuWidget_RequestValueChoiceHostClose(flowController->choiceHost);
        break;
    case 6:
        if (flowController->selectionHost != 0) {
            MenuWidget_Dismiss(flowController->selectionHost);
        }
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            { MenuWidgetGridContentFlowModel *flowModel = gMenuWidgetGridContentFlowObject.flowModel; if (flowModel->choiceValue == 0) preset = 2; else preset = 5; flowModel->listPreset = preset; }
            flowController->selectionHost = MenuWidget_CreateListSelectionHost(gMenuWidgetGridContentFlowObject.flowModel->listPreset, &gMenuWidgetGridContentFlowObject.flowModel->listSelection, (s32)gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshot);
            break;
        case 1:
            flowController->selectionHost = ItemSelect_CreateWindow(ResourceLoad_GetFilePayloadByKey(flowController->resourceLoadRequest, gMenuWidgetGridContentItemSelectionLayoutKeyStorage), 0);
            break;
        case 2:
            { MenuWidgetGridContentFlowModel *flowModel = gMenuWidgetGridContentFlowObject.flowModel; preset = flowModel->choiceValue == 5 ? 0 : (preset = 0, 1); flowModel->listPreset = preset; }
            flowController->selectionHost = MenuWidget_CreateIndexedMessageHost(gMenuWidgetGridContentFlowObject.flowModel->listPreset);
            break;
        case 3:
        case 4:
            return 0;
        }
        break;
    case 8:
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            MenuWidget_CloseTree(flowController->selectionHost);
            break;
        case 1:
            ItemSelect_RequestCloseTree(flowController->selectionHost);
            break;
        case 2:
            MenuWidget_RequestIndexedMessageHostClose(flowController->selectionHost);
            break;
        case 3:
        case 4:
            return 0;
        }
        break;
    case 9:
    case 18:
        if (flowController->compositeMenu != 0) {
            MenuWidget_Dismiss(flowController->compositeMenu);
        }
        MI_CpuFill8(&compositeMenuFlags, 0, 4);
        if (MenuWidget_CanStepCompositeListSelection(flowController) != 0) {
            compositeMenuFlags.b0 = 1;
        }
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            flowController->compositeMenu = MenuWidget_CreateCompositeMenu(gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode, gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId, &compositeMenuFlags, gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress);
            break;
        case 1:
        case 2:
            return 0;
        case 3:
            flowController->compositeMenu = MenuWidget_CreateCompositeMenu(gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode, gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId, &compositeMenuFlags, gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress);
            break;
        case 4:
            return 0;
        }
        break;
    case 11:
    case 20:
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            MenuWidget_CloseTree(flowController->compositeMenu);
            break;
        case 1:
        case 2:
            return 0;
        case 3:
            MenuWidget_CloseTree(flowController->compositeMenu);
            break;
        case 4:
            return 0;
        }
        break;
    case 12:
        flowController->entryGrid = MenuWidget_CreateEntryGrid(0, gMenuWidgetGridContentFlowObject.flowModel->gridSelectionAndScrollAddress);
        break;
    case 13:
        MI_CpuFill8(&entryGridFlags, 0, 4);
        entryGridFlags.b0 = 1;
        MenuWidget_SetVariantSelector(1);
        flowController->entryGrid = MenuWidget_CreateEntryGrid(&entryGridFlags, gMenuWidgetGridContentFlowObject.flowModel->gridSelectionAndScrollAddress);
        break;
    case 16:
        MenuWidget_RequestGridDetailsHidden(flowController->entryGrid, 1);
        break;
    case 17:
        MenuWidget_RequestGridDetailsHidden(flowController->entryGrid, 0);
        break;
    case 15:
        MenuWidget_RequestGridObjectTreeClose(flowController->entryGrid);
        break;
    case 21:
        if (flowController->flags.choiceExitFadePending != 0) {
            s32 exitFadeScreenSelector = 3;
            if (flowController->flowResultCode == 2) exitFadeScreenSelector = 1;
            Graphics_RequestScreenFade(1, exitFadeScreenSelector, 0x10, 0);
        }
        MenuWidget_RequestValueChoiceHostClose(flowController->choiceHost);
        break;
    case 24:
        break;
    }
    flowController->flowState = newState;
    return 1;
}
#pragma opt_propagation reset

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f6;
    u16 f4pad;
} X;

typedef struct {
    u8 resultCode;
    u8 contentCode;
    u16 contentId;
} CompositeGridSelectionResultView;

s32 MenuWidget_ProcessCompositeGridSelection(MenuWidgetGridContentFlowController *flowController)
{
    CompositeGridSelectionResultView selectionResult;
    u16 compositePageSelection;
    u32 nextEntryId;
    s32 entryDisplayCode;
    if (MenuWidget_TryReadContentSelectionResult(flowController->compositeMenu, &selectionResult) != 0) {
        gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = selectionResult.resultCode;
        gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = selectionResult.contentCode;
        gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId = selectionResult.contentId;
        MenuWidget_TryCopyCompositePageSelection(flowController->compositeMenu, &gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionStorage);
        if (selectionResult.resultCode == 5) {
            gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress = (s32)&gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionStorage;
            MenuWidget_RequestGridObjectTreeClose(flowController->entryGrid);
            flowController->flowResultCode = 1;
            Graphics_RequestScreenFade(1, 3, 0x10, 0);
        } else {
            gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress = 0;
        }
        return 0x14;
    }
    if (MenuWidget_CanProcessEntryGridInput(flowController->entryGrid) == 0) return 0;
    if (flowController->flags.compositeRefreshPending != 0) {
        if (MenuWidget_IsCompositeContentRefreshIdle(flowController->compositeMenu) == 0) return 0;
        MenuWidget_SetCompositeInputEnabled(flowController->compositeMenu, 1);
        flowController->flags.compositeRefreshPending = 0;
    } else {
        if (MenuWidget_CanChangeCompositeEntry(flowController->compositeMenu) == 0) return 0;
        nextEntryId = MenuWidget_ReadGridEntryCycleInput(flowController);
        if (nextEntryId == 0xffff) return 0;
        MenuWidget_TryCopyCompositePageSelection(flowController->compositeMenu, &compositePageSelection);
        entryDisplayCode = MenuWidget_GetEntryGridDisplayCode(flowController->entryGrid, nextEntryId);
        MenuWidget_SetCompositeInputEnabled(flowController->compositeMenu, 0);
        MenuWidget_ReconfigureCompositeMenu(flowController->compositeMenu, entryDisplayCode, nextEntryId, &compositePageSelection);
        flowController->flags.compositeRefreshPending = 1;
        MenuWidget_TrySelectGridEntryById(flowController->entryGrid, nextEntryId);
        Sound_PlayMenuEffect(8);
    }
    return 0;
}

typedef struct {
    u8 resultCode;
    u8 contentCode;
    u16 entryId;
} MenuWidgetGridSelectionResult;
typedef struct {
    u8 resultCode;
    u8 contentCode;
    u16 entryId;
    u16 d;
} MenuWidgetGridListResult;

s32 MenuWidget_ProcessGridContentFlowState(MenuWidgetGridContentFlowController *flowController)
{
    MenuWidgetGridListResult listSelectionResult;
    MenuWidgetGridListResult itemSelectionResult;
    u32 indexedMessageResult;
    MenuWidgetGridSelectionResult compositeSelectionResult;
    MenuWidgetGridSelectionResult gridSelectionResult;
    u32 x8;
    u32 x4;
    u8 choiceResult[2];
    u16 compositePageSelection;
    s32 r4;
    switch (flowController->flowState) {
    case 2:
    case 3:
        return 4;
    case 4:
        if (MenuWidget_TryReadValueChoiceHostResult(flowController->choiceHost, choiceResult) == 0) break;
        gMenuWidgetGridContentFlowObject.flowModel->choiceValue = choiceResult[1];
        gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind = gMenuWidgetGridContentFlowSelectorByChoiceType[gMenuWidgetGridContentFlowObject.flowModel->choiceValue];
        switch (choiceResult[0]) {
        case 1:
            if (gMenuWidgetGridContentFlowObject.flowModel->choiceValue == 2) {
                flowController->flowResultCode = 2;
                flowController->flags.choiceExitFadePending = 1;
                return 0x15;
            } else if (gMenuWidgetGridContentFlowObject.flowModel->choiceValue == 1) {
                MenuWidget_SetVariantSelector(1);
            } else {
                MenuWidget_SetVariantSelector(0);
            }
            return 5;
        case 2:
            gMenuWidgetGridContentFlowObject.flowModel->choiceValue = 8;
            return 0x15;
        }
        break;
    case 5:
        flowController->choiceHost = UiWindow_DestroyChoiceHostIfClosed(flowController->choiceHost);
        if (flowController->choiceHost != 0) break;
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            return 6;
        case 1:
            return 6;
        case 2:
            return 6;
        case 3:
            return 0xc;
        case 4:
            return 3;
        }
        break;
    case 6:
        return 7;
    case 7:
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            if (MenuWidget_TryReadContentSelectionResult(flowController->selectionHost, &listSelectionResult) == 0) break;
            gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = listSelectionResult.resultCode;
            gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = listSelectionResult.contentCode;
            gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId = listSelectionResult.entryId;
            MenuWidget_CopyListSelectionSnapshot(flowController->selectionHost, &gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshotStorage);
            if (listSelectionResult.resultCode == 1) {
                gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshot = &gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshotStorage;
            } else {
                gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshot = 0;
            }
            return 8;
        case 1:
            if (ItemSelect_TryConsumeResult(flowController->selectionHost, &itemSelectionResult) == 0) break;
            if (itemSelectionResult.resultCode != 1) {
                if (itemSelectionResult.resultCode != 2) break;
            }
            return 8;
        case 2:
            if (MenuWidget_TryGetIndexedMessageHostResult(flowController->selectionHost, &indexedMessageResult) == 0) break;
            return 8;
        case 3:
        case 4:
            break;
        }
        break;
    case 8:
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            flowController->selectionHost = MenuWidget_DestroyIfClosed(flowController->selectionHost);
            if (flowController->selectionHost != 0) break;
            switch (gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode) {
            case 1:
                return 9;
            default:
                return 3;
            }
        case 1:
            flowController->selectionHost = ItemSelect_PollAndDestroyClosedWindow(flowController->selectionHost);
            if (flowController->selectionHost != 0) break;
            return 3;
        case 2:
            flowController->selectionHost = MenuWidget_DestroyObjectWhenClosed(flowController->selectionHost);
            if (flowController->selectionHost != 0) break;
            return 3;
        case 3:
        case 4:
            return 3;
        }
        break;
    case 9:
    case 18:
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            return 0xa;
        case 1:
        case 2:
            break;
        case 3:
            return 0x13;
        case 4:
            break;
        }
        break;
    case 10:
    case 19:
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            if (flowController->flags.compositeRefreshPending != 0) {
                if (MenuWidget_IsCompositeContentRefreshIdle(flowController->compositeMenu) == 0) return 0;
                MenuWidget_SetCompositeInputEnabled(flowController->compositeMenu, 1);
                flowController->flags.compositeRefreshPending = 0;
                break;
            }
            if (MenuWidget_TryReadContentSelectionResult(flowController->compositeMenu, &compositeSelectionResult) != 0) {
                gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = compositeSelectionResult.resultCode;
                gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = compositeSelectionResult.contentCode;
                gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId = compositeSelectionResult.entryId;
                MenuWidget_TryCopyCompositePageSelection(flowController->compositeMenu, &gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionStorage);
                if (compositeSelectionResult.resultCode == 5) {
                    gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress = (s32)&gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionStorage;
                    flowController->flowResultCode = 1;
                    Graphics_RequestScreenFade(1, 3, 0x10, 0);
                } else {
                    gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress = 0;
                }
                return 0xb;
            }
            if (MenuWidget_CanChangeCompositeEntry(flowController->compositeMenu) == 0) break;
            r4 = MenuWidget_StepCompositeListSelection(flowController);
            if (r4 == -1) break;
            MenuWidget_TryCopyCompositePageSelection(flowController->compositeMenu, &compositePageSelection);
            MenuWidget_SetCompositeInputEnabled(flowController->compositeMenu, 0);
            r4 = (u16)r4;
            MenuWidget_ReconfigureCompositeMenu(flowController->compositeMenu, gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode, r4, &compositePageSelection);
            flowController->flags.compositeRefreshPending = 1;
            {
                MenuWidgetListSelectionSnapshot *listSelectionSnapshot = gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshot;
                if (listSelectionSnapshot != 0) {
                    MenuWidgetListSelectionRecord *listState = &gMenuWidgetGridContentFlowObject.flowModel->listSelection.records[gMenuWidgetGridContentFlowObject.flowModel->listSelection.selectedRecordIndex];
                    MenuWidgetListSelectionSnapshotRow *savedListSelection = &listSelectionSnapshot->rows[listSelectionSnapshot->selectedRecordIndex];
                    savedListSelection->firstVisibleIndex = listState->firstVisibleIndex;
                    savedListSelection->selectedValue = r4;
                    savedListSelection->selectionRowOffset = listState->selectionRowOffset;
                }
            }
            Sound_PlayMenuEffect(8);
            break;
        case 3:
            r4 = MenuWidget_ProcessCompositeGridSelection(flowController);
            if (r4 != 0) return r4;
            break;
        case 1:
        case 2:
        case 4:
            break;
        }
        break;
    case 11:
    case 20:
        switch (gMenuWidgetGridContentFlowObject.flowModel->contentFlowKind) {
        case 0:
            flowController->compositeMenu = MenuWidget_DestroyIfClosed(flowController->compositeMenu);
            if (flowController->compositeMenu != 0) break;
            if (flowController->flowResultCode != 1) return 6;
            return 0x16;
        case 3:
            flowController->compositeMenu = MenuWidget_DestroyIfClosed(flowController->compositeMenu);
            if (flowController->compositeMenu != 0) break;
            if (flowController->flowResultCode != 1) return 0x11;
            return 0x16;
        case 1:
        case 2:
        case 4:
            break;
        }
        break;
    case 12:
        return 0xe;
    case 13:
        if (MenuWidget_IsGridObjectReady(flowController->entryGrid) == 0) break;
        MenuWidget_SetEntryGridMaskedIconsVisible(flowController->entryGrid, 0);
        return 0x12;
    case 14:
        if (MenuWidget_TryReadEntryGridResult(flowController->entryGrid, &gridSelectionResult) != 0) {
            gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = gridSelectionResult.resultCode;
            gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = gridSelectionResult.contentCode;
            gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId = gridSelectionResult.entryId;
            MenuWidget_CopyGridSelectionAndScroll(flowController->entryGrid, &gMenuWidgetGridContentFlowObject.flowModel->gridSelectionAndScrollStorage);
            if (gridSelectionResult.resultCode == 1) {
                gMenuWidgetGridContentFlowObject.flowModel->gridSelectionAndScrollAddress = (s32)&gMenuWidgetGridContentFlowObject.flowModel->gridSelectionAndScrollStorage;
                return 0x10;
            }
            gMenuWidgetGridContentFlowObject.flowModel->gridSelectionAndScrollAddress = 0;
            return 0xf;
        }
        if (MenuWidget_CanProcessEntryGridInput(flowController->entryGrid) == 0) break;
        r4 = MenuWidget_ReadGridEntryCycleInput(flowController);
        if (r4 == 0xffff) break;
        MenuWidget_TrySelectGridEntryById(flowController->entryGrid, r4);
        Sound_PlayMenuEffect(8);
        break;
    case 16:
        MenuWidget_TryReadEntryGridResult(flowController->entryGrid, &x8);
        if (*(u8 *)&x8 == 3) break;
        return 0x12;
    case 17:
        MenuWidget_TryReadEntryGridResult(flowController->entryGrid, &x4);
        if (*(u8 *)&x4 == 5) break;
        return 0xe;
    case 15:
        flowController->entryGrid = MenuWidget_DestroyGridObjectWhenClosed(flowController->entryGrid);
        if (flowController->entryGrid != 0) break;
        return 3;
    case 21:
        if (flowController->flags.choiceExitFadePending != 0) {
            if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
            flowController->flags.choiceExitFadePending = 0;
        }
        flowController->choiceHost = UiWindow_DestroyChoiceHostIfClosed(flowController->choiceHost);
        if (flowController->choiceHost != 0) break;
        return 0x17;
    case 22:
        if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
        flowController->compositeMenu = MenuWidget_DestroyIfClosed(flowController->compositeMenu);
        flowController->entryGrid = MenuWidget_DestroyGridObjectWhenClosed(flowController->entryGrid);
        if (flowController->compositeMenu == 0 && flowController->entryGrid == 0) return 0x17;
        break;
    }
    return 0;
}

const ResourceLoadDescriptor gMenuWidgetGridContentFlowLoadDescriptors[23] = {
    { 1, 255, { 0, 0 }, (u32)gMenuWidgetGridContentFlowLayoutLoadKeyStorage },
    { 0, 255, { 0, 0 }, (u32)gMenuWidgetGridContentItemSelectionLayoutLoadKeyStorage },
    { 3, 6, { 0, 0 }, 0x2d },
    { 3, 6, { 0, 0 }, 0x6 },
    { 3, 6, { 0, 0 }, 0x8 },
    { 3, 6, { 0, 0 }, 0xa },
    { 3, 6, { 0, 0 }, 0xb },
    { 3, 6, { 0, 0 }, 0x4 },
    { 4, 6, { 0, 0 }, 0xb },
    { 4, 6, { 0, 0 }, 0xd },
    { 4, 6, { 0, 0 }, 0xe },
    { 4, 6, { 0, 0 }, 0xc },
    { 4, 6, { 0, 0 }, 0x12 },
    { 4, 6, { 0, 0 }, 0x23 },
    { 4, 6, { 0, 0 }, 0x8 },
    { 6, 6, { 0, 0 }, 0x0 },
    { 6, 6, { 0, 0 }, 0x1 },
    { 6, 6, { 0, 0 }, 0x2 },
    { 10, 6, { 0, 0 }, 0x0 },
    { 10, 5, { 0, 0 }, 0x10000 },
    { 10, 5, { 0, 0 }, 0x20000 },
    { 10, 5, { 0, 0 }, 0x1 },
    { 9, 255, { 0, 0 }, 0x8 },
};

static inline void DestroyObjectIfPresent(u32 x)
{
    if (x != 0) UiObj_Destroy(x);
}

s32 MenuWidget_HandleGridContentFlowMessage(MenuWidgetGridContentFlowController *self, MenuWidgetGridContentFlowMessage *msg)
{
    switch (msg->messageCode) {
    case 1:
        self->flowResultCode = 0;
        self->flagsWord = 0;
        self->choiceHost = 0;
        self->selectionHost = 0;
        self->compositeMenu = 0;
        self->entryGrid = 0;
        self->resourceLoadRequest = ResourceLoad_Start((u32)gMenuWidgetGridContentFlowLoadDescriptors, 0x17, (u32)self);
        self->flowState = 1;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        MenuWidget_SetResourceSource(1);
        MenuWidget_SetEntryFlowMode(0);
        ItemSelect_SetSelectionConfirmationSuppressed(1);
        gMenuWidgetGridContentFlowObject.controller = self;
        break;
    case 7:
        MenuWidget_RefreshAllEntryConditionStates();
        UiObj_ShowTree(self);
        break;
    case 5: {
        u32 nextState = 2;
        if (gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId != 0) {
            if (MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId) != 0) {
                if (gMenuWidgetGridContentFlowObject.flowModel->choiceValue == 0) nextState = 6; else nextState = 0xc;
            } else {
                if (gMenuWidgetGridContentFlowObject.flowModel->choiceValue == 0) nextState = 9; else nextState = 0xd;
            }
        }
        MenuWidget_EnterGridContentFlowState(self, nextState);
        break;
    }
    case 8: {
        u32 newState = MenuWidget_ProcessGridContentFlowState(self);
        if (newState != 0) MenuWidget_EnterGridContentFlowState(self, newState);
        break;
    }
    case 2:
        if (self->choiceHost != 0) {
            DestroyObjectIfPresent(self->choiceHost);
            self->choiceHost = 0;
        }
        if (self->selectionHost != 0) {
            MenuWidget_Dismiss(self->selectionHost);
            self->selectionHost = 0;
        }
        if (self->compositeMenu != 0) {
            MenuWidget_Dismiss(self->compositeMenu);
            self->compositeMenu = 0;
        }
        ResourceLoad_RequestDestroy(self->resourceLoadRequest);
        gMenuWidgetGridContentFlowObject.controller = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

void MenuWidget_CreateGridContentFlowIfAbsent(void)
{
    if (gMenuWidgetGridContentFlowObject.controller != 0) return;
    UiObj_Create(0, sizeof(MenuWidgetGridContentFlowController), (u32)MenuWidget_HandleGridContentFlowMessage, 0);
}

u32 MenuWidget_GetGridContentFlowStatus(void)
{
    MenuWidgetGridContentFlowController *controller = gMenuWidgetGridContentFlowObject.controller;
    if (controller == 0) return 0;
    if (controller->flowState != MENU_WIDGET_GRID_CONTENT_FLOW_STATE_DONE) return 4;
    return controller->flowResultCode;
}

void MenuWidget_RequestGridContentFlowDestroy(void)
{
    if (gMenuWidgetGridContentFlowObject.controller == 0) return;
    UiObj_RequestDestroy((u32)gMenuWidgetGridContentFlowObject.controller);
}

s32 MenuWidget_GetGridContentFlowLayoutResource(void)
{
    if (gMenuWidgetGridContentFlowObject.controller == 0) return 0;
    return ResourceLoad_GetFilePayloadByKey(gMenuWidgetGridContentFlowObject.controller->resourceLoadRequest, gMenuWidgetGridContentFlowLayoutKeyStorage);
}

u32 MenuWidget_GetCompositeListView(s32 listSelector)
{
    if (gMenuWidgetGridContentFlowObject.controller == 0) return 0;
    switch (listSelector) {
    case 2: return gMenuWidgetGridContentFlowObject.flowModel->firstCompositeListView;
    case 5: return gMenuWidgetGridContentFlowObject.flowModel->secondCompositeListView;
    default: return 0;
    }
}

void MenuWidget_SetCompositeListView(s32 listSelector, u32 view)
{
    if (gMenuWidgetGridContentFlowObject.controller == 0) return;
    if (view >= 7) return;
    switch (listSelector) {
    case 2:
        gMenuWidgetGridContentFlowObject.flowModel->firstCompositeListView = view;
        break;
    case 5:
        gMenuWidgetGridContentFlowObject.flowModel->secondCompositeListView = view;
        break;
    }
}

u32 gMenuWidgetCompositeListOverlaySlotId = 7;

static inline void FreeIfPresent(void *p)
{
    if (p != 0) Mem_Free(p);
}

void MenuWidget_RunCompositeListOverlayTask(MenuWidgetCompositeListOverlayTask *self)
{
    s32 flowStatus;
    u32 scriptMode;
    u32 v;
    switch (self->taskState) {
    case 0:
        if (EventScript_GetOverlayLoadHandshakeState() != 1) return;
        Overlay_LoadSlot(gMenuWidgetCompositeListOverlaySlotId);
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gMenuWidgetCompositeListHelpLayoutKeyStorage, 2);
        if (MsgGroup_GetLoadState(0x11) == 0) Msg_LoadGroup(6, 0x11, 1);
        self->taskState = 1;
    case 1:
        if (MsgGroup_GetLoadState(0x11) != 2) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        UiTextPanel_AcquireGroup();
        if (gMenuWidgetGridContentFlowObject.flowModel == 0) {
            gMenuWidgetGridContentFlowObject.flowModel = Mem_AllocFromHeap(0, sizeof(MenuWidgetGridContentFlowModel), 5, 1);
            MI_CpuFill8(gMenuWidgetGridContentFlowObject.flowModel, 0, sizeof(MenuWidgetGridContentFlowModel));
            MI_CpuCopy8(gMenuWidgetGridContentFlowInitialStatePrefix, gMenuWidgetGridContentFlowObject.flowModel, MENU_WIDGET_GRID_CONTENT_FLOW_MODEL_TEMPLATE_SIZE);
            EventScript_SetOverlayLoadHandshakeState(2);
            self->taskState = 2;
            if (*Scene_GetPreviousState() == 6) gMenuWidgetGridContentFlowObject.flowModel->choiceValue = 2;
            return;
        }
        self->taskState = 6;
        return;
    case 2:
        if (EventScript_IsQueueActive() != 0) return;
        self->taskState = 3;
    case 3:
        if (EventScript_IsQueueActive() != 0) return;
        MenuWidget_CreateGridContentFlowIfAbsent();
        self->taskState = 4;
    case 4:
        scriptMode = 1;
        flowStatus = MenuWidget_GetGridContentFlowStatus();
        if (flowStatus == 4) return;
        switch (flowStatus) {
        case 0:
            self->taskState = 10;
            break;
        case 1:
            gMenuWidgetGridContentFlowObject.flowModel->detailMessageOffset = SystemData_GetMenuEntryDefinition(gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId)->detailMessageOffset;
            self->taskState = 5;
            scriptMode = 8;
            break;
        case 2:
            self->taskState = 10;
            scriptMode = 4;
            break;
        }
        MenuWidget_RequestGridContentFlowDestroy();
        if (flowStatus != 1) {
            if (gMenuWidgetGridContentFlowObject.flowModel != 0) {
                FreeIfPresent(gMenuWidgetGridContentFlowObject.flowModel);
                gMenuWidgetGridContentFlowObject.flowModel = 0;
            }
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            Overlay_UnloadCurrent();
            Graphics_SetNextScreenFadeSuppressed(2, 1);
        }
        EventScript_StartQueuedModeScript(scriptMode);
        return;
    case 5:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        MenuGraphics_StartSubDisplayMessageTransition((u16)(gMenuWidgetGridContentFlowObject.flowModel->detailMessageOffset + 0x428b));
        self->taskState = 7;
        return;
    case 6:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        MenuGraphics_StartSubDisplayMessageTransition((u16)(gMenuWidgetGridContentFlowObject.flowModel->detailMessageOffset + 0x428b));
        EventScript_SetOverlayLoadHandshakeState(2);
        self->taskState = 7;
    case 7:
        if (MenuGraphics_PollSharedResourceFadeIn() == 0) return;
        if (EventScript_IsQueueActive() != 0) return;
        ClanPub_Create(gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId, gMenuWidgetGridContentFlowObject.flowModel->clanPubSnapshotAddress);
        self->taskState = 8;
    case 8:
        gMenuWidgetGridContentFlowObject.flowModel->clanPubCloseStatus = ClanPub_GetCloseStatus();
        if (gMenuWidgetGridContentFlowObject.flowModel->clanPubCloseStatus == 0) return;
        ClanPub_CopySnapshot(gMenuWidgetGridContentFlowObject.flowModel->clanPubSnapshot);
        ClanPub_DestroyIfClosed();
        self->taskState = 9;
    case 9:
        if (MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask() == 0) return;
        if (gMenuWidgetGridContentFlowObject.flowModel->clanPubCloseStatus == 2) {
            gMenuWidgetGridContentFlowObject.flowModel->clanPubSnapshotAddress = gMenuWidgetGridContentFlowObject.flowModel->clanPubSnapshot;
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            Overlay_UnloadCurrent();
            v = 10;
            self->taskState = v;
        } else {
            gMenuWidgetGridContentFlowObject.flowModel->clanPubSnapshotAddress = 0;
            v = 3;
            self->taskState = v;
            v = 9;
        }
        EventScript_StartQueuedModeScript(v);
        return;
    case 10:
        return;
    }
}

void MenuWidget_SetCompositeListElementsVisible(s32 visible)
{
    u32 hidden;
    switch (visible) { default: hidden = 0; break; case 0: hidden = 1; }
    gMenuWidgetGridContentFlowObject.elementsHidden = hidden;
}

s32 MenuWidget_AreCompositeListElementsVisible(void)
{
    switch (gMenuWidgetGridContentFlowObject.elementsHidden) { default: return 0; case 0: return 1; }
}
