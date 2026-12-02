#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_QueueAnimationWaitByUnit();
extern u32 Unit_GetDirection();
extern void UnitActor_QueueAnimationByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
u32 EventScript_QueueUnitAnimation(u32 unit, u32 animationId, u32 direction, s32 looping, u8 forceLayerPalettes, s32 skipTrailingWait)
{
    s32 animationFlags;
    if (!z6(unit)) {
        animationFlags = looping != 0 ? 4 : 0;
        if (forceLayerPalettes != 0) animationFlags |= 0x40;
        UnitActor_QueueAnimationWaitByUnit(unit);
        if (direction == 0x1f) direction = Unit_GetDirection(unit);
        UnitActor_QueueAnimationByUnit(unit, animationId, direction, animationFlags, 0);
        if ((animationFlags & 4) == 0 && skipTrailingWait == 0) UnitActor_QueueAnimationWaitByUnit(unit);
    }
    return unit;
}
