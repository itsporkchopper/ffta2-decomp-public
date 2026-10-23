#include "types.h"

typedef struct {
    s32 a, b, c;
} V3;

extern s32 func_020b2800(void *o, V3 *v);

s32 func_020b2844(void *o, s32 b, s32 c)
{
    V3 v;
    v.a = 13;
    v.b = b;
    v.c = c;
    return func_020b2800(o, &v);
}
