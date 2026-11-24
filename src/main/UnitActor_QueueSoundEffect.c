#include "types.h"
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u16 f14; u16 f16; } O;
void UnitActor_QueueSoundEffect(void *a, void *n, u16 c, u16 d)
{
    O *o = UnitActor_EnqueueCommand(a, n);
    o->f10 = 9;
    o->f14 = 0;
    o->f12 = 1;
    o->f11 = 0;
    o->f16 = c;
    o->f14 = d;
}
