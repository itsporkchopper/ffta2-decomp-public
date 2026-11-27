#include "types.h"

typedef struct {
    u32 w0;
} Item;

typedef struct {
    u8 pad0[8];
    Item *item[0x19];
    Item *w6c;
    u8 pad70[0x608 - 0x70];
    s8 n;
    s8 cur;
} Self;

extern void ItemInfo_SetUnit(u32);

void PartyMenu_SelectUnitEntry(Self *self, Item *p) {
    s32 i;
    if (p == 0) {
        self->w6c = 0;
        ItemInfo_SetUnit(0);
        return;
    }
    i = 0;
    goto cond;
body:
    if (p == self->item[i]) {
        self->cur = i;
        self->w6c = self->item[self->cur];
        ItemInfo_SetUnit(self->w6c->w0);
    }
    i++;
cond:
    if (i < self->n) goto body;
}
