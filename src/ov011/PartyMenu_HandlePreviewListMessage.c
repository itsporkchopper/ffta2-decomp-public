#include "party_menu.h"

typedef struct PartyMenuPreviewControlEvent PartyMenuPreviewControlEvent;
struct PartyMenuPreviewControlEvent {
    u32 messageKind;
    u32 eventId;
    s32 rowIndex;
};

extern void PartyMenu_InitConfiguredWindow(PartyMenuListWindow *, u32 *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuListWindow *);
extern void HitRects_Register(void *);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuListWindow *);
extern void PartyMenu_ProcessPreviewListInput(PartyMenuListWindow *);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 MenuTransition_IsIdle(void);
extern void PartyMenu_PreviewEquipmentItem(PartyMenuListWindow *);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, s32, s32);
extern void MapCursor_SetSuspended(s32);
extern s32 PartyMenu_DispatchWindowCallback(PartyMenuListWindow *, void *);
extern void PartyMenu_CycleDisplayedAbilityGroup(PartyMenuListWindow *);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern void *PartyMenu_GetSelectedEntry(PartyMenuListWindow *);
extern s32 ItemInfo_RequestUnitTransition(void *, s32);
extern s32 ItemInfo_RequestUnitTransitionForCurrentView(void *);
extern s32 ItemInfo_RequestItemTransition(u16, s32, s32);
extern void Sound_PlayMenuEffect(s32);
extern void HelpWindow_RequestClose(void);
extern s32 PartyMenu_CreateMessageWindow(u32, void *, s32, s32, s32);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuListWindow *);
extern void UiTextPanel_HideById(s32);
extern void HitRects_Unregister(void *);
extern s32 PartyMenu_FreeWindowStorage(PartyMenuListWindow *);
extern s32 Stub_ReturnZero(PartyMenuListWindow *, s32);

#pragma opt_propagation off
s32 PartyMenu_HandlePreviewListMessage(PartyMenuListWindow *window, PartyMenuPreviewControlEvent *message) {
    s32 callbackResult;
    switch (message->messageKind) {
    case 1:
        PartyMenu_InitConfiguredWindow(window, (u32 *)message);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(window);
        window->flags.itemViewSelected = window->context->flags.rememberedItemViewSelected;
        break;
    case 5:
        if (window->listChild != 0) {
            HitRects_Register(window->hitRects);
        }
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(window);
        break;
    case 12:
        PartyMenu_ProcessPreviewListInput(window);
        break;
    case 8: {
        s32 listInputReady = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (listInputReady = 0, 1);
        PartyMenuPreviewControlEvent selectionEvent;
        s32 selectedRowIndex;
        if (window->listChild != 0) {
            window->listChild->inputEnabled = listInputReady;
        }
        if (window->flags.unk_21c_13) {
            if (MenuTransition_IsIdle() == 0) {
                break;
            }
            PartyMenu_PreviewEquipmentItem(window);
            window->flags.unk_21c_13 = 0;
        }
        if (window->hitTestHoldState != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                window->hitTestHoldState = 0;
            }
            if (window->hitTestHoldState == 0 && !window->flags.messageWindowPending) {
                UiObj_SetHitTestEnabled(window->listChild, 1);
            }
        } else if (window->flags.messageWindowPending) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput(&window->messageWindowId, &window->windowResult, 0, window->messageChoiceMode) != 0) {
                callbackResult = 0;
                if (window->windowResultCallback != 0) {
                    callbackResult = window->windowResultCallback(window, window->windowResult);
                }
                MapCursor_SetSuspended(0);
                window->flags.messageWindowPending = 0;
                if (callbackResult == 0) {
                    UiObj_SetHitTestEnabled(window->listChild, 1);
                }
                selectionEvent.eventId = 0x8000;
                if (window->listChild != 0) {
                    UiList *listChild = window->listChild;
                    selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
                } else {
                    selectedRowIndex = 0;
                }
                selectionEvent.rowIndex = selectedRowIndex;
                PartyMenu_DispatchWindowCallback(window, &selectionEvent);
            }
        }
        break;
    }
    case 13:
        switch (message->eventId - 0x8000) {
        case 0:
        case 3:
            PartyMenu_DispatchWindowCallback(window, message);
            break;
        case 4:
            PartyMenu_CycleDisplayedAbilityGroup(window);
            break;
        case 5:
            UiTextPanel_SetPaletteFlashEnabledById(0x49, 0);
            UiTextPanel_SetPaletteFlashEnabledById(0x20, 0);
            if (window->flags.itemViewSelected) {
                if (window->context->flags.unk_620_13) {
                    if (ItemInfo_RequestUnitTransition(PartyMenu_GetSelectedEntry(window), 0) != 0) {
                        window->flags.itemViewSelected = 0;
                        window->flags.unk_21c_13 = 1;
                    }
                } else {
                    if (ItemInfo_RequestUnitTransitionForCurrentView(PartyMenu_GetSelectedEntry(window)) != 0) {
                        window->flags.itemViewSelected = 0;
                        window->flags.unk_21c_13 = 1;
                    }
                }
            } else {
                if (ItemInfo_RequestItemTransition(window->requestArguments[1], 0, 0) != 0) {
                    window->flags.itemViewSelected = 1;
                    window->flags.unk_21c_13 = 1;
                }
            }
            if (window->flags.unk_21c_13) {
                Sound_PlayMenuEffect(0x10);
                window->hitTestHoldState = 6;
                UiObj_SetHitTestEnabled(window->listChild, 0);
            }
            break;
        case 1:
            if (window->confirmationCallback != 0) {
                callbackResult = window->confirmationCallback(window, message);
                if (callbackResult == 2) {
                    if (HelpWindow_IsReady() != 0) {
                        HelpWindow_RequestClose();
                        window->hitTestHoldState = 6;
                    }
                    window->flags.messageWindowPending = 1;
                    window->messageWindowId = PartyMenu_CreateMessageWindow(window->messageId, &window->messageChoiceMode, 1, 0, 0);
                    UiObj_SetHitTestEnabled(window->listChild, 0);
                }
                return callbackResult;
            }
            return 1;
        case 2:
            UiTextPanel_SetPaletteFlashEnabledById(0x49, 1);
            window->context->flags.unk_620_12 = 0;
            window->context->flags.rememberedItemViewSelected = window->flags.itemViewSelected;
            PartyMenu_BeginLinkedWindowHide(window);
            UiTextPanel_HideById(0x25);
            if (window->requestArguments[2] != -1) {
                window->context->flags.unk_620_12 = 1;
                UiTextPanel_HideById(0x20);
                if (HelpWindow_IsReady() != 0) {
                    HelpWindow_RequestClose();
                    window->hitTestHoldState = 6;
                }
            }
            break;
        }
        break;
    case 4:
        if (window->listChild != 0) {
            HitRects_Unregister(window->hitRects);
        }
        UiTextPanel_HideById(0x41);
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
