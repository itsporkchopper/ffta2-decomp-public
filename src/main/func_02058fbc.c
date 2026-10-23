#include "types.h"

extern u32 func_02064d9c(void *);
extern u32 func_02058bd8(void *, void *, u32, u32, u32, u32, u32, u32, u32);

u32 func_02058fbc(void *w, void *o, u32 a, u32 b, u32 c)
{
    return func_02058bd8(w, o, a, b, 1, c, func_02064d9c(o), 0, 1);
}
