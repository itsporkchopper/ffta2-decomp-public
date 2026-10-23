#include "types.h"

typedef struct { u32 x, y; } P;
typedef struct { u32 x, y, s; } Q;

void func_020365e8(P *in, P *out, Q *p, s32 n) {
    s32 i = 0;
    goto cond;
body:
    out->y = p->x + ((in->x * p->s) >> 12);
    out->x = (in->y & 0xfffff) + p->y;
    i++;
    in++;
    out++;
cond:
    if (i < n) goto body;
}
