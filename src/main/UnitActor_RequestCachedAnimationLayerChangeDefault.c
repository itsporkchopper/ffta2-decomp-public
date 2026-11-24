#include "types.h"

extern u32 UnitActor_RequestCachedAnimationLayerChange(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);

u32 UnitActor_RequestCachedAnimationLayerChangeDefault(u32 a, u32 b, u32 c, u32 d, u16 e, u16 f, u32 g)
{
    return UnitActor_RequestCachedAnimationLayerChange(a, b, c, d, e, f, g, 0, 0);
}
