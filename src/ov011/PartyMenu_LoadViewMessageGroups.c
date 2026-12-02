#include "party_menu.h"

extern void Msg_LoadGroup(s32, s32, s32);

void PartyMenu_LoadViewMessageGroups(PartyMenuContext *self) {
    switch (self->viewCode) {
    case 1:
    case 6:
        self->storedMessageGroupIds[0] = 0x26;
        Msg_LoadGroup(self->messageGroupHeapId, 0x26, 1);
        break;
    case 4:
    case 5:
        self->storedMessageGroupIds[0] = 0x1e;
        Msg_LoadGroup(self->messageGroupHeapId, 0x1e, 1);
        self->storedMessageGroupIds[1] = 0x1f;
        Msg_LoadGroup(8, 0x1f, 1);
        break;
    case 13:
    case 15:
    case 16:
        self->storedMessageGroupIds[0] = 0x1f;
        Msg_LoadGroup(8, 0x1f, 1);
        break;
    case 17:
        self->storedMessageGroupIds[0] = 0x1e;
        Msg_LoadGroup(self->messageGroupHeapId, 0x1e, 1);
        break;
    case 9:
        self->storedMessageGroupIds[0] = 0x29;
        Msg_LoadGroup(self->messageGroupHeapId, 0x29, 1);
        break;
    case 2:
    case 3:
    case 14:
    case 18:
    case 19:
    case 20:
    case 21:
        self->storedMessageGroupIds[0] = 0x27;
        Msg_LoadGroup(self->messageGroupHeapId, 0x27, 1);
        self->storedMessageGroupIds[1] = 0x12;
        Msg_LoadGroup(8, 0x12, 1);
        break;
    case 8:
    case 12:
        self->storedMessageGroupIds[0] = 6;
        Msg_LoadGroup(8, 6, 1);
        break;
    case 22:
        self->storedMessageGroupIds[0] = 0x27;
        Msg_LoadGroup(self->messageGroupHeapId, 0x27, 1);
        self->storedMessageGroupIds[1] = 0x12;
        Msg_LoadGroup(8, 0x12, 1);
        Msg_LoadGroup(8, 0x34, 1);
        break;
    case 0:
    case 7:
    case 10:
    case 11:
        return;
    }
}
