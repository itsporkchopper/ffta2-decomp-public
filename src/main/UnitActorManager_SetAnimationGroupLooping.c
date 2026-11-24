#include "types.h"
extern void UnitActor_SetAnimationLooping(void *a, s32 f);
typedef struct { u8 p[0x144]; u32 f144; } B;
typedef struct { u8 p[0x10]; B *f10; } C;
typedef struct { u8 q[0x5a8]; u32 f5a8; u8 r[4]; C **f5b0; } S;
typedef struct { u8 p[0x2000]; S s; } A;

void UnitActorManager_SetAnimationGroupLooping(A *a, s32 f)
{
    void *p;
    s32 i;
    p = a->s.f5a8;
    if (p == 0) return;
    UnitActor_SetAnimationLooping(p, f);
    i = 0;
    goto cond;
body:
    {
        C *c = a->s.f5b0[i];
        if (c != 0) {
            B *b = c->f10;
            if (f != 0) {
                ((volatile B *)b)->f144 |= 0x400;
                goto next;
            }
            ((volatile B *)b)->f144 &= ~0x400;
        }
    }
next:
    i++;
cond:
    if (i < 5) goto body;
}
