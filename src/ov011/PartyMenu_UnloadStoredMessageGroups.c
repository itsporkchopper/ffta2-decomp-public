#include "party_menu.h"

extern void MsgGroup_Unload(u8);

void PartyMenu_UnloadStoredMessageGroups(PartyMenuContext *self) {
    if (self->storedMessageGroupIds[0] != 0xff) {
        MsgGroup_Unload(self->storedMessageGroupIds[0]);
        self->storedMessageGroupIds[0] = 0xff;
    }
    if (self->storedMessageGroupIds[1] != 0xff) {
        MsgGroup_Unload(self->storedMessageGroupIds[1]);
        self->storedMessageGroupIds[1] = 0xff;
    }
}
