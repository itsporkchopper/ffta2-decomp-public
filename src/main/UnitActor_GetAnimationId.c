#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *animation; } N;
typedef struct O { u8 pad[0x74]; N *animationEntry; } O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; O *f5a8; u8 pad3[4]; N **f5b0; } W;

u16 UnitActor_GetAnimationId(O *actor)
{
    if (actor->animationEntry == 0) return 0;
    return *(u16 *)((u8 *)actor->animationEntry->animation + 0x14a);
}
