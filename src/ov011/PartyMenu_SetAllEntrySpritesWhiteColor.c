#include "types.h"

typedef struct {
    u8 pad0[8];
    void *arr[1];
    u8 pad0c[0x608 - 0xc];
    s8 cnt;
} Self;

extern void PartyMenu_SetEntrySpriteWhiteColor(void *);

void PartyMenu_SetAllEntrySpritesWhiteColor(Self *self) {
    s32 i = 0;
    goto c;
b:
    PartyMenu_SetEntrySpriteWhiteColor(self->arr[i]);
    i++;
c:
    if (i < self->cnt) goto b;
}
