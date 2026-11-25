#include "types.h"

extern u32 UnitActor_RequestCachedAnimationLayerChange(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);

u32 UnitActor_RequestCachedAnimationLayerChangeDefault(u32 manager, u32 actor, u32 layerIndex, u32 cachedAnimationId, u16 replacementResourceId, u16 replacementAnimationId, u32 g)
{
    return UnitActor_RequestCachedAnimationLayerChange(manager, actor, layerIndex, cachedAnimationId, replacementResourceId, replacementAnimationId, g, 0, 0);
}
