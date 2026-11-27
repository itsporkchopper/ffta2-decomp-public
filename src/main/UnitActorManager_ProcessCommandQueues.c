#include "types.h"
extern void UnitActor_ProcessCommandQueue(u8 *, u32 *);
void UnitActorManager_ProcessCommandQueues(u8 *p)
{
    u32 *n = *(u32 **)(p + 0x25a0);
    goto cond;
body:
    UnitActor_ProcessCommandQueue(p, n);
    n = (u32 *)n[0];
cond:
    if (n != 0) goto body;
}
