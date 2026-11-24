#include "types.h"
u32 UnitActor_IsQueueEmpty(u8 *o)
{
    return *(u32 *)(o + 0xc4) == 0;
}
