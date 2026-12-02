#include "party_menu_window_transition_presets.h"
#include "party_menu.h"

extern void UiElements_SetTextBufferSlotBlockCount(void *, s32);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u16, void *);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern u8 *UiElement_FindById(void *, u16);
extern void UiList_InitHitRects(void *, void *, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiObj_ConfigureTransitions(void *, u32);

static inline UiLayoutHeader *getr(PartyMenuListWindow *self, u32 layoutResourceAddress, u16 layoutId) {
    if (self == 0) {
        return 0;
    }
    return UiElements_BuildFromLayout(&self->base.elementStorage, layoutResourceAddress, layoutId, self);
}

void PartyMenu_InitConfiguredWindow(PartyMenuListWindow *self, u32 *creationMessage) {
    PartyMenuWindowConfig *windowConfiguration = (PartyMenuWindowConfig *)creationMessage[1];
    UiLayoutHeader *layoutHeader;
    self->context = windowConfiguration->context;
    self->prepareCallback = (PartyMenuWindowNotifyCallback)windowConfiguration->prepareCallback;
    self->selectionOrHelpCallback = (PartyMenuWindowEventCallback)windowConfiguration->selectionOrHelpCallback;
    self->confirmationCallback = (PartyMenuWindowEventCallback)windowConfiguration->confirmationCallback;
    self->cleanupCallback = (PartyMenuWindowNotifyCallback)windowConfiguration->cleanupCallback;
    self->unitCycleRefreshCallback = (PartyMenuWindowNotifyCallback)windowConfiguration->unitCycleRefreshCallback;
    self->auxiliaryActionCallback = (PartyMenuWindowEventCallback)windowConfiguration->auxiliaryActionCallback;
    self->windowResultCallback = (PartyMenuWindowResultCallback)windowConfiguration->windowResultCallback;
    self->flags.storageHitRectsEnabled = windowConfiguration->storageHitRectsEnabled;
    if (self != 0) {
        UiElements_SetTextBufferSlotBlockCount(&self->base.elementStorage, 0);
    }
    self->messageWindowId = -1;
    self->layoutHeader = getr(self, windowConfiguration->layoutResourceAddress, windowConfiguration->layoutId);
    layoutHeader = self->layoutHeader;
    UiObj_SetRect(self, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
    if (windowConfiguration->listElementId != 0xffff) {
        self->listChild = ((UiChildListElement *)UiElement_FindById(&self->base.elementStorage, windowConfiguration->listElementId))->childList;
        if (windowConfiguration->listElementId == 0xb) {
            UiList *listChild = self->listChild;
            if (listChild != 0) {
                listChild->scrollbarSideMode = 0;
                listChild->scrollbarXOffset = 4;
            }
        }
        UiList_InitHitRects(self->listChild, self->hitRects, 0xffff, 0);
        if (windowConfiguration->outsideTouchCancelEnabled != 0 && self->listChild != 0) {
            self->listChild->outsideTouchCancelEnabled = 1;
        }
        UiObj_SetHitTestEnabled(self->listChild, 0);
        self->hitTestHoldState = 6;
        if (windowConfiguration->rowDrawCallback != 0) {
            UiList_SetItemDrawCallback(self->listChild, windowConfiguration->rowDrawCallback);
        }
    }
    UiObj_ConfigureTransitions(self, (u32)gPartyMenuWindowTransitionPresets[windowConfiguration->transitionPresetIndex]);
}
