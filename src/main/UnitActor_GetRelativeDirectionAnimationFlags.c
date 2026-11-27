#include "types.h"
extern const u8 gUnitActorRelativeDirectionAnimationFlags[];
u8 UnitActor_GetRelativeDirectionAnimationFlags(u32 a, u32 b)
{
    const u8 *t = gUnitActorRelativeDirectionAnimationFlags + a * 4;
    return *(u8 *)(b + (u32)t);
}
