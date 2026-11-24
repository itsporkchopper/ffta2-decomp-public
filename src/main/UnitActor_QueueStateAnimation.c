#include "types.h"
extern void UnitActor_QueueStateAnimationTransition(u32, u32, u32, u32);
void UnitActor_QueueStateAnimation(u32 manager, u32 actor, u32 c)
{
    UnitActor_QueueStateAnimationTransition(manager, actor, c, 0);
}
