#include "types.h"
extern void *UnitActor_PrependCommand(void *a, void *n);
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u16 f14; } O;
void UnitActor_QueueAnimationWait(void *a, void *n, s32 f)
{
    void *(*fn)(void *, void *);
    O *o;
    if (f != 0) fn = UnitActor_PrependCommand; else fn = UnitActor_EnqueueCommand;
    o = fn(a, n);
    o->f10 = 1;
    o->f14 = 0;
    o->f12 = 1;
    o->f11 = 0;
}
