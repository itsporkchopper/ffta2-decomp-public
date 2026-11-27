#include "types.h"

extern u32 UnitActor_GetDirection(void *);
extern u32 UnitActor_LoadAnimationBindings(void *, void *, u32, u32, u32, u32, u32, u32, u32);

u32 UnitActor_PreloadAnimationBindingsInCurrentDirection(void *w, void *o, u32 a, u32 b, u32 c)
{
    return UnitActor_LoadAnimationBindings(w, o, a, b, 1, c, UnitActor_GetDirection(o), 0, 1);
}
