#include "types.h"
#pragma opt_propagation off
typedef struct { u32 x, y; } P;
void Array_InterpolateWordPairs(P *a, P *b, P *out, s32 n, s32 t) {
    s32 i;
    u32 u;
    u32 bx, by;
    u32 ax, ay;
    s32 x, y;
    i = 0;
    u = 0x1000 - t;
    goto cond;
body:
    bx = b->x;
    ax = a->x;
    x = ax * t;
    x = bx * u + x;
    ay = a->y;
    by = b->y;
    y = ay * t;
    y = by * u + y;
    out->x = x >> 12;
    out->y = y >> 12;
    i++;
    a++;
    b++;
    out++;
cond:
    if (i < n) goto body;
}

