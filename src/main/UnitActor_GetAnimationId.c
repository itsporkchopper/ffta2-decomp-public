#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct O { u8 pad[0x74]; N *f74; } O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; O *f5a8; u8 pad3[4]; N **f5b0; } W;

u16 UnitActor_GetAnimationId(O *o)
{
    if (o->f74 == 0) return 0;
    return *(u16 *)((u8 *)o->f74->p10 + 0x14a);
}
