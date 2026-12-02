#include "party_menu.h"

extern s32 PartyMenu_GetEntryMode(void);
extern void UiElements_SetTextBufferHeap8Requested(void *, s32);
extern void UiElements_SetTextBufferSlotBlockCount(void *, s32);
extern void UiElements_RebuildTextBuffers(void *);
extern void UiList_SetScrollAndSelection(void *, s32, u32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_RefreshConfiguredListWindow(PartyMenuListWindow *self) {
    if (self->prepareCallback != 0) {
        self->prepareCallback(self);
    }
    if (self->listChild != 0) {
        if (PartyMenu_GetEntryMode() == 3) {
            UiObj *contentWindow = self->listChild ? self->listChild->renderObject : 0;
            if (contentWindow != 0) {
                UiElements_SetTextBufferHeap8Requested(&contentWindow->elementStorage, 1);
            }
        } else {
            UiObj *contentWindow = self->listChild ? self->listChild->renderObject : 0;
            if (contentWindow != 0) {
                UiElements_SetTextBufferHeap8Requested(&contentWindow->elementStorage, 0);
            }
        }
        {
            UiObj *contentWindow = self->listChild ? self->listChild->renderObject : 0;
            if (contentWindow != 0) {
                UiElements_SetTextBufferSlotBlockCount(&contentWindow->elementStorage, 0x18);
            }
        }
        {
            UiObj *contentWindow = self->listChild ? self->listChild->renderObject : 0;
            if (contentWindow != 0) {
                UiElements_RebuildTextBuffers(&contentWindow->elementStorage);
            }
        }
        UiList_SetScrollAndSelection(self->listChild, 0, self->initialSelectedRowIndex, 1);
        UiObj_SetHitTestEnabled(self->listChild, 0);
    }
    self->hitTestHoldState = 6;
}
