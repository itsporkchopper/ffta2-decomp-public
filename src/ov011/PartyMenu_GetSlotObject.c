#include "types.h"

typedef struct {
    u8 pad0[0x88];
    void *slotObjects[16];
} PartyMenuSlotContextAccess;

void *PartyMenu_GetSlotObject(PartyMenuSlotContextAccess *self, s32 i) {
    if (i < 0) {
        i = 0;
    } else if (i > 15) {
        i = 15;
    }
    if (self->slotObjects[i] == 0) {
        return 0;
    }
    return self->slotObjects[i];
}
