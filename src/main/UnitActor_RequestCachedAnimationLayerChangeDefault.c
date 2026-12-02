#include "types.h"

extern u32 UnitActor_RequestCachedAnimationLayerChange(u32 actorManager, u32 actor, u32 layerIndex, u32 cachedAnimationId, u32 replacementResourceId, u32 replacementAnimationId, u32 skipFrameGraphicsPreload, u32 useAuxiliaryGraphicsBuffer, u32 i);

u32 UnitActor_RequestCachedAnimationLayerChangeDefault(u32 manager, u32 actor, u32 layerIndex, u32 cachedAnimationId, u16 replacementResourceId, u16 replacementAnimationId, u32 skipFrameGraphicsPreload)
{
    return UnitActor_RequestCachedAnimationLayerChange(manager, actor, layerIndex, cachedAnimationId, replacementResourceId, replacementAnimationId, skipFrameGraphicsPreload, 0, 0);
}
