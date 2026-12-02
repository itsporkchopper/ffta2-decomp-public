#include "party_menu.h"

extern void UiElements_SetTextBufferSlotBlockCount(void *, s32);
extern void UiElements_RebuildTextBuffers(void *);
extern s32 PartyMenu_FreeWindowStorage(PartyMenuListWindow *);

void PartyMenu_CleanupConfiguredWindow(PartyMenuListWindow *self) {
    if (self->listChild != 0) {
        UiObj *nestedChild = self->listChild ? self->listChild->renderObject : 0;
        if (nestedChild != 0) {
            UiElements_SetTextBufferSlotBlockCount(&nestedChild->elementStorage, 0);
        }
        nestedChild = self->listChild ? self->listChild->renderObject : 0;
        if (nestedChild != 0) {
            UiElements_RebuildTextBuffers(&nestedChild->elementStorage);
        }
    }
    if (self->cleanupCallback != 0) {
        self->cleanupCallback(self);
    }
    PartyMenu_FreeWindowStorage(self);
    self->context->flags.viewRequestPending = 0;
}
