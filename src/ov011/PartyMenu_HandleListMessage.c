#pragma opt_propagation off
#include "pad.h"
#include "party_menu.h"

typedef struct {
    s32 messageKind;
    s32 eventId;
    s32 rowIndex;
} PartyMenuListControlEvent;

extern void PartyMenu_InitConfiguredWindow(PartyMenuListWindow *, u32 *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuListWindow *);
extern void PartyMenu_UpdateAuxiliaryItemPanels(PartyMenuListWindow *);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuListWindow *);
extern s32 PartyMenu_DispatchWindowCallback(PartyMenuListWindow *, void *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuListWindow *);
extern void PartyMenu_BeginListMessage(PartyMenuListWindow *);
extern s32 PartyMenu_FreeWindowStorage(PartyMenuListWindow *);
extern s32 PartyMenu_PollUnitCycleInput(PartyMenuContext *, u16);
extern s32 PartyMenu_TryShowUnitMessageWindow(u8 *);
extern s32 PartyMenu_PollWindowInput(s32 *, u8 *, u8, u32);
extern void *PartyMenu_GetSelectedEntry(PartyMenuListWindow *);
extern s32 UiWindow_GetSharedMessageWindowState(s32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiTextPanel_HideById(s32);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiTextPanel_GetStateById(s32);
extern s32 UiList_HandleInput(UiList *, u32, u32, u32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(UiList *, s32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(UiList *, s32);
extern void MapCursor_SetSuspended(s32);
extern void UiWindow_HideSharedMessageWindow(s32);
extern s32 Stub_ReturnZero(PartyMenuListWindow *, s32);

s32 PartyMenu_HandleListMessage(PartyMenuListWindow *window, u32 *message) {
    switch (message[0]) {
    case 1:
        PartyMenu_InitConfiguredWindow(window, message);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(window);
        if (UiWindow_GetSharedMessageWindowState(0) == 0) {
            window->flags.unitMessageRefreshPending = 1;
        }
        break;
    case 5:
        if (window->listChild != 0) {
            HitRects_Register(window->hitRects);
        }
        break;
    case 4:
        if (window->listChild != 0) {
            HitRects_Unregister(window->hitRects);
        }
        PartyMenu_UpdateAuxiliaryItemPanels(window);
        UiTextPanel_HideById(0x22);
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(window);
        break;
    case 12: {
        u32 pressedInputBits = Pad_GetPressed();
        u32 repeatInputBits = Pad_GetRepeat();
        u32 heldInputBits = Pad_GetHeld();
        u32 touchFlags = Touch_GetFlags();
        if (touchFlags & 2) {
            if (UiTextPanel_GetTouchStateById(0x22) == 3) {
                pressedInputBits = 0x400;
            } else if (UiTextPanel_GetTouchStateById(0x20) == 3) {
                pressedInputBits = 0x800;
            }
        }
        if (UiList_HandleInput(window->listChild, pressedInputBits, repeatInputBits, heldInputBits, touchFlags) == 0) {
            if (pressedInputBits & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(window->listChild, 0x8003);
            } else if (repeatInputBits & 0x300) {
                window->repeatInputBits = repeatInputBits;
                UiList_SendIndexedControlEvent(window->listChild, 0x8004);
            } else if (pressedInputBits & 0x400) {
                if (UiTextPanel_GetStateById(0x22) == 4) {
                    UiList_SendIndexedControlEvent(window->listChild, 0x8005);
                }
            }
        }
        break;
    }
    case 8: {
        u32 listInputReady = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (listInputReady = 0, 1);
        if (window->listChild != 0) {
            window->listChild->inputEnabled = listInputReady;
        }
        if (window->hitTestHoldState != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                window->hitTestHoldState = 0;
            }
            if (window->flags.unitMessageRefreshPending) {
                if (PartyMenu_TryShowUnitMessageWindow(PartyMenu_GetSelectedEntry(window)) != 0) {
                    window->flags.unitMessageRefreshPending = 0;
                }
            }
            if (window->hitTestHoldState == 0 && !window->flags.messageWindowPending && !window->flags.plainMessagePending) {
                UiObj_SetHitTestEnabled(window->listChild, 1);
            }
        } else if (window->flags.messageWindowPending) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput(&window->messageWindowId, &window->windowResult, 0, window->messageChoiceMode) != 0) {
                s32 callbackResult = 0;
                PartyMenuListControlEvent selectionEvent;
                s32 selectedRowIndex;
                if (window->windowResultCallback != 0) {
                    callbackResult = window->windowResultCallback(window, window->windowResult);
                }
                MapCursor_SetSuspended(0);
                window->flags.messageWindowPending = 0;
                if (callbackResult == 0) {
                    UiObj_SetHitTestEnabled(window->listChild, 1);
                }
                selectionEvent.eventId = 0x8000;
                if (window->listChild == 0) {
                    selectedRowIndex = 0;
                } else {
                    selectedRowIndex = window->listChild->columnCount * (window->listChild->scrollRow + window->listChild->cursorRow) + (window->listChild->scrollColumn + window->listChild->cursorColumn);
                }
                selectionEvent.rowIndex = selectedRowIndex;
                PartyMenu_DispatchWindowCallback(window, &selectionEvent);
                if (window->hitTestHoldState == 0 && !window->flags.plainMessagePending) {
                    UiObj_SetHitTestEnabled(window->listChild, 1);
                }
            }
        } else if (window->flags.plainMessagePending) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput(&window->messageWindowId, 0, window->flags.messageWindowFlags, 0) != 0) {
                MapCursor_SetSuspended(0);
                window->flags.plainMessagePending = 0;
                PartyMenu_BeginLinkedWindowHide(window);
                UiWindow_HideSharedMessageWindow(0);
            }
        }
        break;
    }
    case 13:
        switch (message[1] - 0x8000) {
        case 0:
        case 3:
            PartyMenu_DispatchWindowCallback(window, message);
            break;
        case 1:
            if (window->confirmationCallback != 0) {
                s32 callbackResult = window->confirmationCallback(window, message);
                if (callbackResult >= 0) {
                    return callbackResult;
                }
                PartyMenu_BeginListMessage(window);
                return 1;
            }
            return 1;
        case 2:
            PartyMenu_BeginLinkedWindowHide(window);
            break;
        case 4:
            if (PartyMenu_PollUnitCycleInput(window->context, window->repeatInputBits) == 0x11) {
                window->context->task[2] = 0x15;
                window->context->hitTestResumeWindow = window;
                if (window->unitCycleRefreshCallback != 0) {
                    window->unitCycleRefreshCallback(window);
                }
                window->selectionEventResult = PartyMenu_DispatchWindowCallback(window, message);
                window->hitTestHoldState = 0;
                if (window->selectionEventResult == 0) {
                    UiObj_SetHitTestEnabled(window->listChild, 0);
                }
            }
            break;
        case 5:
            if (window->auxiliaryActionCallback != 0) {
                if (window->auxiliaryActionCallback(window, message) != 0) {
                    PartyMenu_BeginListMessage(window);
                }
            }
            break;
        }
        break;
    case 2:
        if (window->cleanupCallback != 0) {
            window->cleanupCallback(window);
        }
        PartyMenu_FreeWindowStorage(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
