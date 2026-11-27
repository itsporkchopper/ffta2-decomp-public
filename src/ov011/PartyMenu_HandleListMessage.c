#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pad9[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 padaa[0xc4 - 0xaa];
    u32 pad5 : 5;
    u32 f5 : 1;
} PartyMenuListChildAccess;

typedef struct {
    u32 *task;
    u8 pad4[0xc8 - 4];
    void *c8;
} PartyMenuListContextAccess;

typedef struct {
    s32 w0;
    s32 eventId;
    s32 rowIndex;
} Msg;

typedef struct PartyMenuListWindowAccess PartyMenuListWindowAccess;
struct PartyMenuListWindowAccess {
    u8 pad0[0x7c];
    PartyMenuListChildAccess *listChild;
    u8 pad80[4];
    PartyMenuListContextAccess *context;
    u8 x88[0x1dc - 0x88];
    void (*destroyMessageCallback)(PartyMenuListWindowAccess *);
    u8 pad1e0[4];
    s32 (*cb1e4)(PartyMenuListWindowAccess *, u32 *);
    void (*cb1e8)(PartyMenuListWindowAccess *);
    s32 (*cb1ec)(PartyMenuListWindowAccess *, u32 *);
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
    s32 f8 : 1;
    s32 pad9 : 5;
    s32 f14 : 1;
    s32 f15 : 1;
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

s32 PartyMenu_HandleListMessage(PartyMenuListWindowAccess *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(self);
        if (UiWindow_GetSharedMessageWindowState(0) == 0) {
            self->f8 = 1;
        }
        break;
    case 5:
        if (self->listChild != 0) {
            HitRects_Register((u8 *)self + 0x88);
        }
        break;
    case 4:
        if (self->listChild != 0) {
            HitRects_Unregister((u8 *)self + 0x88);
        }
        PartyMenu_UpdateAuxiliaryItemPanels(self);
        UiTextPanel_HideById(0x22);
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(self);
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
        if (UiList_HandleInput(self->listChild, pressedInputBits, repeatInputBits, heldInputBits, touchFlags) == 0) {
            if (pressedInputBits & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(self->listChild, 0x8003);
            } else if (repeatInputBits & 0x300) {
                self->repeatInputBits = repeatInputBits;
                UiList_SendIndexedControlEvent(self->listChild, 0x8004);
            } else if (pressedInputBits & 0x400) {
                if (UiTextPanel_GetStateById(0x22) == 4) {
                    UiList_SendIndexedControlEvent(self->listChild, 0x8005);
                }
            }
        }
        break;
    }
    case 8: {
        u32 v = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (v = 0, 1);
        if (self->listChild != 0) {
            self->listChild->f5 = v;
        }
        if (self->b1fc != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->b1fc = 0;
            }
            if (self->f8) {
                if (PartyMenu_TryShowUnitMessageWindow(PartyMenu_GetSelectedEntry(self)) != 0) {
                    self->f8 = 0;
                }
            }
            if (self->b1fc == 0 && !self->f14 && !self->f15) {
                UiObj_SetHitTestEnabled(self->listChild, 1);
            }
        } else if (self->f14) {
            UiObj_SetHitTestEnabled(self->listChild, 0);
            if (PartyMenu_PollWindowInput(&self->messageWindowId, &self->windowResult, 0, self->choiceMode) != 0) {
                s32 callbackResult = 0;
                Msg selectionEvent;
                s32 idx;
                if (self->windowResultCallback != 0) {
                    callbackResult = self->windowResultCallback(self, self->windowResult);
                }
                MapCursor_SetSuspended(0);
                self->f14 = 0;
                if (callbackResult == 0) {
                    UiObj_SetHitTestEnabled(self->listChild, 1);
                }
                selectionEvent.eventId = 0x8000;
                if (self->listChild == 0) {
                    idx = 0;
                } else {
                    idx = self->listChild->columnCount * (self->listChild->ha6 + self->listChild->ha4) + (self->listChild->ha8 + self->listChild->ha2);
                }
                selectionEvent.rowIndex = idx;
                PartyMenu_DispatchWindowCallback(self, &selectionEvent);
                if (self->b1fc == 0 && !self->f15) {
                    UiObj_SetHitTestEnabled(self->listChild, 1);
                }
            }
        } else if (self->f15) {
            UiObj_SetHitTestEnabled(self->listChild, 0);
            if (PartyMenu_PollWindowInput(&self->messageWindowId, 0, self->lo, 0) != 0) {
                MapCursor_SetSuspended(0);
                self->f15 = 0;
                PartyMenu_BeginLinkedWindowHide(self);
                UiWindow_HideSharedMessageWindow(0);
            }
        }
        break;
    }
    case 13:
        switch (msg[1] - 0x8000) {
        case 0:
        case 3:
            PartyMenu_DispatchWindowCallback(self, msg);
            break;
        case 1:
            if (self->cb1e4 != 0) {
                s32 callbackResult = self->cb1e4(self, msg);
                if (callbackResult >= 0) {
                    return callbackResult;
                }
                PartyMenu_BeginListMessage(self);
                return 1;
            }
            return 1;
        case 2:
            PartyMenu_BeginLinkedWindowHide(self);
            break;
        case 4:
            if (PartyMenu_PollUnitCycleInput(self->context, self->repeatInputBits) == 0x11) {
                self->context->task[2] = 0x15;
                self->context->c8 = self;
                if (self->cb1e8 != 0) {
                    self->cb1e8(self);
                }
                self->selectionEventResult = PartyMenu_DispatchWindowCallback(self, msg);
                self->b1fc = 0;
                if (self->selectionEventResult == 0) {
                    UiObj_SetHitTestEnabled(self->listChild, 0);
                }
            }
            break;
        case 5:
            if (self->cb1ec != 0) {
                if (self->cb1ec(self, msg) != 0) {
                    PartyMenu_BeginListMessage(self);
                }
            }
            break;
        }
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
