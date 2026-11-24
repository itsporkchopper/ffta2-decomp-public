#include "types.h"

extern u32 UnitActor_ResolveAnimationResource(void *o, u32 a, u32 b);
extern void UnitActor_SetCachedAnimationLayerVisible(void *o, u32 a, u32 b, u32 c, u32 d);

void UnitActor_SetAnimationLayerVisible(void *o, u32 a, u32 b, u32 c)
{
    UnitActor_SetCachedAnimationLayerVisible(o, UnitActor_ResolveAnimationResource(o, a, 0), a, b, c);
    UnitActor_SetCachedAnimationLayerVisible(o, UnitActor_ResolveAnimationResource(o, a, 1), a, b, c);
}
