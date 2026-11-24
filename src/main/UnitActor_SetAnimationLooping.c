#include "types.h"
typedef struct { u8 p[0x144]; u32 f144; } B;
typedef struct { u8 p[0x10]; B *f10; } C;
typedef struct { u8 p[0x74]; C *f74; } A;

void UnitActor_SetAnimationLooping(A *a, s32 f)
{
    if (a->f74 == 0) return;
    a->f74->f10->f144 &= ~0x400;
    if (f) a->f74->f10->f144 |= 0x400;
}
