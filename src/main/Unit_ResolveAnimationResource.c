#include "types.h"
extern s32 func_02058200(s32 a);
extern void Unit_ResolveSpriteResource(u32 o, s32 x);
extern void Unit_ResolveSpriteResourceWithFlagOverride(u32 o);
void Unit_ResolveAnimationResource(u32 unit, s32 animationId, s32 b, s32 c)
{
    if (b == 0 || func_02058200(animationId) != 0) {
        Unit_ResolveSpriteResource(unit, c);
        return;
    }
    Unit_ResolveSpriteResourceWithFlagOverride(unit);
}
