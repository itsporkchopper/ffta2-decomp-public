#include "types.h"
extern u32 UnitActor_IsQueueEmpty(u32 *);
u32 UnitActor_AreAllQueuesEmpty(u8 *p)
{
    u32 *n = *(u32 **)(p + 0x25a0);
    goto cond;
body:
    if (UnitActor_IsQueueEmpty(n) == 0) return 0;
    n = (u32 *)n[0];
cond:
    if (n != 0) goto body;
    return 1;
}
