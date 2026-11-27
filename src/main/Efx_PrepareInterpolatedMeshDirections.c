#include "types.h"
#pragma opt_propagation off

typedef struct { s32 x, y, z, w; } V;

extern u32 FX_Sqrt(s32);
extern s32 _s32_div_f(s32, s32);

void Efx_PrepareInterpolatedMeshDirections(V *a, V *b, V *out, s32 n, s32 t) {
    s32 i = 0;
    s32 m = (s32)(0x1000u - (u32)t);
    goto cond;
body:
    {
        s32 x, y, z, q, s;
        u32 bx = (u32)b->x;
        u32 ax = (u32)a->x;
        s32 k = (s32)(bx * (u32)m);
        u32 az;
        b++;
        y = (s32)((u32)a->y * (u32)t + (u32)k) >> 12;
        x = (s32)(ax * (u32)t + (u32)k) >> 12;
        az = (u32)a->z;
        z = (s32)(az * (u32)t + (u32)k) >> 12;
        s = (s32)((u32)x * (u32)x);
        s = (s32)((u32)y * (u32)y + (u32)s);
        s = (s32)((u32)z * (u32)z + (u32)s);
        q = _s32_div_f(0x1000, FX_Sqrt(s >> 12));
        out->x = x * q;
        out->y = y * q;
        out->z = z * q;
    }
    i++;
    a++;
    out++;
cond:
    if (i < n) goto body;
}
