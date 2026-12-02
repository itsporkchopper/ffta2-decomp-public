#include "types.h"

extern u32 UnitActor_GetDirection(void *);
extern u32 UnitActor_LoadAnimationBindings(void *, void *, u32, u32, u32, u32, u32, u32, u32);

u32 UnitActor_PreloadAnimationBindingsInCurrentDirection(void *actorManager, void *actor, u32 animationId, u32 skipFrameGraphicsPreload, u32 useAuxiliaryGraphicsBuffer)
{
    return UnitActor_LoadAnimationBindings(actorManager, actor, animationId, skipFrameGraphicsPreload, 1, useAuxiliaryGraphicsBuffer, UnitActor_GetDirection(actor), 0, 1);
}
