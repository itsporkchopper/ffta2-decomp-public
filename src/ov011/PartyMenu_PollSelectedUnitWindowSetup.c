#include "types.h"

typedef struct {
    u32 w0;
    u8 pad4[0x6e - 4];
    u8 b6e;
    u8 b6f;
} P;

typedef struct {
    u8 pad0[0x6c];
    P *p6c;
    u8 pad70[0xcc - 0x70];
    s32 hcc;
    u8 padd0[0x602 - 0xd0];
    u8 b602;
} Self;

extern s32 PartyMenu_TryShowUnitMessageWindow(u32);
extern s32 Obj_GetSelectedItemById(s32);
extern void PartyMenu_ProcessHelpWindowRequest(Self *, s32, s32, s32, s32);
extern void MapCursor_SetTilePosition(s32, s32);

s32 PartyMenu_PollSelectedUnitWindowSetup(Self *self, s32 d, u8 v, s32 flag) {
    if (PartyMenu_TryShowUnitMessageWindow(self->p6c->w0) != 0) {
        self->b602 = v;
        if (flag != 0) {
            PartyMenu_ProcessHelpWindowRequest(self, Obj_GetSelectedItemById(self->hcc), 0, 0, 0);
        }
        MapCursor_SetTilePosition(self->p6c->b6e, self->p6c->b6f);
        return 7;
    }
    return d;
}
