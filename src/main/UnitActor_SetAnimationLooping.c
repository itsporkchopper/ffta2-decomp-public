#include "types.h"
typedef struct { u8 p[0x144]; u32 flags; } B;
typedef struct { u8 p[0x10]; B *animation; } C;
typedef struct { u8 p[0x74]; C *animationEntry; } A;

void UnitActor_SetAnimationLooping(A *actor, s32 looping)
{
    if (actor->animationEntry == 0) return;
    actor->animationEntry->animation->flags &= ~0x400;
    if (looping) actor->animationEntry->animation->flags |= 0x400;
}
