#include "types.h"

typedef struct {
    u8 pad0[9];
    u8 b9;
} Q;

typedef struct {
    Q *q;
} P;

typedef struct {
    u8 pad0[8];
    P *arr[1];
    u8 pad0c[0x608 - 0xc];
    s8 cnt;
} Self;

extern void ItemInfo_RequestRefresh(Self *);

void PartyMenu_RenumberUnitEntries(Self *self) {
    s32 i = 0;
    goto c;
b:
    {
        P *p = self->arr[i];
        i++;
        p->q->b9 = i;
    }
c:
    if (i < self->cnt) goto b;
    ItemInfo_RequestRefresh(self);
}
