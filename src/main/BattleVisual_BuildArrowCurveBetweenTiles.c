#include "types.h"

typedef struct { s32 x, y, z; } V;
typedef struct { float a, b, c, d; } F4;
typedef struct { float f[0x1a]; s32 n; } O;

extern s32 Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, u32 d, u32 e);
extern s32 BattleVisual_TracePolylineCollisions(s32 a, s32 b, V *arr, s32 n, V *e, s32 *f, s32 *g, s32 h);
extern s32 VEC_Distance(V *a, V *b);
extern s32 FX_Div(s32 a, s32 b);
extern void VEC_Subtract(V *a, V *b, V *r);
extern void VEC_MultAdd(s32 k, V *a, V *b, V *r);

#pragma opt_strength_reduction off
void BattleVisual_BuildArrowCurveBetweenTiles(s32 a, s32 b, u32 c, u32 d, u8 e, u8 f, O *o, s32 h)
{
    s32 r, i;
    V out;
    V p[2];
    V dl;
    V q[3];
    s16 s0[3];
    s16 s1[3];
    s32 fl[2];

    Map_GetTileSurfaceWorldPosition(&s0[0], &s0[1], &s0[2], c, d);
    Map_GetTileSurfaceWorldPosition(&s1[0], &s1[1], &s1[2], e, f);
    p[0].x = s0[0] << 12;
    p[0].y = (s0[1] + 0x18) << 12;
    p[0].z = s0[2] << 12;
    p[1].x = s1[0] << 12;
    p[1].y = (s1[1] + 0x18) << 12;
    p[1].z = s1[2] << 12;
    r = BattleVisual_TracePolylineCollisions(a, b, p, 2, &out, &fl[0], &fl[1], 0);
    if (b == fl[0]) {
        s32 t, u;
        t = FX_Div(VEC_Distance(&p[1], &p[0]), 0x8000);
        u = FX_Div(0x1000, t);
        o->f[0x18] = (float)r / 4096.0f;
        o->f[0x19] = (float)u / 4096.0f;
        o->f[0x18] = o->f[0x18] + o->f[0x19];
        o->f[0x18] = o->f[0x18] + o->f[0x19];
        o->n = 2;
        if (o->f[0x18] >= 1.0f) o->f[0x18] = 1.0f;
        i = 0;
        goto cond;
body:
        ((F4 *)o)[i].a = (float)*(s32 *)((u8 *)&p[0].x + i * 12) / 4096.0f / 100.0f;
        ((F4 *)o)[i].b = (float)*(s32 *)((u8 *)&p[0].y + i * 12) / 4096.0f / 100.0f;
        ((F4 *)o)[i].c = (float)*(s32 *)((u8 *)&p[0].z + i * 12) / 4096.0f / 100.0f;
        i++;
cond:
        if (i < 2) goto body;
        return;
    }
    VEC_Subtract(&p[1], &p[0], &dl);
    VEC_MultAdd(0x99a, &dl, &p[0], &q[2]);
    VEC_MultAdd(0x4cd, &dl, &p[0], &q[1]);
    VEC_MultAdd(0x19a, &dl, &p[0], &q[0]);
    q[2].y += 0x30000;
    q[0].y += 0x50000;
    q[1].y += 0x80000;
    o->f[0] = (float)p[0].x / 4096.0f / 100.0f;
    o->f[1] = (float)p[0].y / 4096.0f / 100.0f;
    o->f[2] = (float)p[0].z / 4096.0f / 100.0f;
    o->f[4] = (float)q[2].x / 4096.0f / 100.0f;
    o->f[5] = (float)q[2].y / 4096.0f / 100.0f;
    o->f[6] = (float)q[2].z / 4096.0f / 100.0f;
    o->f[8] = (float)q[1].x / 4096.0f / 100.0f;
    o->f[9] = (float)q[1].y / 4096.0f / 100.0f;
    o->f[10] = (float)q[1].z / 4096.0f / 100.0f;
    o->f[12] = (float)q[0].x / 4096.0f / 100.0f;
    o->f[13] = (float)q[0].y / 4096.0f / 100.0f;
    o->f[14] = (float)q[0].z / 4096.0f / 100.0f;
    o->f[16] = (float)p[1].x / 4096.0f / 100.0f;
    o->f[17] = (float)p[1].y / 4096.0f / 100.0f;
    o->f[18] = (float)p[1].z / 4096.0f / 100.0f;
    o->f[0x18] = 4.0f;
    o->n = 5;
    {
        s32 s, t;
        s = VEC_Distance(&q[2], &p[0]);
        s += VEC_Distance(&q[1], &q[2]);
        s += VEC_Distance(&q[0], &q[1]);
        t = FX_Div(s + VEC_Distance(&p[1], &q[0]), 0x8000);
        o->f[0x19] = (float)FX_Div(0x5000, t) / 4096.0f;
    }
}
