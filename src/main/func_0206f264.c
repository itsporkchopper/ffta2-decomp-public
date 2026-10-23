#include "types.h"
extern u8 *func_020672ec(void);
extern u32 func_0201eb88(s32 a);
typedef struct { u32 seed, mul, add; } L;
u16 func_0206f264(void)
{
    L *l;
    if (func_020672ec() == 0) return func_0201eb88(0);
    l = (L *)(func_020672ec() + 0xc944);
    l->seed = l->mul * l->seed + l->add;
    return l->seed >> 16;
}
