#include "types.h"

typedef struct {
    u16 a0;
    u16 firstVisibleIndex;
    u16 selectedEntryId;
    u16 selectedDisplayRow;
} Q;

typedef struct {
    u16 f0;
    u16 activeListIndex;
    u16 f4;
    Q listSelections[1];
} P;

typedef struct {
    u8 f0;
    u8 selectedDisplayRow;
    u16 entryCount;
    u16 firstVisibleIndex;
    u16 selectedEntryIndex;
    u8 *entryIdData;
} E;

typedef struct {
    u8 choiceValue;
    u8 contentFlowKind;
    u8 f2;
    u8 selectedContentCode;
    u8 selectionResultCode;
    u8 pad5;
    u16 selectedEntryId;
    u8 pad8[5];
    u8 activeListIndex;
    u8 pad_e[0x402];
    E listStates[1];
    u8 pad_f[0x454 - 0x410 - 12];
    P *listSelectionSnapshot;
    u8 pad458[4];
    s32 compositePageSelectionAddress;
    u8 pad460[8];
    s32 gridSelectionAndScrollAddress;
} G;

typedef struct {
    u32 f0;
    u32 f4;
    G *flowModel;
} H;

typedef struct {
    u8 pad[0x7c];
    u8 flowState;
    u8 f7d;
    u8 pad7e[2];
    s32 choiceExitFadePending : 1;
    s32 compositeRefreshPending : 1;
    u8 pad84[0x10];
    s32 choiceHost;
    s32 selectionHost;
    s32 compositeMenu;
    s32 entryGrid;
} MenuWidgetGridContentFlowControllerView;

typedef struct {
    u8 a;
    u8 b;
    u16 c;
} T;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} T7;

extern H gMenuWidgetGridContentFlowObject;
extern u8 gMenuWidgetGridContentFlowSelectorByChoiceType[];

extern s32 MenuWidget_TryReadValueChoiceHostResult(s32, void *);
extern void MenuWidget_SetVariantSelector(s32);
extern s32 UiWindow_DestroyChoiceHostIfClosed(s32);
extern s32 MenuWidget_TryReadContentSelectionResult(s32, void *);
extern void MenuWidget_CopyListSelectionSnapshot(s32, void *);
extern s32 ItemSelect_TryConsumeResult(s32, void *);
extern s32 MenuWidget_TryGetIndexedMessageHostResult(s32, void *);
extern s32 MenuWidget_DestroyIfClosed(s32);
extern s32 ItemSelect_PollAndDestroyClosedWindow(s32);
extern s32 MenuWidget_DestroyObjectWhenClosed(s32);
extern s32 MenuWidget_IsCompositeContentRefreshIdle(s32);
extern void MenuWidget_SetCompositeInputEnabled(s32, s32);
extern void MenuWidget_TryCopyCompositePageSelection(s32, void *);
extern void MenuWidget_RequestGridObjectTreeClose(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern s32 MenuWidget_CanChangeCompositeEntry(s32);
extern s32 MenuWidget_StepCompositeListSelection(MenuWidgetGridContentFlowControllerView *);
extern void MenuWidget_ReconfigureCompositeMenu(s32, s32, u32, void *);
extern void Sound_PlayMenuEffect(s32);
extern s32 MenuWidget_ProcessCompositeGridSelection(MenuWidgetGridContentFlowControllerView *);
extern s32 MenuWidget_IsGridObjectReady(s32);
extern void MenuWidget_SetEntryGridMaskedIconsVisible(s32, s32);
extern s32 MenuWidget_TryReadEntryGridResult(s32, void *);
extern void MenuWidget_CopyGridSelectionAndScroll(s32, void *);
extern s32 MenuWidget_CanProcessEntryGridInput(s32);
extern u32 MenuWidget_ReadGridEntryCycleInput(MenuWidgetGridContentFlowControllerView *);
extern void MenuWidget_TrySelectGridEntryById(s32, u32);
extern s32 MenuWidget_DestroyGridObjectWhenClosed(s32);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);

s32 MenuWidget_ProcessGridContentFlowState(MenuWidgetGridContentFlowControllerView *flowController)
{
    T7 listSelectionResult;
    T7 q18;
    u32 q14;
    T compositeSelectionResult;
    T gridSelectionResult;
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
                flowController->f7d = 2;
                flowController->choiceExitFadePending = 1;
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
            gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = listSelectionResult.a;
            gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = listSelectionResult.b;
            gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId = listSelectionResult.c;
            MenuWidget_CopyListSelectionSnapshot(flowController->selectionHost, (u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x436);
            if (listSelectionResult.a == 1) {
                gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshot = (P *)((u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x436);
            } else {
                gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshot = 0;
            }
            return 8;
        case 1:
            if (ItemSelect_TryConsumeResult(flowController->selectionHost, &q18) == 0) break;
            if (q18.a != 1) {
                if (q18.a != 2) break;
            }
            return 8;
        case 2:
            if (MenuWidget_TryGetIndexedMessageHostResult(flowController->selectionHost, &q14) == 0) break;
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
            if (flowController->compositeRefreshPending != 0) {
                if (MenuWidget_IsCompositeContentRefreshIdle(flowController->compositeMenu) == 0) return 0;
                MenuWidget_SetCompositeInputEnabled(flowController->compositeMenu, 1);
                flowController->compositeRefreshPending = 0;
                break;
            }
            if (MenuWidget_TryReadContentSelectionResult(flowController->compositeMenu, &compositeSelectionResult) != 0) {
                gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = compositeSelectionResult.a;
                gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = compositeSelectionResult.b;
                gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId = compositeSelectionResult.c;
                MenuWidget_TryCopyCompositePageSelection(flowController->compositeMenu, (u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x458);
                if (compositeSelectionResult.a == 5) {
                    gMenuWidgetGridContentFlowObject.flowModel->compositePageSelectionAddress = (s32)((u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x458);
                    flowController->f7d = 1;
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
            flowController->compositeRefreshPending = 1;
            {
                P *p = gMenuWidgetGridContentFlowObject.flowModel->listSelectionSnapshot;
                if (p != 0) {
                    E *e = &gMenuWidgetGridContentFlowObject.flowModel->listStates[gMenuWidgetGridContentFlowObject.flowModel->activeListIndex];
                    Q *q = &p->listSelections[p->activeListIndex];
                    q->firstVisibleIndex = e->firstVisibleIndex;
                    q->selectedEntryId = r4;
                    q->selectedDisplayRow = e->selectedDisplayRow;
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
            if (flowController->f7d != 1) return 6;
            return 0x16;
        case 3:
            flowController->compositeMenu = MenuWidget_DestroyIfClosed(flowController->compositeMenu);
            if (flowController->compositeMenu != 0) break;
            if (flowController->f7d != 1) return 0x11;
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
            gMenuWidgetGridContentFlowObject.flowModel->selectionResultCode = gridSelectionResult.a;
            gMenuWidgetGridContentFlowObject.flowModel->selectedContentCode = gridSelectionResult.b;
            gMenuWidgetGridContentFlowObject.flowModel->selectedEntryId = gridSelectionResult.c;
            MenuWidget_CopyGridSelectionAndScroll(flowController->entryGrid, (u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x460);
            if (gridSelectionResult.a == 1) {
                gMenuWidgetGridContentFlowObject.flowModel->gridSelectionAndScrollAddress = (s32)((u8 *)gMenuWidgetGridContentFlowObject.flowModel + 0x460);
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
        if (flowController->choiceExitFadePending != 0) {
            if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
            flowController->choiceExitFadePending = 0;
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
