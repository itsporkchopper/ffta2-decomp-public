#include "types.h"
extern void UnitActor_QueueAnimationWait(void *a, void *n, s32 f);
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0x2000]; u8 q[0x5a0]; N *actors; } A;
void UnitActor_QueueAllAnimationWaits(A *manager)
{
    N *actor = manager->actors;
    goto cond;
body:
    UnitActor_QueueAnimationWait(manager, actor, 0);
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
