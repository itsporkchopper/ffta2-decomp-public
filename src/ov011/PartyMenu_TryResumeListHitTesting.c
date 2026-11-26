#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x1fc - 0x80];
    s8 b1fc;
    s8 b1fd;
} Self;

extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_TryResumeListHitTesting(Self *self) {
    self->b1fc = self->b1fd;
    if (self->o == 0) {
        return;
    }
    if (self->b1fc != 0) {
        return;
    }
    UiObj_SetHitTestEnabled(self->o, 1);
}
