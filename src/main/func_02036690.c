#include "types.h"

typedef struct { s32 x, y, z, w; } V;

extern s32 func_02002b70(s32);

void func_02036690(V *a, V *b, V *out, s32 n, s32 t) {
    s32 i = 0;
    s32 m = 0x1000 - t;
    goto cond;
body:
    {
        s32 x, y, z, q, s;
        s32 k = b->x * m;
        b++;
        y = (a->y * t + k) >> 12;
        x = (a->x * t + k) >> 12;
        z = (a->z * t + k) >> 12;
        s = x * x;
        s = y * y + s;
        s = z * z + s;
        q = 0x1000 / func_02002b70(s >> 12);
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
