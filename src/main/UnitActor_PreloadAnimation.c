#include "types.h"

extern u32 UnitActor_PreloadAnimationBindingsInCurrentDirection(void *, void *, u32, u32, u32);

u32 UnitActor_PreloadAnimation(void *manager, void *actor, u32 animationId, u32 b)
{
    return UnitActor_PreloadAnimationBindingsInCurrentDirection(manager, actor, animationId, b, 0);
}
