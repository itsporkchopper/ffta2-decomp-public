#include "types.h"

typedef struct {
    u8 pad0[0x5e4];
    s32 w5e4;
} Self;

extern void Heap_FreeById(s32, s32 *);
extern void UiWindow_SetSharedTextAllocation(void);

void PartyMenu_ReleaseSharedWindowTextAllocation(Self *self) {
    if (self->w5e4 == -1) return;
    Heap_FreeById(1, &self->w5e4);
    self->w5e4 = -1;
    UiWindow_SetSharedTextAllocation();
}
