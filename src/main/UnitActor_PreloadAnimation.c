#include "types.h"

extern u32 UnitActor_PreloadAnimationBindingsInCurrentDirection(void *, void *, u32, u32, u32);

u32 UnitActor_PreloadAnimation(void *actorManager, void *actor, u32 animationId, u32 skipFrameGraphicsPreload)
{
    return UnitActor_PreloadAnimationBindingsInCurrentDirection(actorManager, actor, animationId, skipFrameGraphicsPreload, 0);
}
