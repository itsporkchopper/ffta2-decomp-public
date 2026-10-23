#include "types.h"

typedef struct { s32 x, y; } P;

void func_02036508(P *a, P *b, P *out, s32 n, s32 t) {
    s32 i = 0;
    goto cond;
body:
    out->x = (b->x * (0x1000 - t) + a->x * t) >> 12;
    out->y = (b->y * (0x1000 - t) + a->y * t) >> 12;
    i++;
    a++;
    b++;
    out++;
cond:
    if (i < n) goto body;
}
