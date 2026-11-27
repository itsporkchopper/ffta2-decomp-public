#include "types.h"
#pragma opt_propagation off
typedef struct { u32 x, y; } P;
typedef struct { u32 x, y, s; } Q;

void Efx_TransformScaledUTextureCoordinates(P *in, P *out, Q *p, s32 n) {
    s32 i = 0;
    goto cond;
body:
    {
        u32 a = in->x;
        u32 s = p->s;
        u32 m = a * s;
        u32 px = p->x;
        u32 b = in->y;
        u32 sx = px + (m >> 12);
        u32 c = b & 0xfffff;
        u32 py = p->y;
        out->x = sx;
        out->y = c + py;
    }
    i++;
    in++;
    out++;
cond:
    if (i < n) goto body;
}
