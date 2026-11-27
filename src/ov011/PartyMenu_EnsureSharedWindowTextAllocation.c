#include "types.h"

typedef struct {
    u8 pad0[0x5e4];
    s32 w5e4;
} Self;

extern s32 Heap_AllocById(s32, s32);
extern void UiWindow_SetSharedTextAllocation(void);

void PartyMenu_EnsureSharedWindowTextAllocation(Self *self) {
    if (self->w5e4 != -1) return;
    self->w5e4 = Heap_AllocById(1, 0x800);
    UiWindow_SetSharedTextAllocation();
}
