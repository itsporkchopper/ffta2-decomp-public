#include "party_menu.h"

extern s32 MsgGroup_GetLoadState(u8);

s32 PartyMenu_AreStoredMessageGroupsLoaded(PartyMenuContext *self) {
    if (self->storedMessageGroupIds[0] != 0xff) {
        if (MsgGroup_GetLoadState(self->storedMessageGroupIds[0]) != 2) {
            return 0;
        }
    }
    if (self->storedMessageGroupIds[1] != 0xff) {
        if (MsgGroup_GetLoadState(self->storedMessageGroupIds[1]) != 2) {
            return 0;
        }
    }
    return 1;
}
