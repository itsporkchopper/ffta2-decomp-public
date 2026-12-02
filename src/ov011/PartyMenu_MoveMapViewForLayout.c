#include "map_projection.h"
#include "party_menu.h"

extern u8 Map_GetTileHeight(s32 tileX, s32 tileY);
extern void EventScript_MoveMapView(s32, s32, u8, u8);

void PartyMenu_MoveMapViewForLayout(PartyMenuContext *self, s32 mode) {
    s16 x;
    s16 y;
    s16 z;
    u32 tileX;
    u32 tileY;
    tileX = ((u8 *)self->selectedEntry)[0x6e];
    tileY = ((u8 *)self->selectedEntry)[0x6f];
    Map_ProjectTilePosition(&x, &y, &z, tileX, Map_GetTileHeight(tileX, tileY), tileY);
    switch (mode) {
    case 0:
        x -= 0x80;
        y -= 0x78;
        break;
    case 1:
    case 3:
    case 4:
        x -= 0x58;
        y -= 0x80;
        break;
    case 2:
        Map_ProjectTilePosition(&x, &y, &z, 4, Map_GetTileHeight(4, 5), 5);
        x -= 0xa8;
        y -= 0x70;
        break;
    }
    if (mode == 4) {
        EventScript_MoveMapView(x, y, 4, 8);
    } else {
        u32 fl;
        u32 sz;
        sz = mode == 3 ? 0x18 : 0xc;
        switch (self->flags.initialMapViewMovePending) { default: fl = 0; break; case 0: fl = 1; }
        EventScript_MoveMapView(x, y, fl, sz);
    }
    self->flags.initialMapViewMovePending = 0;
}
