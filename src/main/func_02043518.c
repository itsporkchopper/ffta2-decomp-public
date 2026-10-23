#include "types.h"
typedef struct { float a, b, c, d; } F4;
typedef struct {
    F4 p0;
    F4 p1;
    F4 p2;
    F4 s;
    float f40, f44, f48;
} O;
extern void func_0208fac0(s16 *x, s16 *y);
extern s32 func_02011d18(s32 x);
void func_02043518(O *o, s32 a, s32 b, s32 c) {
    s16 x, y;
    s32 sy, sx;
    s32 d1, d2, m;
    func_0208fac0(&x, &y);
    sx = x;
    o->p0.a = (float)sx;
    sy = y;
    o->p0.b = (float)sy;
    o->p0.c = 0.0f;
    o->p0.a *= 0.1f;
    o->p0.b *= 0.1f;
    if (sx == a && b == sy) {
        o->p1 = o->p0;
        o->f44 = 1.0f;
        o->f40 = 1.0f;
        return;
    }
    d1 = func_02011d18(b - sy);
    d2 = func_02011d18(a - sx);
    m = d2;
    if (m < d1) m = d1;
    if (c > m) {
        c = m;
        if (m == 0) c = 1;
    }
    o->s.a = (float)a;
    o->s.b = (float)b;
    o->s.c = 0.0f;
    o->s.a *= 0.1f;
    o->s.b *= 0.1f;
    o->p1.a = o->p0.a + 0.2f * (o->s.a - o->p0.a);
    o->p1.b = o->p0.b + 0.2f * (o->s.b - o->p0.b);
    o->p1.c = 0.0f;
    o->p2.a = o->p0.a + 0.8f * (o->s.a - o->p0.a);
    o->p2.b = o->p0.b + 0.8f * (o->s.b - o->p0.b);
    o->p2.c = 0.0f;
    o->f40 = 0.0f;
    o->f48 = 4.0f / (float)c;
    o->f48 = o->f48 + (4.0f - o->f48 * (float)c) / 4.0f;
    o->f44 = 4.0f;
}
