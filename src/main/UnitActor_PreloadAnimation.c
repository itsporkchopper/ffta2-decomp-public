#include "types.h"

extern u32 func_02058fbc(void *, void *, u32, u32, u32);

u32 UnitActor_PreloadAnimation(void *manager, void *actor, u32 animationId, u32 b)
{
    return func_02058fbc(manager, actor, animationId, b, 0);
}
