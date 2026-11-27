#include "types.h"

typedef struct {
    u8 pad0[0x5e8];
    s32 w5e8;
    u8 pad5ec[0x605 - 0x5ec];
    u8 b605;
    u8 b606;
} Self;

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
} SelfH;

extern void Msg_LoadGroup(s32, s32, s32);

void PartyMenu_LoadViewMessageGroups(Self *self) {
    switch (((SelfH *)self)->h5ec) {
    case 1:
    case 6:
        self->b605 = 0x26;
        Msg_LoadGroup(self->w5e8, 0x26, 1);
        break;
    case 4:
    case 5:
        self->b605 = 0x1e;
        Msg_LoadGroup(self->w5e8, 0x1e, 1);
        self->b606 = 0x1f;
        Msg_LoadGroup(8, 0x1f, 1);
        break;
    case 13:
    case 15:
    case 16:
        self->b605 = 0x1f;
        Msg_LoadGroup(8, 0x1f, 1);
        break;
    case 17:
        self->b605 = 0x1e;
        Msg_LoadGroup(self->w5e8, 0x1e, 1);
        break;
    case 9:
        self->b605 = 0x29;
        Msg_LoadGroup(self->w5e8, 0x29, 1);
        break;
    case 2:
    case 3:
    case 14:
    case 18:
    case 19:
    case 20:
    case 21:
        self->b605 = 0x27;
        Msg_LoadGroup(self->w5e8, 0x27, 1);
        self->b606 = 0x12;
        Msg_LoadGroup(8, 0x12, 1);
        break;
    case 8:
    case 12:
        self->b605 = 6;
        Msg_LoadGroup(8, 6, 1);
        break;
    case 22:
        self->b605 = 0x27;
        Msg_LoadGroup(self->w5e8, 0x27, 1);
        self->b606 = 0x12;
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
