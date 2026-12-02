#include "party_menu.h"

extern u32 Heap_FreeById(s32 heapIndex, u32 *address);
extern void UiWindow_SetSharedTextAllocation(s32 sharedTextAllocation);

void PartyMenu_ReleaseSharedWindowTextAllocation(PartyMenuContext *self) {
    if (self->sharedWindowTextAllocation == -1) return;
    Heap_FreeById(1, (u32 *)&self->sharedWindowTextAllocation);
    self->sharedWindowTextAllocation = -1;
    UiWindow_SetSharedTextAllocation(-1);
}
