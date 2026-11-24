#include "types.h"
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u8 f14; } O;
void UnitActor_QueueBattleTaskPause(void *a, void *n, u8 c)
{
    O *o = UnitActor_EnqueueCommand(a, n);
    o->f10 = 0xa;
    o->f14 = c;
}
