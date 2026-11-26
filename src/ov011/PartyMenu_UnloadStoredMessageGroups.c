#include "types.h"

typedef struct {
    u8 pad0[0x605];
    u8 b605;
    u8 b606;
} Self;

extern void MsgGroup_Unload(u8);

void PartyMenu_UnloadStoredMessageGroups(Self *self) {
    if (self->b605 != 0xff) {
        MsgGroup_Unload(self->b605);
        self->b605 = 0xff;
    }
    if (self->b606 != 0xff) {
        MsgGroup_Unload(self->b606);
        self->b606 = 0xff;
    }
}
