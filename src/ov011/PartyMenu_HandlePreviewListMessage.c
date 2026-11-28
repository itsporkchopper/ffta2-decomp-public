#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
    s32 pad1 : 10;
    s32 f11 : 1;
    s32 f12 : 1;
    s32 f13 : 1;
} PartyMenuPreviewContextAccess;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 padaa[0xc4 - 0xaa];
    u32 pad : 5;
    u32 b5 : 1;
} PartyMenuListChildAccess;

typedef struct PartyMenuPreviewWindowAccess PartyMenuPreviewWindowAccess;
typedef struct Msg Msg;
struct PartyMenuPreviewWindowAccess {
    u8 pad0[0x7c];
    PartyMenuListChildAccess *listChild;
    u8 pad80[4];
    PartyMenuPreviewContextAccess *context;
    u8 pad88[0x1dc - 0x88];
    void (*destroyMessageCallback)(PartyMenuPreviewWindowAccess *);
    u8 pad1e0[4];
    s32 (*f1e4)(PartyMenuPreviewWindowAccess *, Msg *);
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
    s32 f12 : 1;
    s32 f13 : 1;
    s32 f14 : 1;
};

struct Msg {
    u32 w0;
    u32 eventId;
    s32 rowIndex;
};

extern void PartyMenu_InitConfiguredWindow(PartyMenuPreviewWindowAccess *, Msg *);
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
extern s32 PartyMenu_DispatchWindowCallback(PartyMenuPreviewWindowAccess *, Msg *);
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
s32 PartyMenu_HandlePreviewListMessage(PartyMenuPreviewWindowAccess *self, Msg *msg) {
    s32 callbackResult;
    switch (msg->w0) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(self);
        self->f12 = self->context->f11;
        break;
    case 5:
        if (self->listChild != 0) {
            HitRects_Register((u8 *)self + 0x88);
        }
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(self);
        break;
    case 12:
        PartyMenu_ProcessPreviewListInput(self);
        break;
    case 8: {
        s32 v = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (v = 0, 1);
        Msg selectionEvent;
        s32 selectedRowIndex;
        if (self->listChild != 0) {
            self->listChild->b5 = v;
        }
        if (self->f13) {
            if (MenuTransition_IsIdle() == 0) {
                break;
            }
            PartyMenu_PreviewEquipmentItem(self);
            self->f13 = 0;
        }
        if (self->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->b1fc = 0;
            }
            if (self->b1fc == 0 && !self->f14) {
                UiObj_SetHitTestEnabled(self->listChild, 1);
            }
        } else if (self->f14) {
            UiObj_SetHitTestEnabled(self->listChild, 0);
            if (PartyMenu_PollWindowInput((u8 *)self + 0x1f4, (u8 *)self + 0x211, 0, self->choiceMode) != 0) {
                callbackResult = 0;
                if (self->windowResultCallback != 0) {
                    callbackResult = self->windowResultCallback(self, self->windowResult);
                }
                MapCursor_SetSuspended(0);
                self->f14 = 0;
                if (callbackResult == 0) {
                    UiObj_SetHitTestEnabled(self->listChild, 1);
                }
                selectionEvent.eventId = 0x8000;
                if (self->listChild != 0) {
                    PartyMenuListChildAccess *listChild = self->listChild;
                    selectedRowIndex = listChild->columnCount * (listChild->ha6 + listChild->ha4) + (listChild->ha8 + listChild->ha2);
                } else {
                    selectedRowIndex = 0;
                }
                selectionEvent.rowIndex = selectedRowIndex;
                PartyMenu_DispatchWindowCallback(self, &selectionEvent);
            }
        }
        break;
    }
    case 13:
        switch (msg->eventId - 0x8000) {
        case 0:
        case 3:
            PartyMenu_DispatchWindowCallback(self, msg);
            break;
        case 4:
            PartyMenu_CycleDisplayedAbilityGroup(self);
            break;
        case 5:
            UiTextPanel_SetPaletteFlashEnabledById(0x49, 0);
            UiTextPanel_SetPaletteFlashEnabledById(0x20, 0);
            if (self->f12) {
                if (self->context->f13) {
                    if (ItemInfo_RequestUnitTransition(PartyMenu_GetSelectedEntry(self), 0) != 0) {
                        self->f12 = 0;
                        self->f13 = 1;
                    }
                } else {
                    if (ItemInfo_RequestUnitTransitionForCurrentView(PartyMenu_GetSelectedEntry(self)) != 0) {
                        self->f12 = 0;
                        self->f13 = 1;
                    }
                }
            } else {
                if (ItemInfo_RequestItemTransition(self->requestArgument1, 0, 0) != 0) {
                    self->f12 = 1;
                    self->f13 = 1;
                }
            }
            if (self->f13) {
                Sound_PlayMenuEffect(0x10);
                self->b1fc = 6;
                UiObj_SetHitTestEnabled(self->listChild, 0);
            }
            break;
        case 1:
            if (self->f1e4 != 0) {
                callbackResult = self->f1e4(self, msg);
                if (callbackResult == 2) {
                    if (HelpWindow_IsReady() != 0) {
                        HelpWindow_RequestClose();
                        self->b1fc = 6;
                    }
                    self->f14 = 1;
                    self->messageWindowId = PartyMenu_CreateMessageWindow(self->messageId, (u8 *)self + 0x1f8, 1, 0, 0);
                    UiObj_SetHitTestEnabled(self->listChild, 0);
                }
                return callbackResult;
            }
            return 1;
        case 2:
            UiTextPanel_SetPaletteFlashEnabledById(0x49, 1);
            self->context->f12 = 0;
            self->context->f11 = self->f12;
            PartyMenu_BeginLinkedWindowHide(self);
            UiTextPanel_HideById(0x25);
            if (self->requestArgument2 != -1) {
                self->context->f12 = 1;
                UiTextPanel_HideById(0x20);
                if (HelpWindow_IsReady() != 0) {
                    HelpWindow_RequestClose();
                    self->b1fc = 6;
                }
            }
            break;
        }
        break;
    case 4:
        if (self->listChild != 0) {
            HitRects_Unregister((u8 *)self + 0x88);
        }
        UiTextPanel_HideById(0x41);
        break;
    case 2:
        if (self->destroyMessageCallback != 0) {
            self->destroyMessageCallback(self);
        }
        PartyMenu_FreeWindowStorage(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
