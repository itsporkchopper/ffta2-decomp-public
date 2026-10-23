#include "types.h"
extern u32 func_0201eb88(u32 a);
typedef struct { u8 pad[6]; u16 f6; } S;

s16 func_020c72a0(S *s, s32 n)
{
    s32 t = n * s->f6 / 100;
    if (t == 0) return 1;
    return func_0201eb88(0) % t + 1;
}
