#include "types.h"

extern u32 UnitActor_GetDirection(void *);
extern u32 func_02058bd8(void *, void *, u32, u32, u32, u32, u32, u32, u32);

u32 func_02058fbc(void *w, void *o, u32 a, u32 b, u32 c)
{
    return func_02058bd8(w, o, a, b, 1, c, UnitActor_GetDirection(o), 0, 1);
}
