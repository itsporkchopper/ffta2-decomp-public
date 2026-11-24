#include "types.h"

extern u32 func_02062378(void *o, u32 a, u32 b);
extern void UnitActor_SetCachedAnimationLayerVisible(void *o, u32 a, u32 b, u32 c, u32 d);

void UnitActor_SetAnimationLayerVisible(void *o, u32 a, u32 b, u32 c)
{
    UnitActor_SetCachedAnimationLayerVisible(o, func_02062378(o, a, 0), a, b, c);
    UnitActor_SetCachedAnimationLayerVisible(o, func_02062378(o, a, 1), a, b, c);
}
