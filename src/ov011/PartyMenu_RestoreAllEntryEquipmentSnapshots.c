#include "types.h"

typedef struct {
    u8 pad0[8];
    void *arr[1];
    u8 pad0c[0x608 - 0xc];
    s8 cnt;
} Self;

extern void PartyMenu_RestoreEntryEquipmentSnapshot(void *, s32);

void PartyMenu_RestoreAllEntryEquipmentSnapshots(Self *self) {
    s32 i = 0;
    goto c;
b:
    PartyMenu_RestoreEntryEquipmentSnapshot(self->arr[i], 0);
    i++;
c:
    if (i < self->cnt) goto b;
}
