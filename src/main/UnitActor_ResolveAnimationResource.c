#include "types.h"
#include "unit_actor.h"
extern u32 UnitActor_GetUnit(UnitActor *actor);
extern u32 Unit_ResolveAnimationResource(u32 unit, u32 animationId, s32 useAlternateResource, s32 overrideFlag11);
u32 UnitActor_ResolveAnimationResource(UnitActor *actor, u32 animationId, s32 useAlternateResource)
{
    s32 hasFlag0x100 = (*(volatile u16 *)&actor->flags & 0x100) != 0;
    u32 unit = UnitActor_GetUnit(actor);
    return Unit_ResolveAnimationResource(unit, animationId, useAlternateResource, hasFlag0x100);
}
