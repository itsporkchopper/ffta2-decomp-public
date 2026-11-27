#include "types.h"

typedef struct {
    u8 pad0[0x605];
    u8 b605;
    u8 b606;
} Self;

extern s32 MsgGroup_GetLoadState(u8);

s32 PartyMenu_AreStoredMessageGroupsLoaded(Self *self) {
    if (self->b605 != 0xff) {
        if (MsgGroup_GetLoadState(self->b605) != 2) {
            return 0;
        }
    }
    if (self->b606 != 0xff) {
        if (MsgGroup_GetLoadState(self->b606) != 2) {
            return 0;
        }
    }
    return 1;
}
