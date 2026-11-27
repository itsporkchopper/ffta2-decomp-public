#include "types.h"
extern u32 UnitActor_FindByUnit(u32);
extern void UnitActor_QueueStateAnimationWithFlagsCleared(u32, u32, u32);
void UnitActor_QueueStateAnimationWithFlagsClearedByUnit(u32 a, u32 b, u32 c)
{
    u32 r = UnitActor_FindByUnit(a);
    if (r == 0) return;
    UnitActor_QueueStateAnimationWithFlagsCleared(a, r, c);
}
