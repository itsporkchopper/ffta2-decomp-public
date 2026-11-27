#include "types.h"

typedef struct { s32 x, y, z; } V;
typedef struct { float a, b, c, d; } F4;
typedef struct {
    F4 v[3];
    s16 h30, h32, h34, h36;
    s32 f38;
    float f3c;
    float f40;
} O;

extern s32 abs(s32 x);
extern s32 Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, u32 d, u32 e);
extern s32 BattleVisual_TracePolylineCollisions(s32 a, s32 b, V *arr, s32 n, V *e, s32 *f, s32 *g, s32 h);
extern s32 VEC_Distance(V *a, V *b);
extern s32 FX_Div(s32 a, s32 b);
extern void Curve_EvaluatePointF32(float *out, float *in, s32 a, float b);

#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 BattleVisual_BuildTileToTileArc(s32 a, s32 b, u32 c, u32 d, u8 e, u8 f, u8 g, O *o, s32 h)
{
    V ev;
    V c5[5];
    float v[12];
    float fo[4];
    V sv;
    V e2;
    s32 fl[2];
    s16 s0[3];
    s16 s1[3];
    s32 x14;
    s32 res;
    s32 n;
    s32 r5;
    s32 i;
    s32 k;
    s16 ymid;

    n = abs(e - c) + abs(f - d);
    n &= 0xff;
    if (n == 0) return 0;
    if (n > g) n = g;
    r5 = (s16)((s16)(g * 2 - n) << 4);
    o->f40 = 12.0f / (float)(s16)(n * 32 + 0x10);
    Map_GetTileSurfaceWorldPosition(&s0[0], &s0[1], &s0[2], c, d);
    c5[0].x = s0[0] << 12;
    c5[0].y = (s0[1] + 0x18) << 12;
    c5[0].z = s0[2] << 12;
    Map_GetTileSurfaceWorldPosition(&s1[0], &s1[1], &s1[2], e, f);
    c5[4].x = s1[0] << 12;
    c5[4].y = (s1[1] + 0x18) << 12;
    c5[4].z = s1[2] << 12;
    ymid = s0[1] + ((s1[1] - s0[1]) >> 1);
    c5[2].x = (s16)(s0[0] + ((s1[0] - s0[0]) >> 1)) << 12;
    c5[2].y = ((s16)(n << 4) + ymid + 0x18) << 12;
    c5[2].z = (s16)(s0[2] + ((s1[2] - s0[2]) >> 1)) << 12;
    v[0] = (float)(c5[0].x >> 12) / 100.0f;
    v[1] = (float)(c5[0].y >> 12) / 100.0f;
    v[2] = (float)(c5[0].z >> 12) / 100.0f;
    v[4] = (float)(c5[2].x >> 12) / 100.0f;
    v[5] = (float)(c5[2].y >> 12) / 100.0f;
    v[6] = (float)(c5[2].z >> 12) / 100.0f;
    v[8] = (float)(c5[4].x >> 12) / 100.0f;
    v[9] = (float)(c5[4].y >> 12) / 100.0f;
    v[10] = (float)(c5[4].z >> 12) / 100.0f;
    Curve_EvaluatePointF32(fo, v, 3, 0.5f);
    c5[1].x = (s32)(100.0f * fo[0]) << 12;
    c5[1].y = (s32)(100.0f * fo[1]) << 12;
    c5[1].z = (s32)(100.0f * fo[2]) << 12;
    Curve_EvaluatePointF32(fo, v, 3, 1.5f);
    c5[3].x = (s32)(100.0f * fo[0]) << 12;
    c5[3].y = (s32)(100.0f * fo[1]) << 12;
    c5[3].z = (s32)(100.0f * fo[2]) << 12;
    res = BattleVisual_TracePolylineCollisions(a, b, c5, 5, &ev, &fl[1], &fl[0], h);
    if (!(fl[1] == b && fl[0] == 0) && r5 > n) {
        sv = c5[2];
        c5[2].y = (r5 + ymid + 0x18) << 12;
        v[5] = (float)(c5[2].y >> 12) / 100.0f;
        Curve_EvaluatePointF32(fo, v, 3, 0.5f);
        c5[1].x = (s32)(100.0f * fo[0]) << 12;
        c5[1].y = (s32)(100.0f * fo[1]) << 12;
        c5[1].z = (s32)(100.0f * fo[2]) << 12;
        Curve_EvaluatePointF32(fo, v, 3, 1.5f);
        c5[3].x = (s32)(100.0f * fo[0]) << 12;
        c5[3].y = (s32)(100.0f * fo[1]) << 12;
        c5[3].z = (s32)(100.0f * fo[2]) << 12;
        n = BattleVisual_TracePolylineCollisions(a, b, c5, 5, &e2, &x14, &fl[0], h);
        if (b != x14 && b == fl[1]) {
            c5[2] = sv;
        } else {
            res = n;
            ev = e2;
            fl[1] = x14;
        }
    }
    i = 0;
    goto cond;
body:
    k = i << 1;
    ((F4 *)o)[i].a = (float)*(s32 *)((u8 *)&c5[0].x + k * 12) / 4096.0f / 100.0f;
    ((F4 *)o)[i].b = (float)*(s32 *)((u8 *)&c5[0].y + k * 12) / 4096.0f / 100.0f;
    ((F4 *)o)[i].c = (float)*(s32 *)((u8 *)&c5[0].z + k * 12) / 4096.0f / 100.0f;
    i++;
cond:
    if (i < 3) goto body;
    o->h30 = ev.x >> 12;
    o->h32 = ev.y >> 12;
    o->h34 = ev.z >> 12;
    o->f38 = fl[1];
    o->f3c = (float)res / 4096.0f;
    n = VEC_Distance(&c5[2], &c5[0]) + VEC_Distance(&c5[4], &c5[2]);
    n = FX_Div(n, 0x4000);
    if (n == 0) {
        o->f40 = 3.0f;
    } else {
        o->f40 = (float)FX_Div(0x3000, n) / 4096.0f;
    }
    o->f3c = o->f3c + o->f40;
    o->f3c = o->f3c + o->f40;
    if (o->f3c >= 3.0f) o->f3c = 2.0f;
    return 1;
}
