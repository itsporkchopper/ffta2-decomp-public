#include "types.h"

typedef struct {
    u8 pad0[0x6e];
    u8 b6e;
    u8 b6f;
} P;

typedef struct {
    u8 pad0[8];
    P *arr[1];
    u8 pad0c[0x6c - 0xc];
    P *p6c;
    P *p70;
    P *p74;
    u8 pad78[0x5ee - 0x78];
    u16 h5ee;
    u8 pad5f0[0x608 - 0x5f0];
    s8 cnt;
} Self;

extern void PartyMenu_SelectUnitEntry(Self *, P *);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(P *);
extern void MapCursor_SetTilePosition(s32, s32);

s32 PartyMenu_RestoreUnitGridAfterRecordAction(Self *self) {
    s32 i;
    if (self->h5ee == 0xc) {
        PartyMenu_SelectUnitEntry(self, self->p74);
    } else {
        i = 0;
        goto c;
    b:
        self->arr[i]->b6e = i % 6;
        self->arr[i]->b6f = (i / 6) * 2 + 2;
        MenuUnitSprite_UpdateWorldPositionFromTile(self->arr[i]);
        i++;
    c:
        if (i < self->cnt) goto b;
    }
    MapCursor_SetTilePosition(self->p6c->b6e, self->p6c->b6f);
    return 1;
}
