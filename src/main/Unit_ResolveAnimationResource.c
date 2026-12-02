#include "types.h"
extern u32 UnitActor_IsBaseOrFlagAnimationId(u32 animationId);
extern u32 Unit_ResolveSpriteResource(u32 unit, s32 overrideFlag11);
extern u32 Unit_ResolveSpriteResourceWithFlagOverride(u32 unit);
u32 Unit_ResolveAnimationResource(u32 unit, u32 animationId, s32 useAlternateResource, s32 overrideFlag11)
{
    if (useAlternateResource == 0 || UnitActor_IsBaseOrFlagAnimationId(animationId) != 0) {
        return Unit_ResolveSpriteResource(unit, overrideFlag11);
    }
    return Unit_ResolveSpriteResourceWithFlagOverride(unit);
}
