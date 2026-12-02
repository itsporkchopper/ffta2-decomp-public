#include "party_menu.h"

extern u32 Heap_AllocById(s32 heapIndex, u32 sizeBytes);
extern void UiWindow_SetSharedTextAllocation(s32 sharedTextAllocation);

void PartyMenu_EnsureSharedWindowTextAllocation(PartyMenuContext *self) {
    if (self->sharedWindowTextAllocation != -1) return;
    self->sharedWindowTextAllocation = (s32)Heap_AllocById(1, 0x800);
    UiWindow_SetSharedTextAllocation(self->sharedWindowTextAllocation);
}
