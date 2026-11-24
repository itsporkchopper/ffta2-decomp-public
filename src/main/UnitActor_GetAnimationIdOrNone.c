#include "types.h"
typedef struct { u8 pad[0x14a]; u16 f14a; } B;
typedef struct { u8 pad[0x10]; B *p; } A;
typedef struct { u8 pad[0x74]; A *a; } O;
u32 UnitActor_GetAnimationIdOrNone(O *o)
{
    A *a = o->a;
    if (a == 0) return 0xff;
    return a->p->f14a;
}
