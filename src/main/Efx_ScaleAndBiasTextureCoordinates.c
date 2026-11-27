#include "types.h"
#pragma opt_propagation off
typedef struct { u32 x, y; } P;

void Efx_ScaleAndBiasTextureCoordinates(P *in, P *out, P *p, s32 n) {
    s32 i = 0;
    goto cond;
body:
    {
        u32 a = in->x;
        u32 px = p->x;
        u32 py = p->y;
        u32 c = (a * px) >> 12;
        u32 b = in->y;
        u32 d = (b * py) >> 12;
        out->x = c - 0x800;
        out->y = d - 0x800;
    }
    i++;
    in++;
    out++;
cond:
    if (i < n) goto body;
}
