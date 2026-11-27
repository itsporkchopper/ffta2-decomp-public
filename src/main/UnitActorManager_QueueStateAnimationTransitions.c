#include "types.h"
typedef struct N { struct N *next; } N;
extern void UnitActor_QueueStateAnimationTransition(u8 *, N *, u32, u32);
void UnitActorManager_QueueStateAnimationTransitions(u8 *a, u32 b, u32 c)
{
    N *p = *(N **)(a + 0x25a0);
    goto cond;
body:
    UnitActor_QueueStateAnimationTransition(a, p, b, c);
    p = p->next;
cond:
    if (p != 0) goto body;
}
