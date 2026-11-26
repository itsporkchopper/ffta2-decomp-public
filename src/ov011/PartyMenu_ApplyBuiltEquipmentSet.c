#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void **p;
} Self;

extern s32 PartyMenu_BuildEquipmentSet(Self *, u16 *);
extern void Unit_ClearEquipmentSlots(void *);
extern void Unit_SetEquipmentSlot(void *, u8, u32, s32);

void PartyMenu_ApplyBuiltEquipmentSet(Self *self) {
    u16 buf[5];
    void *o;
    s32 i;

    o = *self->p;
    if (o == 0) return;
    if (PartyMenu_BuildEquipmentSet(self, buf) == 0) return;
    Unit_ClearEquipmentSlots(o);
    i = 0;
    goto cond;
body:
    if (buf[i] >= 1 && buf[i] <= 0x19b) {
        Unit_SetEquipmentSlot(o, i, buf[i], 1);
    }
    i++;
cond:
    if (i < 5) goto body;
}
