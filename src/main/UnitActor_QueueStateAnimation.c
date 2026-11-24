#include "types.h"
extern void UnitActor_QueueStateAnimationTransition(u32, u32, u32, u32);
void UnitActor_QueueStateAnimation(u32 a, u32 b, u32 c)
{
    UnitActor_QueueStateAnimationTransition(a, b, c, 0);
}
