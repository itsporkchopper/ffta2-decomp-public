#include "types.h"
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u16 f14; } O;
void UnitActor_QueueAnimationCacheCleanup(void *a, O *(*fn)(void *, s32), s32 b, u16 c, u8 d)
{
    O *o = fn(a, b);
    o->f10 = 2;
    o->f14 = c;
    o->f12 = 1;
    o->f11 = d;
}
