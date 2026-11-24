#include "types.h"

typedef struct {
    u8 pad0[0x88];
    void *p88[16];
} Self;

void *PartyMenu_GetSlotObject(Self *self, s32 i) {
    if (i < 0) {
        i = 0;
    } else if (i > 15) {
        i = 15;
    }
    if (self->p88[i] == 0) {
        return 0;
    }
    return self->p88[i];
}
