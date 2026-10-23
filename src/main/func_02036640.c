#include "types.h"

typedef struct { u32 x, y; } P;

void func_02036640(P *in, P *out, P *p, s32 n) {
    s32 i = 0;
    goto cond;
body:
    out->x = ((in->x * p->x) >> 12) - 0x800;
    out->y = ((in->y * p->y) >> 12) - 0x800;
    i++;
    in++;
    out++;
cond:
    if (i < n) goto body;
}
