#include "types.h"
extern const u8 data_02119cc0[];
u8 UnitActor_GetRelativeDirectionAnimationFlags(u32 a, u32 b)
{
    const u8 *t = data_02119cc0 + a * 4;
    return *(u8 *)(b + (u32)t);
}
