#include "types.h"

typedef struct { u32 x, y; } P;
typedef struct { u32 x, y, s; } Q;

void func_02036590(P *in, P *out, Q *p, s32 n) {
    s32 i = 0;
    goto cond;
body:
    {
        u32 a = in->x;
        u32 s = p->s;
        u32 b = in->y;
        u32 m = a * s;
        out->x = p->x + (m >> 12);
        out->y = (b & 0xfffff) + p->y;
    }
    i++;
    in++;
    out++;
cond:
    if (i < n) goto body;
}
