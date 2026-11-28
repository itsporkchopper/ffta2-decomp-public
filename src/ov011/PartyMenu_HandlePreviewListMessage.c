#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
    s32 pad1 : 10;
    s32 rememberedItemViewSelected : 1;
    s32 f12 : 1;
    s32 f13 : 1;
} PartyMenuPreviewContextAccess;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pada0[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
    u8 padaa[0xc4 - 0xaa];
    u32 pad : 5;
    u32 inputReady : 1;
} PartyMenuListChildAccess;

typedef struct PartyMenuPreviewWindowAccess PartyMenuPreviewWindowAccess;
typedef struct PartyMenuPreviewControlEvent PartyMenuPreviewControlEvent;
struct PartyMenuPreviewWindowAccess {
    u8 pad0[0x7c];
    PartyMenuListChildAccess *listChild;
    u8 pad80[4];
    PartyMenuPreviewContextAccess *context;
    u8 pad88[0x1dc - 0x88];
    void (*destroyMessageCallback)(PartyMenuPreviewWindowAccess *);
    u8 pad1e0[4];
    s32 (*confirmCallback)(PartyMenuPreviewWindowAccess *, PartyMenuPreviewControlEvent *);
    u8 pad1e8[0x1f0 - 0x1e8];
    s32 (*windowResultCallback)(PartyMenuPreviewWindowAccess *, u8);
    s32 messageWindowId;
    s32 choiceMode;
    s8 b1fc;
    u8 pad1fd[0x208 - 0x1fd];
    s32 requestArgument1;
    s32 requestArgument2;
    u8 pad210;
    u8 windowResult;
    u16 messageId;
    u8 pad214[0x21c - 0x214];
    s32 lo : 12;
    s32 itemViewSelected : 1;
    s32 equipmentPreviewRefreshPending : 1;
    s32 messageWindowPending : 1;
};

struct PartyMenuPreviewControlEvent {
    u32 messageKind;
    u32 eventId;
    s32 rowIndex;
};

extern void PartyMenu_InitConfiguredWindow(PartyMenuPreviewWindowAccess *, PartyMenuPreviewControlEvent *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuPreviewWindowAccess *);
extern void HitRects_Register(void *);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuPreviewWindowAccess *);
extern void PartyMenu_ProcessPreviewListInput(PartyMenuPreviewWindowAccess *);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 MenuTransition_IsIdle(void);
extern void PartyMenu_PreviewEquipmentItem(PartyMenuPreviewWindowAccess *);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, s32, s32);
extern void MapCursor_SetSuspended(s32);
extern s32 PartyMenu_DispatchWindowCallback(PartyMenuPreviewWindowAccess *, PartyMenuPreviewControlEvent *);
extern void PartyMenu_CycleDisplayedAbilityGroup(PartyMenuPreviewWindowAccess *);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern void *PartyMenu_GetSelectedEntry(PartyMenuPreviewWindowAccess *);
extern s32 ItemInfo_RequestUnitTransition(void *, s32);
extern s32 ItemInfo_RequestUnitTransitionForCurrentView(void *);
extern s32 ItemInfo_RequestItemTransition(u16, s32, s32);
extern void Sound_PlayMenuEffect(s32);
extern void HelpWindow_RequestClose(void);
extern s32 PartyMenu_CreateMessageWindow(u32, void *, s32, s32, s32);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuPreviewWindowAccess *);
extern void UiTextPanel_HideById(s32);
extern void HitRects_Unregister(void *);
extern void PartyMenu_FreeWindowStorage(PartyMenuPreviewWindowAccess *);
extern s32 Stub_ReturnZero(PartyMenuPreviewWindowAccess *, s32);

#pragma opt_propagation off
s32 PartyMenu_HandlePreviewListMessage(PartyMenuPreviewWindowAccess *window, PartyMenuPreviewControlEvent *message) {
    s32 callbackResult;
    switch (message->messageKind) {
    case 1:
        PartyMenu_InitConfiguredWindow(window, message);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(window);
        window->itemViewSelected = window->context->rememberedItemViewSelected;
        break;
    case 5:
        if (window->listChild != 0) {
            HitRects_Register((u8 *)window + 0x88);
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
            window->listChild->inputReady = listInputReady;
        }
        if (window->equipmentPreviewRefreshPending) {
            if (MenuTransition_IsIdle() == 0) {
                break;
            }
            PartyMenu_PreviewEquipmentItem(window);
            window->equipmentPreviewRefreshPending = 0;
        }
        if (window->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                window->b1fc = 0;
            }
            if (window->b1fc == 0 && !window->messageWindowPending) {
                UiObj_SetHitTestEnabled(window->listChild, 1);
            }
        } else if (window->messageWindowPending) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput((u8 *)window + 0x1f4, (u8 *)window + 0x211, 0, window->choiceMode) != 0) {
                callbackResult = 0;
                if (window->windowResultCallback != 0) {
                    callbackResult = window->windowResultCallback(window, window->windowResult);
                }
                MapCursor_SetSuspended(0);
                window->messageWindowPending = 0;
                if (callbackResult == 0) {
                    UiObj_SetHitTestEnabled(window->listChild, 1);
                }
                selectionEvent.eventId = 0x8000;
                if (window->listChild != 0) {
                    PartyMenuListChildAccess *listChild = window->listChild;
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
            if (window->itemViewSelected) {
                if (window->context->f13) {
                    if (ItemInfo_RequestUnitTransition(PartyMenu_GetSelectedEntry(window), 0) != 0) {
                        window->itemViewSelected = 0;
                        window->equipmentPreviewRefreshPending = 1;
                    }
                } else {
                    if (ItemInfo_RequestUnitTransitionForCurrentView(PartyMenu_GetSelectedEntry(window)) != 0) {
                        window->itemViewSelected = 0;
                        window->equipmentPreviewRefreshPending = 1;
                    }
                }
            } else {
                if (ItemInfo_RequestItemTransition(window->requestArgument1, 0, 0) != 0) {
                    window->itemViewSelected = 1;
                    window->equipmentPreviewRefreshPending = 1;
                }
            }
            if (window->equipmentPreviewRefreshPending) {
                Sound_PlayMenuEffect(0x10);
                window->b1fc = 6;
                UiObj_SetHitTestEnabled(window->listChild, 0);
            }
            break;
        case 1:
            if (window->confirmCallback != 0) {
                callbackResult = window->confirmCallback(window, message);
                if (callbackResult == 2) {
                    if (HelpWindow_IsReady() != 0) {
                        HelpWindow_RequestClose();
                        window->b1fc = 6;
                    }
                    window->messageWindowPending = 1;
                    window->messageWindowId = PartyMenu_CreateMessageWindow(window->messageId, (u8 *)window + 0x1f8, 1, 0, 0);
                    UiObj_SetHitTestEnabled(window->listChild, 0);
                }
                return callbackResult;
            }
            return 1;
        case 2:
            UiTextPanel_SetPaletteFlashEnabledById(0x49, 1);
            window->context->f12 = 0;
            window->context->rememberedItemViewSelected = window->itemViewSelected;
            PartyMenu_BeginLinkedWindowHide(window);
            UiTextPanel_HideById(0x25);
            if (window->requestArgument2 != -1) {
                window->context->f12 = 1;
                UiTextPanel_HideById(0x20);
                if (HelpWindow_IsReady() != 0) {
                    HelpWindow_RequestClose();
                    window->b1fc = 6;
                }
            }
            break;
        }
        break;
    case 4:
        if (window->listChild != 0) {
            HitRects_Unregister((u8 *)window + 0x88);
        }
        UiTextPanel_HideById(0x41);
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
