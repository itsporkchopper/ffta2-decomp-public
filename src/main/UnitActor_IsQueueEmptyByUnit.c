#include "types.h"
extern u8 *UnitActor_FindByUnit(u32);
extern u32 UnitActor_IsQueueEmpty(u8 *);
u32 UnitActor_IsQueueEmptyByUnit(u32 a)
{
    u8 *r = UnitActor_FindByUnit(a);
    if (r == 0) return 1;
    return UnitActor_IsQueueEmpty(r);
}
