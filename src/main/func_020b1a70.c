#include "types.h"
typedef struct { u8 pad[4]; s16 a; s16 b; } P;

s32 func_020b1a70(P *x, P *y)
{
    s32 d = y->a - x->a;
    if (d == 0) { d = x->b - y->b; return d; }
    return d;
}
