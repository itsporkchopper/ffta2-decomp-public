#pragma opt_propagation off
#include "types.h"

struct PartyMenuUnitTypeWindowAccess;

typedef struct {
    u8 pad0[0xc4];
    u32 pad : 5;
    u32 f5 : 1;
} PartyMenuUnitTypeListAccess;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} PartyMenuTaskControlAccess;

typedef struct {
    PartyMenuTaskControlAccess *task;
    u8 pad4[0xc8 - 4];
    struct PartyMenuUnitTypeWindowAccess *sourceWindow;
} PartyMenuUnitTypeContextAccess;

typedef struct PartyMenuUnitTypeWindowAccess {
    u8 pad0[0x7c];
    PartyMenuUnitTypeListAccess *listChild;
    u32 w80;
    PartyMenuUnitTypeContextAccess *context;
    u8 x88[0x1dc - 0x88];
    void (*destroyMessageCallback)(struct PartyMenuUnitTypeWindowAccess *);
    u32 w1e0;
    s32 (*indexedEventCallback)(struct PartyMenuUnitTypeWindowAccess *, u32 *);
    void (*beforeActionCallback)(struct PartyMenuUnitTypeWindowAccess *);
    u8 pad1ec[0x1fc - 0x1ec];
    s8 hitTestResumeGate;
    s8 selectionEventResult;
    u8 pad1fe[2];
    u16 repeatInputBits;
} PartyMenuUnitTypeWindowAccess;

extern void PartyMenu_InitConfiguredWindow(PartyMenuUnitTypeWindowAccess *, u32 *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuUnitTypeWindowAccess *, u32 *);
extern void PartyMenu_UpdateAuxiliaryItemPanels(PartyMenuUnitTypeWindowAccess *);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuUnitTypeWindowAccess *, u32 *);
extern s32 PartyMenu_DispatchWindowCallback(PartyMenuUnitTypeWindowAccess *, u32 *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuUnitTypeWindowAccess *);
extern void PartyMenu_FreeWindowStorage(PartyMenuUnitTypeWindowAccess *);
extern s32 PartyMenu_PollUnitCycleInput(PartyMenuUnitTypeContextAccess *, u16);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiList_HandleInput(void *, s32, s32, s32, s32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(void *, s32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void ItemInfo_ClearStatComparison(void);
extern s32 Stub_ReturnZero(PartyMenuUnitTypeWindowAccess *, s32);

s32 PartyMenu_HandleUnitTypeListMessage(PartyMenuUnitTypeWindowAccess *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(self, msg);
        break;
    case 5:
        if (self->listChild != 0) {
            HitRects_Register(self->x88);
        }
        break;
    case 4:
        if (self->listChild != 0) {
            HitRects_Unregister(self->x88);
        }
        PartyMenu_UpdateAuxiliaryItemPanels(self);
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(self, msg);
        break;
    case 12: {
        s32 pressedInputBits = Pad_GetPressed();
        s32 repeatInputBits = Pad_GetRepeat();
        s32 heldInputBits = Pad_GetHeld();
        s32 touchFlags = Touch_GetFlags();
        if (touchFlags & 2) {
            if (UiTextPanel_GetTouchStateById(0x20) == 3) {
                pressedInputBits = 0x800;
            }
        }
        if (UiList_HandleInput(self->listChild, pressedInputBits, repeatInputBits, heldInputBits, touchFlags) == 0) {
            if (pressedInputBits & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(self->listChild, 0x8003);
            }
            if (repeatInputBits & 0x300) {
                self->repeatInputBits = repeatInputBits;
                UiList_SendIndexedControlEvent(self->listChild, 0x8004);
            }
        }
        break;
    }
    case 8: {
        s32 listInputGate;
        listInputGate = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (listInputGate = 0, 1);
        if (self->listChild != 0) {
            self->listChild->f5 = listInputGate;
        }
        if (self->hitTestResumeGate != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->hitTestResumeGate = 0;
            }
            if (self->hitTestResumeGate == 0) {
                UiObj_SetHitTestEnabled(self->listChild, 1);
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
            if (self->indexedEventCallback == 0) {
                return 1;
            }
            return self->indexedEventCallback(self, msg);
        case 2:
            ItemInfo_ClearStatComparison();
            PartyMenu_BeginLinkedWindowHide(self);
            break;
        case 4:
            if (PartyMenu_PollUnitCycleInput(self->context, self->repeatInputBits) == 0x11) {
                self->context->task->w8 = 0x15;
                self->context->sourceWindow = self;
                if (self->beforeActionCallback != 0) {
                    self->beforeActionCallback(self);
                }
                self->selectionEventResult = PartyMenu_DispatchWindowCallback(self, msg);
                self->hitTestResumeGate = 0;
                if (self->selectionEventResult == 0) {
                    UiObj_SetHitTestEnabled(self->listChild, 0);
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
