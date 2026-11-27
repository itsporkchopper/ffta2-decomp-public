#include "types.h"
typedef struct { u16 selectedRowType; u16 selectedRowIndex; } MenuWidgetListSelectionSnapshotPrefix;
typedef struct { u16 a, b, c, d; } MenuWidgetListSelectionSnapshotRow;
typedef struct { u8 b0; u8 b1; u16 h2; u16 h4; u8 pad[6]; } R;
typedef struct {
    u8 choiceType, resolvedChoiceType, contentSelector, contentResultCode;
    u16 selectedValue;
    u8 p6[7];
    u8 listRecordIndex;
    u8 p0e[0x410 - 0xe];
    R r[1];
    u8 p41c[0x454 - 0x41c];
    void *listSelectionSnapshot;
    u32 pad458;
    u32 compositePageSelection;
} Q;
typedef struct { u8 resultCode; u8 resultDetailCode; u16 selectedValue; } MenuWidgetFlowResultView;
typedef struct { s32 numberAdjustmentRequested : 1; s32 inventoryAdjustmentRequested : 1; s32 b2 : 1; s32 b3 : 1; s32 compositeRefreshPending : 1; s32 screenFadeWaitPending : 1; } MenuWidgetTimedFlowControlView;
typedef struct {
    u8 p0[0x7c];
    u8 flowState, waitCountdown, b7e, messageActionCode;
    u8 p80;
    u8 b81, messageResumeMode, p83;
    MenuWidgetTimedFlowControlView f84;
    u8 f88[0xac - 0x88];
    s32 numberAdjustmentAmount;
    u8 inventoryAdjustmentCount;
    u8 pb1;
    struct { u16 itemId; u8 itemQuantity; u8 p5; } e[8];
    u8 pend[0xc8 - 0xd0 + 0x20];
} Sx;
typedef struct { u32 b0 : 1; u32 rest : 31; } Fb;
typedef struct { u32 f0, f4, f8, fc; u16 h10, h12; u32 f14, f18, f1c; Fb f20; u16 h24, p26; u32 f28; u16 h2c, p2e; u32 f30; } W;
extern struct { u32 p; Q *q; } gMenuWidgetTimedEntryFlowState;
extern u32 MenuWidget_ReadTimedMessageHostResult(u32, void *);
extern u32 SaveData_GetFlag(s32);
extern void SaveData_SetFlag(s32, s32);
extern u32 MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(s32);
extern u32 MenuWidget_DestroyIfClosed(u32);
extern void MenuWidget_SetNestedListHitTestEnabled(u32, s32);
extern void MenuWidget_SetInteractionEnabled(u32, s32);
extern u32 MenuWidget_IsTimedMessageHostOpen(u32);
extern u32 MenuWidget_TryReadPackedChoiceHostResult(u32, void *);
extern u32 MenuWidget_FindPackedChoiceType(void *, u32);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern u32 MenuWidget_DestroyTimedMessageHostIfClosed(u32);
extern u32 MenuWidget_IsReady(u32);
extern u32 MenuWidget_TryReadContentSelectionResult(u32, void *);
extern void MenuWidget_CopyListSelectionSnapshot(u32, void *);
extern u32 MenuWidget_IsCompositeContentRefreshIdle(u32);
extern void MenuWidget_SetCompositeInputEnabled(u32, s32);
extern void MenuWidget_TryCopyCompositePageSelection(u32, void *);
extern u32 MenuWidget_CanChangeCompositeEntry(u32);
extern s32 MenuWidget_StepHostListSelection(void *);
extern void MenuWidget_ReconfigureCompositeMenu(u32, u32, u32, void *);
extern void Sound_PlayMenuEffect(s32);
extern void UiWindow_AdjustDefaultAnimatedNumber(s32);
extern void Inventory_AdjustQuantity(u32, s32);
extern u32 MenuWidget_AdvanceTimedMessageAndApplyActions(void *);
extern u32 UiWindow_IsDefaultNumberAnimationComplete(void);
extern u32 UiWindow_IsRequestComplete(u32);
extern void UiWindow_DestroyRequest(u32);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 UiWindow_CreateMessageRequest(void *);
extern void UiWindow_OpenRequest(void);
extern s32 UiWindow_GetDefaultNumericWindowState(void);
extern u32 Graphics_IsLastRequestedScreenFadeComplete(void);

