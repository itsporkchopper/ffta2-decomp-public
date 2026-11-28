#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pad9[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
    u8 padaa[0xc4 - 0xaa];
    u32 pad5 : 5;
    u32 inputReady : 1;
} PartyMenuListChildAccess;

typedef struct {
    u32 *task;
    u8 pad4[0xc8 - 4];
    void *hitTestResumeWindow;
} PartyMenuListContextAccess;

typedef struct {
    s32 messageKind;
    s32 eventId;
    s32 rowIndex;
} PartyMenuListControlEvent;

typedef struct PartyMenuListWindowAccess PartyMenuListWindowAccess;
struct PartyMenuListWindowAccess {
    u8 pad0[0x7c];
    PartyMenuListChildAccess *listChild;
    u8 pad80[4];
    PartyMenuListContextAccess *context;
    u8 x88[0x1dc - 0x88];
    void (*destroyMessageCallback)(PartyMenuListWindowAccess *);
    u8 pad1e0[4];
    s32 (*confirmCallback)(PartyMenuListWindowAccess *, u32 *);
    void (*unitCycleCallback)(PartyMenuListWindowAccess *);
    s32 (*messageRequestCallback)(PartyMenuListWindowAccess *, u32 *);
    s32 (*windowResultCallback)(PartyMenuListWindowAccess *, u8);
    s32 messageWindowId;
    u32 choiceMode;
    s8 b1fc;
    s8 selectionEventResult;
    u16 h1fe;
    u16 repeatInputBits;
    u8 pad202[0x211 - 0x202];
    u8 windowResult;
    u8 pad212[0x21c - 0x212];
    u32 lo : 8;
    s32 unitMessageRefreshPending : 1;
    s32 pad9 : 5;
    s32 messageWindowPending : 1;
    s32 hideAfterMessagePending : 1;
};

extern void PartyMenu_InitConfiguredWindow(PartyMenuListWindowAccess *, u32 *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuListWindowAccess *);
extern void PartyMenu_UpdateAuxiliaryItemPanels(PartyMenuListWindowAccess *);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuListWindowAccess *);
extern s32 PartyMenu_DispatchWindowCallback(PartyMenuListWindowAccess *, void *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuListWindowAccess *);
extern void PartyMenu_BeginListMessage(PartyMenuListWindowAccess *);
extern void PartyMenu_FreeWindowStorage(PartyMenuListWindowAccess *);
extern s32 PartyMenu_PollUnitCycleInput(PartyMenuListContextAccess *, u16);
extern s32 PartyMenu_TryShowUnitMessageWindow(u8 *);
extern s32 PartyMenu_PollWindowInput(s32 *, u8 *, u8, u32);
extern u8 *PartyMenu_GetSelectedEntry(PartyMenuListWindowAccess *);
extern s32 UiWindow_GetSharedMessageWindowState(s32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiTextPanel_HideById(s32);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiTextPanel_GetStateById(s32);
extern s32 UiList_HandleInput(PartyMenuListChildAccess *, u32, u32, u32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(PartyMenuListChildAccess *, s32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(PartyMenuListChildAccess *, s32);
extern void MapCursor_SetSuspended(s32);
extern void UiWindow_HideSharedMessageWindow(s32);
extern s32 Stub_ReturnZero(PartyMenuListWindowAccess *, s32);

s32 PartyMenu_HandleListMessage(PartyMenuListWindowAccess *window, u32 *message) {
    switch (message[0]) {
    case 1:
        PartyMenu_InitConfiguredWindow(window, message);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(window);
        if (UiWindow_GetSharedMessageWindowState(0) == 0) {
            window->unitMessageRefreshPending = 1;
        }
        break;
    case 5:
        if (window->listChild != 0) {
            HitRects_Register((u8 *)window + 0x88);
        }
        break;
    case 4:
        if (window->listChild != 0) {
            HitRects_Unregister((u8 *)window + 0x88);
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
            window->listChild->inputReady = listInputReady;
        }
        if (window->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                window->b1fc = 0;
            }
            if (window->unitMessageRefreshPending) {
                if (PartyMenu_TryShowUnitMessageWindow(PartyMenu_GetSelectedEntry(window)) != 0) {
                    window->unitMessageRefreshPending = 0;
                }
            }
            if (window->b1fc == 0 && !window->messageWindowPending && !window->hideAfterMessagePending) {
                UiObj_SetHitTestEnabled(window->listChild, 1);
            }
        } else if (window->messageWindowPending) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput(&window->messageWindowId, &window->windowResult, 0, window->choiceMode) != 0) {
                s32 callbackResult = 0;
                PartyMenuListControlEvent selectionEvent;
                s32 selectedRowIndex;
                if (window->windowResultCallback != 0) {
                    callbackResult = window->windowResultCallback(window, window->windowResult);
                }
                MapCursor_SetSuspended(0);
                window->messageWindowPending = 0;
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
                if (window->b1fc == 0 && !window->hideAfterMessagePending) {
                    UiObj_SetHitTestEnabled(window->listChild, 1);
                }
            }
        } else if (window->hideAfterMessagePending) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput(&window->messageWindowId, 0, window->lo, 0) != 0) {
                MapCursor_SetSuspended(0);
                window->hideAfterMessagePending = 0;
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
            if (window->confirmCallback != 0) {
                s32 callbackResult = window->confirmCallback(window, message);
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
                if (window->unitCycleCallback != 0) {
                    window->unitCycleCallback(window);
                }
                window->selectionEventResult = PartyMenu_DispatchWindowCallback(window, message);
                window->b1fc = 0;
                if (window->selectionEventResult == 0) {
                    UiObj_SetHitTestEnabled(window->listChild, 0);
                }
            }
            break;
        case 5:
            if (window->messageRequestCallback != 0) {
                if (window->messageRequestCallback(window, message) != 0) {
                    PartyMenu_BeginListMessage(window);
                }
            }
            break;
        }
        break;
    case 2:
        if (window->destroyMessageCallback != 0) {
            window->destroyMessageCallback(window);
        }
        PartyMenu_FreeWindowStorage(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
