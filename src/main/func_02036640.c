#include "types.h"

typedef struct { u32 x, y; } P;

void func_02036640(P *in, P *out, P *p, s32 n) {
    s32 i = 0;
    goto cond;
body:
    {
        u32 a = in->x;
        u32 b = in->y;
        u32 c = a * p->x;
        u32 d = b * p->y;
        out->x = (c >> 12) - 0x800;
        out->y = (d >> 12) - 0x800;
    }
    i++;
    in++;
    out++;
cond:
    if (i < n) goto body;
}