typedef struct { u16 h0, h2, h4, h6; MenuWidgetFlowResultView t8, tc, t10; W w; } L;

s32 MenuWidget_ProcessTimedEntryFlowState(Sx *flowWindow)
{
    L flowWorkspace;
    switch (flowWindow->flowState) {
    case 0:
    case 1:
        break;
    case 2: {
        if (MenuWidget_ReadTimedMessageHostResult(*(u32 *)((u8 *)flowWindow + 0xc8), &flowWorkspace.h6) == 0) break;
        if (SaveData_GetFlag(0x7a4) == 0 && MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) != 0) {
            gMenuWidgetTimedEntryFlowState.q->choiceType = 3;
            SaveData_SetFlag(0x7a4, 1);
            flowWindow->messageResumeMode = 1;
            return 0x13;
        }
        return 3;
    }
    case 19:
        return 0x14;
    case 20:
        *(u32 *)((u8 *)flowWindow + 0xd8) = MenuWidget_DestroyIfClosed(*(u32 *)((u8 *)flowWindow + 0xd8));
        if (*(u32 *)((u8 *)flowWindow + 0xd8) != 0) break;
        switch (flowWindow->messageResumeMode) {
        case 1:
            return 3;
        case 2:
            MenuWidget_SetNestedListHitTestEnabled(*(u32 *)((u8 *)flowWindow + 0xd0), 1);
            MenuWidget_SetInteractionEnabled(*(u32 *)((u8 *)flowWindow + 0xd0), 1);
            return 9;
        }
        break;
    case 3:
        return 6;
    case 4:
        if (MenuWidget_IsTimedMessageHostOpen(*(u32 *)((u8 *)flowWindow + 0xc8)) == 0) break;
        return 5;
    case 5:
        return 6;
    case 6: {
        if (MenuWidget_TryReadPackedChoiceHostResult(*(u32 *)((u8 *)flowWindow + 0xcc), &flowWorkspace.t10) == 0) break;
        gMenuWidgetTimedEntryFlowState.q->choiceType = flowWorkspace.t10.resultDetailCode;
        gMenuWidgetTimedEntryFlowState.q->resolvedChoiceType = MenuWidget_FindPackedChoiceType((u8 *)flowWindow + 0x88, gMenuWidgetTimedEntryFlowState.q->choiceType);
        switch (flowWorkspace.t10.resultCode) {
        case 1:
            gMenuWidgetTimedEntryFlowState.q->selectedValue = flowWorkspace.t10.selectedValue;
            if (gMenuWidgetTimedEntryFlowState.q->selectedValue != 0xffff) {
                switch (gMenuWidgetTimedEntryFlowState.q->resolvedChoiceType) {
                case 0:
                    gMenuWidgetTimedEntryFlowState.q->contentSelector = 0;
                    break;
                case 1:
                case 2:
                case 3:
                    gMenuWidgetTimedEntryFlowState.q->contentSelector = 4;
                    break;
                case 4:
                    gMenuWidgetTimedEntryFlowState.q->contentSelector = 7;
                    break;
                }
            }
            UiWindow_RequestDefaultNumericWindowClose();
            return 7;
        case 2:
            gMenuWidgetTimedEntryFlowState.q->choiceType = 6;
            return 0x15;
        }
        break;
    }
    case 7:
        *(u32 *)((u8 *)flowWindow + 0xcc) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)flowWindow + 0xcc));
        *(u32 *)((u8 *)flowWindow + 0xc8) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)flowWindow + 0xc8));
        if (*(u32 *)((u8 *)flowWindow + 0xcc) == 0 && *(u32 *)((u8 *)flowWindow + 0xc8) == 0) {
            return gMenuWidgetTimedEntryFlowState.q->selectedValue != 0xffff ? 0xb : 8;
        }
        break;
    case 8:
        return 9;
    case 9: {
        if (gMenuWidgetTimedEntryFlowState.q->choiceType == 3 && SaveData_GetFlag(0x4b) == 0 && MenuWidget_IsReady(*(u32 *)((u8 *)flowWindow + 0xd0)) != 0) {
            MenuWidget_SetInteractionEnabled(*(u32 *)((u8 *)flowWindow + 0xd0), 0);
            SaveData_SetFlag(0x4b, 1);
            flowWindow->messageResumeMode = 2;
            return 0x13;
        }
        if (MenuWidget_TryReadContentSelectionResult(*(u32 *)((u8 *)flowWindow + 0xd0), &flowWorkspace.tc) == 0) break;
        gMenuWidgetTimedEntryFlowState.q->contentResultCode = flowWorkspace.tc.resultCode;
        gMenuWidgetTimedEntryFlowState.q->contentSelector = flowWorkspace.tc.resultDetailCode;
        gMenuWidgetTimedEntryFlowState.q->selectedValue = flowWorkspace.tc.selectedValue;
        MenuWidget_CopyListSelectionSnapshot(*(u32 *)((u8 *)flowWindow + 0xd0), (u8 *)gMenuWidgetTimedEntryFlowState.q + 0x436);
        if (gMenuWidgetTimedEntryFlowState.q->contentResultCode == 1) {
            gMenuWidgetTimedEntryFlowState.q->listSelectionSnapshot = (u8 *)gMenuWidgetTimedEntryFlowState.q + 0x436;
        } else {
            gMenuWidgetTimedEntryFlowState.q->listSelectionSnapshot = 0;
            if (gMenuWidgetTimedEntryFlowState.q->choiceType == 3) UiWindow_RequestDefaultNumericWindowClose();
        }
        return 0xa;
    }
    case 10:
        *(u32 *)((u8 *)flowWindow + 0xd0) = MenuWidget_DestroyIfClosed(*(u32 *)((u8 *)flowWindow + 0xd0));
        if (*(u32 *)((u8 *)flowWindow + 0xd0) != 0) break;
        switch (gMenuWidgetTimedEntryFlowState.q->contentResultCode) {
        case 1:
            return 0xb;
        case 2:
            return 4;
        }
        break;
    case 11:
        return 0xc;
    case 12:
        if (flowWindow->f84.compositeRefreshPending != 0) {
            if (MenuWidget_IsCompositeContentRefreshIdle(*(u32 *)((u8 *)flowWindow + 0xd4)) == 0) break;
            MenuWidget_SetCompositeInputEnabled(*(u32 *)((u8 *)flowWindow + 0xd4), 1);
            flowWindow->f84.compositeRefreshPending = 0;
            break;
        } else {
            u32 closeNumericWindowRequested;
            if (MenuWidget_TryReadContentSelectionResult(*(u32 *)((u8 *)flowWindow + 0xd4), &flowWorkspace.t8) != 0) {
                gMenuWidgetTimedEntryFlowState.q->contentResultCode = flowWorkspace.t8.resultCode;
                closeNumericWindowRequested = 0;
                gMenuWidgetTimedEntryFlowState.q->contentSelector = flowWorkspace.t8.resultDetailCode;
                gMenuWidgetTimedEntryFlowState.q->selectedValue = flowWorkspace.t8.selectedValue;
                MenuWidget_TryCopyCompositePageSelection(*(u32 *)((u8 *)flowWindow + 0xd4), (u8 *)gMenuWidgetTimedEntryFlowState.q + 0x458);
                if (gMenuWidgetTimedEntryFlowState.q->contentResultCode == 5) {
                    gMenuWidgetTimedEntryFlowState.q->compositePageSelection = (u32)gMenuWidgetTimedEntryFlowState.q + 0x458;
                    closeNumericWindowRequested = 1;
                } else {
                    gMenuWidgetTimedEntryFlowState.q->compositePageSelection = closeNumericWindowRequested;
                    if (gMenuWidgetTimedEntryFlowState.q->contentResultCode != 4 && gMenuWidgetTimedEntryFlowState.q->choiceType == 3) {
                        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) == 0) closeNumericWindowRequested = 1;
                    }
                }
                if (closeNumericWindowRequested != 0) UiWindow_RequestDefaultNumericWindowClose();
                return 0xd;
            } else {
                s32 nextSelectionValue;
                if (MenuWidget_CanChangeCompositeEntry(*(u32 *)((u8 *)flowWindow + 0xd4)) == 0) break;
                nextSelectionValue = MenuWidget_StepHostListSelection(flowWindow);
                if (nextSelectionValue == -1) break;
                MenuWidget_TryCopyCompositePageSelection(*(u32 *)((u8 *)flowWindow + 0xd4), &flowWorkspace.h4);
                MenuWidget_SetCompositeInputEnabled(*(u32 *)((u8 *)flowWindow + 0xd4), 0);
                nextSelectionValue = (u16)nextSelectionValue;
                MenuWidget_ReconfigureCompositeMenu(*(u32 *)((u8 *)flowWindow + 0xd4), gMenuWidgetTimedEntryFlowState.q->contentSelector, nextSelectionValue, &flowWorkspace.h4);
                flowWindow->f84.compositeRefreshPending = 1;
                {
                    MenuWidgetListSelectionSnapshotPrefix *listSnapshot = (MenuWidgetListSelectionSnapshotPrefix *)gMenuWidgetTimedEntryFlowState.q->listSelectionSnapshot;
                    if (listSnapshot != 0) {
                        R *currentListRecord = &gMenuWidgetTimedEntryFlowState.q->r[gMenuWidgetTimedEntryFlowState.q->listRecordIndex];
                        MenuWidgetListSelectionSnapshotRow *snapshotRow = (MenuWidgetListSelectionSnapshotRow *)((u8 *)listSnapshot + 6 + listSnapshot->selectedRowIndex * 8);
                        snapshotRow->b = currentListRecord->h4;
                        snapshotRow->c = nextSelectionValue;
                        snapshotRow->d = currentListRecord->b1;
                    }
                }
                Sound_PlayMenuEffect(8);
                break;
            }
        }
    case 13:
        *(u32 *)((u8 *)flowWindow + 0xd4) = MenuWidget_DestroyIfClosed(*(u32 *)((u8 *)flowWindow + 0xd4));
        if (*(u32 *)((u8 *)flowWindow + 0xd4) != 0) break;
        switch (gMenuWidgetTimedEntryFlowState.q->contentResultCode) {
        case 1:
        case 3:
        case 4:
            return 0xe;
        case 5:
            flowWindow->b81 = 1;
            return 0x18;
        case 2:
            if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.q->choiceType) != 0) return 8;
            gMenuWidgetTimedEntryFlowState.q->listSelectionSnapshot = 0;
            return 4;
        }
        break;
    case 14:
        flowWindow->messageActionCode = 0xc;
        flowWindow->f84.numberAdjustmentRequested = 0;
        flowWindow->f84.inventoryAdjustmentRequested = 0;
        return 0xf;
    case 15: {
        u32 messageActionCode;
        if (MenuWidget_ReadTimedMessageHostResult(*(u32 *)((u8 *)flowWindow + 0xc8), &flowWorkspace.h2) == 0) break;
        messageActionCode = ((MenuWidgetFlowResultView *)&flowWorkspace.h2)->resultDetailCode;
        switch (messageActionCode) {
        case 4:
            if (flowWindow->f84.numberAdjustmentRequested == 0) {
                UiWindow_AdjustDefaultAnimatedNumber(-flowWindow->numberAdjustmentAmount);
                flowWindow->f84.numberAdjustmentRequested = 1;
            }
            break;
        case 5:
            if (flowWindow->f84.inventoryAdjustmentRequested == 0) {
                s32 removalItemIndex;
                removalItemIndex = 0;
                goto c5;
            b5:
                Inventory_AdjustQuantity(flowWindow->e[removalItemIndex].itemId, (s8)-flowWindow->e[removalItemIndex].itemQuantity);
                removalItemIndex++;
            c5:
                if (removalItemIndex < flowWindow->inventoryAdjustmentCount) goto b5;
                flowWindow->f84.inventoryAdjustmentRequested = 1;
            }
            break;
        case 10:
            if (flowWindow->f84.inventoryAdjustmentRequested == 0) {
                s32 additionItemIndex;
                additionItemIndex = 0;
                goto c10;
            b10:
                Inventory_AdjustQuantity(flowWindow->e[additionItemIndex].itemId, (s8)flowWindow->e[additionItemIndex].itemQuantity);
                additionItemIndex++;
            c10:
                if (additionItemIndex < flowWindow->inventoryAdjustmentCount) goto b10;
                flowWindow->f84.inventoryAdjustmentRequested = 1;
            }
            break;
        }
        messageActionCode = ((MenuWidgetFlowResultView *)&flowWorkspace.h2)->resultDetailCode;
        flowWindow->messageActionCode = messageActionCode;
        if (messageActionCode == 4) {
            flowWindow->waitCountdown = 0x1e;
            return 0x10;
        }
        if (MenuWidget_AdvanceTimedMessageAndApplyActions(flowWindow) == 0) break;
        return 0x12;
    }
    case 16:
        if (flowWindow->messageActionCode == 4) {
            if (UiWindow_IsDefaultNumberAnimationComplete() == 0) break;
        }
        if (flowWindow->messageActionCode == 5) {
            if (UiWindow_IsRequestComplete(*(u32 *)((u8 *)flowWindow + 0xdc)) == 0) break;
            UiWindow_DestroyRequest(*(u32 *)((u8 *)flowWindow + 0xdc));
            *(u32 *)((u8 *)flowWindow + 0xdc) = 0;
        }
        if (flowWindow->waitCountdown != 0) {
            flowWindow->waitCountdown--;
            break;
        }
        if (MenuWidget_AdvanceTimedMessageAndApplyActions(flowWindow) != 0) return 0x12;
        return 0xf;
    case 17:
        if (flowWindow->messageActionCode == 5) {
            if (UiWindow_IsRequestComplete(*(u32 *)((u8 *)flowWindow + 0xdc)) == 0) break;
            UiWindow_DestroyRequest(*(u32 *)((u8 *)flowWindow + 0xdc));
            *(u32 *)((u8 *)flowWindow + 0xdc) = 0;
        }
        if (gMenuWidgetTimedEntryFlowState.q->choiceType == 3) {
            if (flowWindow->b7e != 1) return 4;
        }
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.q->choiceType) == 0) {
            if (flowWindow->f84.b2 != 0) return 0x17;
            gMenuWidgetTimedEntryFlowState.q->listSelectionSnapshot = 0;
            return 4;
        }
        return 8;
    case 18:
        *(u32 *)((u8 *)flowWindow + 0xc8) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)flowWindow + 0xc8));
        if (*(u32 *)((u8 *)flowWindow + 0xc8) != 0) break;
        if (flowWindow->messageActionCode == 5) {
            MI_CpuFill8(&flowWorkspace.w, 0, 0x34);
            flowWorkspace.w.f28 = (u32)flowWindow;
            flowWorkspace.w.h24 = 0xafee;
            if (flowWindow->inventoryAdjustmentCount >= 2) flowWorkspace.w.h24 = 0xafef;
            flowWorkspace.w.h2c = 3;
            MI_CpuFill8(&flowWorkspace.w, 0, 0x24);
            {
            u32 messageWindowFlags;
            flowWorkspace.w.f0 = 1;
            messageWindowFlags = *(u32 *)&flowWorkspace.w.f20; messageWindowFlags |= 8; messageWindowFlags &= ~1; messageWindowFlags |= 1;
            flowWorkspace.w.fc = 0;
            flowWorkspace.w.f18 = 0;
            flowWorkspace.w.f1c = 1;
            flowWorkspace.w.h10 = 0x7fff;
            flowWorkspace.w.h12 = 0x7fff;
            flowWorkspace.w.f4 = 0;
            flowWorkspace.w.f8 = 1;
            flowWorkspace.w.f0 = 1;
            *(u32 *)&flowWorkspace.w.f20 = messageWindowFlags;
            }
            *(u32 *)((u8 *)flowWindow + 0xdc) = UiWindow_CreateMessageRequest(&flowWorkspace.w);
            UiWindow_OpenRequest();
            return 0x11;
        }
        if (gMenuWidgetTimedEntryFlowState.q->choiceType == 3) {
            if (flowWindow->b7e != 1) return 4;
        }
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.q->choiceType) == 0) {
            if (flowWindow->f84.b2 != 0) return 0x17;
            gMenuWidgetTimedEntryFlowState.q->listSelectionSnapshot = 0;
            return 4;
        }
        return 8;
    case 21: {
        *(u32 *)((u8 *)flowWindow + 0xcc) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)flowWindow + 0xcc));
        if (*(u32 *)((u8 *)flowWindow + 0xcc) != 0) break;
        if (UiWindow_GetDefaultNumericWindowState() != 6) break;
        if (MenuWidget_ReadTimedMessageHostResult(*(u32 *)((u8 *)flowWindow + 0xc8), &flowWorkspace.h0) == 0) break;
        return 0x16;
    }
    case 22:
        *(u32 *)((u8 *)flowWindow + 0xc8) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)flowWindow + 0xc8));
        if (*(u32 *)((u8 *)flowWindow + 0xc8) != 0) break;
        return 0x19;
    case 23:
    case 24:
        if (flowWindow->f84.screenFadeWaitPending != 0) {
            if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
            flowWindow->f84.screenFadeWaitPending = 0;
        }
        if (UiWindow_GetDefaultNumericWindowState() == 6) return 0x19;
        break;
    }
    return 0;
}
