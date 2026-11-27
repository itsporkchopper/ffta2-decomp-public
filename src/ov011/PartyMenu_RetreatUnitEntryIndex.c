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

extern u32 Unit_GetProperty(u32, s32);

static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (Unit_GetProperty(r, n) & m) != 0;
}

BOOL PartyMenu_RetreatUnitEntryIndex(Self *self, s32 flag) {
    s32 i = self->cur;
    for (;;) {
        i--;
        if (i < 0) i = self->n - 1;
        if (i == self->cur) break;
        if (self->item[i]->w0 == 0) continue;
        if (flag == 0) break;
        if (chk(self->item[i]->w0, 8, 0x200)) continue;
        break;
    }
    if (i != self->cur) {
        self->cur = i;
        return 1;
    }
    return 0;
}
