#include "types.h"
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u16 f14; } O;
void UnitActor_QueueAnimationPreload(void *a, void *n, u16 c)
{
    O *o;
    o = UnitActor_EnqueueCommand(a, n);
    o->f10 = 0xd;
    o = UnitActor_EnqueueCommand(a, n);
    o->f10 = 3;
    o->f14 = c;
    o = UnitActor_EnqueueCommand(a, n);
    o->f10 = 0xd;
}
