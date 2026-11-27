#include "types.h"

typedef struct {
    void *w0;
    u8 pad4[0x70 - 4];
} P;

typedef struct {
    u8 pad0[8];
    P *arr[1];
    u8 pad0c[0x6c - 0xc];
    P *p6c;
    u8 pad70[0x608 - 0x70];
    s8 cnt;
} Self;

extern void MenuUnitSprite_ReleaseEntryAnimation(P *);
extern void PartyMenu_SelectUnitEntry(Self *, P *);
extern void Unit_ClearEquipmentSlots(void *);
extern void Unit_ClearRecord(void *);

void PartyMenu_RemoveSelectedUnitEntryAndClearRecord(Self *self) {
    P sp;
    P *p = self->p6c;
    s32 r4;
    s32 i;
    r4 = 0;
    sp = *p;
    i = 0;
    goto c1;
b1:
    if (p->w0 == self->arr[i]->w0) {
        r4 = i;
        MenuUnitSprite_ReleaseEntryAnimation(p);
        self->p6c->w0 = 0;
        self->arr[i] = 0;
        goto d1;
    }
    i++;
c1:
    if (i < ((volatile Self *)self)->cnt) goto b1;
d1:
    i = 0;
    goto c2;
b2:
    if (self->arr[i] == 0) {
        self->arr[i] = self->arr[i + 1];
        self->arr[i + 1] = 0;
    }
    i++;
c2:
    if (i < self->cnt - 1) goto b2;
    goto c3;
b3:
    if (--r4 == 0) goto d3;
c3:
    if (self->arr[r4] == 0) goto b3;
d3:
    self->cnt = ((volatile Self *)self)->cnt - 1;
    PartyMenu_SelectUnitEntry(self, self->arr[r4]);
    Unit_ClearEquipmentSlots(sp.w0);
    Unit_ClearRecord(sp.w0);
}
