#include "types.h"
typedef struct { float a, b, c, d; } F4;
typedef struct {
    F4 p0;
    F4 p1;
    float s0, s1, s2, s3;
    float pad[4];
    float f40, f44, f48;
} O;
extern void Map_GetViewPosition(s16 *x, s16 *y);
void CameraCurve_InitThreePointMove(O *o, s32 a, s32 b, s32 c) {
    s16 x, y;
    s32 sx, sy;
    Map_GetViewPosition(&x, &y);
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
    o->s0 = (float)a;
    o->s1 = (float)b;
    o->s2 = 0.0f;
    o->s0 *= 0.1f;
    o->s1 *= 0.1f;
    o->p1.a = o->p0.a + 0.8f * (o->s0 - o->p0.a);
    o->p1.b = o->p0.b + 0.8f * (o->s1 - o->p0.b);
    o->p1.c = 0.0f;
    o->f40 = 0.0f;
    o->f48 = 3.0f / (float)c;
    o->f48 = o->f48 + (3.0f - o->f48 * (float)c) / 3.0f;
    o->f44 = 3.0f;
}
