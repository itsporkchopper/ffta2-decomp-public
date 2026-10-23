#include "types.h"

typedef struct { u8 pad[5]; u8 b5; } R;
extern R *func_020cb444(u32 a);

s32 func_0210ac5c(u16 *a, u16 *b)
{
    u32 x = *a;
    u32 y = *b;
    R *p = func_020cb444(x);
    R *q = func_020cb444(y);
    if (p == 0 || q == 0) return 0;
    {
        s32 d = q->b5 - p->b5;
        if (d == 0) d = x - y;
        return d;
    }
}
