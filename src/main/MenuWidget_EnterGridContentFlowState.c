#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 choiceValue;
    u8 contentFlowKind;
    u8 f2;
    u8 selectedContentCode;
    u8 pad4[2];
    u16 selectedEntryId;
    u8 pad8[4];
    u8 fc[0x448];
    s32 listSelectionSnapshotAddress;
    u8 pad458[4];
    s32 compositePageSelectionAddress;
    u8 pad460[8];
    s32 gridSelectionAndScrollAddress;
} MenuWidgetGridContentFlowModelView;

typedef struct {
    u32 f0;
    u32 f4;
    MenuWidgetGridContentFlowModelView *flowModel;
} MenuWidgetGridContentFlowRegistryView;

typedef struct {
    u32 b0 : 1;
} F;

typedef struct {
    u8 pad[0x7c];
    u8 flowState;
    u8 flowResultCode;
    u8 pad7e[2];
    s32 choiceExitFadePending : 1;
    u8 pad84[0x10];
    s32 choiceHost;
    s32 selectionHost;
    s32 compositeMenu;
    s32 entryGrid;
    s32 resourceLoadRequest;
} MenuWidgetGridContentFlowControllerView;

extern MenuWidgetGridContentFlowRegistryView gMenuWidgetGridContentFlowObject;
extern u8 gMenuWidgetGridContentItemSelectionLayoutKeyStorage[];

extern void MenuWidget_BuildGridContentChoiceAvailability(void *);
extern s32 MenuWidget_CreateValueChoiceHost(u8, void *);
extern void MenuWidget_RequestValueChoiceHostClose(s32);
extern void MenuWidget_Dismiss(s32);
extern s32 MenuWidget_CreateListSelectionHost(u8, void *, s32);
extern s32 ResourceLoad_GetFilePayloadByKey(s32, void *);
extern s32 ItemSelect_CreateWindow(s32, s32);
extern s32 MenuWidget_CreateIndexedMessageHost(u8);
extern void MenuWidget_CloseTree(s32);
extern void ItemSelect_RequestCloseTree(s32);
extern void MenuWidget_RequestIndexedMessageHostClose(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 MenuWidget_CanStepCompositeListSelection(MenuWidgetGridContentFlowControllerView *);
extern s32 MenuWidget_CreateCompositeMenu(u8, u16, void *, s32);
extern s32 MenuWidget_CreateEntryGrid(void *, s32);
extern void MenuWidget_SetVariantSelector(s32);
extern void MenuWidget_RequestGridDetailsHidden(s32, s32);
extern void MenuWidget_RequestGridObjectTreeClose(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);

s32 MenuWidget_EnterGridContentFlowState(MenuWidgetGridContentFlowControllerView *flowController, u32 newState)
{
    F compositeMenuFlags;
    F entryGridFlags;
    s32 v;
    if (flowController == 0) return 0;
    if (flowController->flowState == newState) return 1;
    switch (newState) {
    case 2:
    case 3:
        MenuWidget_BuildGridContentChoiceAvailability(&flowController->pad84);
        flowController->choiceHost = MenuWidget_CreateValueChoiceHost(gMenuWidgetGridContentFlowObject.flowModel->choiceValue, &flowController->pad84);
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
            { MenuWidgetGridContentFlowModelView *flowModel = gMenuWidgetGridContentFlowObject.flowModel; if (flowModel->choiceValue == 0) v = 2; else v = 5; flowModel->f2 = v; }
            flowController->selectionHost = MenuWidget_CreateListSelectionHost(gMenuWidgetGridContentFlowObject.flowModel->f2, gMenuWidgetGridContentFlowObject.flowModel->fc, gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshotAddress);
            break;
        case 1:
            flowController->selectionHost = ItemSelect_CreateWindow(ResourceLoad_GetFilePayloadByKey(flowController->resourceLoadRequest, gMenuWidgetGridContentItemSelectionLayoutKeyStorage), 0);
            break;
        case 2:
            { MenuWidgetGridContentFlowModelView *flowModel = gMenuWidgetGridContentFlowObject.flowModel; v = flowModel->choiceValue == 5 ? 0 : (v = 0, 1); flowModel->f2 = v; }
            flowController->selectionHost = MenuWidget_CreateIndexedMessageHost(gMenuWidgetGridContentFlowObject.flowModel->f2);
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
        if (flowController->choiceExitFadePending != 0) {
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
