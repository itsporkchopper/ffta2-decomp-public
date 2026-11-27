#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    u8 *p6c;
    u8 pad70[0x620 - 0x70];
    s32 f0 : 10;
    s32 f10 : 1;
} Self;

extern u32 Map_GetTileHeight(u32, u32);
extern void Map_ProjectTilePosition(s16 *, s16 *, s16 *, u32, u32, u32);
extern void EventScript_MoveMapView(s32, s32, u8, u8);

void PartyMenu_MoveMapViewForLayout(Self *self, s32 mode) {
    s16 x;
    s16 y;
    s16 z;
    u32 r6;
    u32 r7;
    r6 = self->p6c[0x6e];
    r7 = self->p6c[0x6f];
    Map_ProjectTilePosition(&x, &y, &z, r6, Map_GetTileHeight(r6, r7), r7);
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
        switch (self->f10) { default: fl = 0; break; case 0: fl = 1; }
        EventScript_MoveMapView(x, y, fl, sz);
    }
    self->f10 = 0;
}
