#include "types.h"

typedef struct E {
    struct E *next;
    u8 pad4[0xc];
    s32 f10;
    u16 f14;
    u16 on : 1;
    u16 act : 1;
} E;

extern void Unit_ResetEquipmentRecoveryUse(s32);

void Battle_CancelQueuedUnitStateChanges(u8 *a, s32 key)
{
    E *e = *(E **)(a + 0xc);
    E *n;
    goto cond;
body:
    n = e->next;
    if (e->f10 == key && e->on) {
        if (e->act) Unit_ResetEquipmentRecoveryUse(e->f10);
        e->act = 0;
        e->on = 0;
        e->f14 = 0;
    }
    e = n;
cond:
    if (e != 0) goto body;
}
