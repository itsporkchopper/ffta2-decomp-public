#include "types.h"

typedef struct {
    u8 pad0[0x88];
    void *p88[16];
} Self;

extern s32 UiObj_TestRegistryAbsence(void *);

s32 PartyMenu_PollWindowSlotsAbsent(Self *self) {
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    if (self->p88[i] != 0) {
        if (UiObj_TestRegistryAbsence(self->p88[i]) == 0) {
            return 0;
        }
        self->p88[i] = (void *)z;
    }
    i++;
cond:
    if (i < 16) goto body;
    return 1;
}
