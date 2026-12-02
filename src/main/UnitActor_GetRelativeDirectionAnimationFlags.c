#include "types.h"
extern const u8 gUnitActorRelativeDirectionAnimationFlags[];
u8 UnitActor_GetRelativeDirectionAnimationFlags(u32 movementDirection, u32 facingDirection)
{
    const u8 *directionFlagRow = gUnitActorRelativeDirectionAnimationFlags + movementDirection * 4;
    return *(u8 *)(facingDirection + (u32)directionFlagRow);
}

const u8 gUnitActorRelativeDirectionAnimationFlags[16] = { 24, 8, 16, 0, 8, 24, 0, 16, 16, 0, 24, 8, 0, 16, 8, 24 };
