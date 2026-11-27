#include "types.h"

typedef struct T {
    u8 pad[0x10];
    u8 f10;
    u8 f11;
    u16 f12;
    u8 f14;
} T;

extern T *UnitActor_EnqueueCommand(void *, void *);

void UnitActor_QueuePaletteUpdatesEnabled(void *a, void *b, u8 c)
{
    T *t = UnitActor_EnqueueCommand(a, b);
    t->f10 = 0xb;
    t->f12 = 1;
    t->f14 = c;
}
