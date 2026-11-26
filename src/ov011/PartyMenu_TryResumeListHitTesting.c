#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    void *listChild;
    u8 pad80[0x1fc - 0x80];
    s8 hitTestResumeGate;
    s8 selectionEventResult;
} PartyMenuListResumeAccess;

extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_TryResumeListHitTesting(PartyMenuListResumeAccess *self) {
    self->hitTestResumeGate = self->selectionEventResult;
    if (self->listChild == 0) {
        return;
    }
    if (self->hitTestResumeGate != 0) {
        return;
    }
    UiObj_SetHitTestEnabled(self->listChild, 1);
}
