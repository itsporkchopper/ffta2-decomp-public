#include "types.h"

struct UnitActor;
extern u32 UnitActor_ResolveAnimationResource(struct UnitActor *actor, u32 animationId, s32 useAlternateResource);
extern void UnitActor_SetCachedAnimationLayerVisible(void *actor, u32 resourceId, u32 animationId, u32 layerIndex, u32 visible);

void UnitActor_SetAnimationLayerVisible(void *actor, u32 animationId, u32 layerIndex, u32 visible)
{
    UnitActor_SetCachedAnimationLayerVisible(actor, UnitActor_ResolveAnimationResource(actor, animationId, 0), animationId, layerIndex, visible);
    UnitActor_SetCachedAnimationLayerVisible(actor, UnitActor_ResolveAnimationResource(actor, animationId, 1), animationId, layerIndex, visible);
}
