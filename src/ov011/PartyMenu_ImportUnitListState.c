#include "types.h"

typedef struct {
    u8 b[0x70];
} Item;

typedef struct {
    u8 pad0[4];
    Item *w4;
    Item *item[0x19];
    Item *w6c;
    Item *w70;
    Item *w74;
    u8 pad78[0x607 - 0x78];
    s8 n7;
    s8 n8;
    s8 cur;
    u8 pad60a[0x620 - 0x60a];
    s32 f0 : 4;
    s32 f4 : 1;
    s32 f5 : 1;
    s32 f6 : 1;
} Self;

extern Item *MenuUnitList_GetEntries(void);
extern s32 MenuUnitList_GetCount(void);
extern s32 MenuUnitList_GetSelectedIndex(void);
extern Item *MenuUnitList_GetExtraEntry(void);
extern s32 PartyMenu_GetEntryMode(void);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetTilePosition(u32, u32);

#pragma opt_strength_reduction off
void PartyMenu_ImportUnitListState(Self *self) {
    s32 i;
    self->w4 = MenuUnitList_GetEntries();
    self->n7 = MenuUnitList_GetCount();
    self->cur = MenuUnitList_GetSelectedIndex();
    self->w74 = MenuUnitList_GetExtraEntry();
    self->n8 = self->n7;
    self->w6c = self->w70 = &self->w4[self->cur];
    i = 0;
    goto cond;
body:
    self->item[i] = &self->w4[i];
    i++;
cond:
    if (i < ((volatile Self *)self)->n7) goto body;
    self->f4 = 1;
    self->f5 = 1;
    self->f6 = 1;
    if (PartyMenu_GetEntryMode() == 1) {
        self->f4 = 0;
        self->f5 = 0;
        self->f6 = 0;
    }
    MapCursor_SetMode(4);
    MapCursor_SetSuspended(0);
    MapCursor_SetTilePosition(self->w6c->b[0x6e], self->w6c->b[0x6f]);
}
