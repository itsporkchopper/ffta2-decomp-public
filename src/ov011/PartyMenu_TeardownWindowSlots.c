#include "types.h"

typedef struct {
    u8 pad0[0x88];
    void *p88[16];
} Self;

extern void UiObj_RequestDestroy(void *);
extern void UiObj_Destroy(void *);

void PartyMenu_TeardownWindowSlots(Self *self) {
    s32 i = 0;
    goto cond;
body:
    if (self->p88[i] != 0) {
        if (i == 15) {
            UiObj_RequestDestroy(self->p88[i]);
        } else {
            UiObj_Destroy(self->p88[i]);
        }
    }
    i++;
cond:
    if (i < 16) goto body;
}
