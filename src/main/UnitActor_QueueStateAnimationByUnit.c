#include "types.h"
extern u32 UnitActor_FindByUnit(u32);
extern void UnitActor_QueueStateAnimation(u32, u32, u32);
void UnitActor_QueueStateAnimationByUnit(u32 a, u32 b, u32 c)
{
    u32 r = UnitActor_FindByUnit(a);
    if (r == 0) return;
    UnitActor_QueueStateAnimation(a, r, c);
}
