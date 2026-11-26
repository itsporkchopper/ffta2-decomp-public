#include "types.h"

typedef struct {
    u8 pad0[0x1cc];
    void *c[2];
    u8 pad1d4[0x21c - 0x1d4];
    u32 fl;
} Self;

extern void UiObj_ShowTree(void *);

void PartyMenu_ShowWindowAndChildren(Self *self) {
    s32 i;
    self->fl |= 0x600;
    UiObj_ShowTree(self);
    i = 0;
    goto cond;
body:
    if (self->c[i] != 0) {
        UiObj_ShowTree(self->c[i]);
    }
    i++;
cond:
    if (i < 2) goto body;
}
