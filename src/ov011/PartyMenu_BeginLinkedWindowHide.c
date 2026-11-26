#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x1cc - 0x80];
    void *c[2];
    u8 pad1d4[0x1fc - 0x1d4];
    u8 b1fc;
} Self;

extern void UiObj_SetHitTestEnabled(void *, s32);
extern void UiObj_HideTree(void *);

void PartyMenu_BeginLinkedWindowHide(Self *self) {
    s32 i;
    UiObj_SetHitTestEnabled(self->o, 0);
    self->b1fc = 0;
    UiObj_HideTree(self);
    i = 0;
    goto cond;
body:
    if (self->c[i] != 0) {
        UiObj_HideTree(self->c[i]);
    }
    i++;
cond:
    if (i < 2) goto body;
}
