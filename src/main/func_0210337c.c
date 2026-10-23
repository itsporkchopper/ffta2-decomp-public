#include "types.h"
typedef struct { float x, y, z, w; } V4;
typedef struct { float x, y, z; } V3;
typedef struct { u8 pad[0x10]; s16 h10, h12, h14; u8 pad2[0x0e]; s32 f24, f28; u16 pad2c; u8 b2e; u8 pad2f; s32 f30; void *f34; } S;
typedef struct { u8 pad[8]; S *s; void (*wait)(s32); } O;
extern void func_0204304c(V4 *out, V4 *pts, s32 n, float t);
extern void func_020a2b0c(s32 a);
extern void func_02103318(void *a, S *s);
void func_0210337c(O *o)
{
    S *s = o->s;
    V4 pts[3];
    V4 out;
    float a, b, c;
    float t, r8, r9;
    s32 i;
    a = (float)s->h10 / 100.0f;
    pts[2].x = pts[1].x = pts[0].x = a;
    c = (float)s->h14 / 100.0f;
    pts[2].z = pts[1].z = pts[0].z = c;
    b = (float)s->h12 / 100.0f;
    pts[2].y = pts[0].y = b;
    pts[1].y = 0.64f + b;
    s->f24 = 0x1000;
    s->f28 = 0x1000;
    s->b2e = 0x1f;
    func_020a2b0c(0x25);
    t = 0.0f;
    for (;;) {
        if (t >= 2.0f) t = 2.0f;
        if (t >= 0.5f) {
            s->b2e = 0x1f;
        } else {
            s->b2e = (u8)(31.0f * (0.5f + t));
        }
        if (t < 1.0f) {
            r8 = 1.0f + 0.5f * t;
            r9 = 1.0f + 1.5f * (1.0f - t);
        } else {
            r8 = 1.0f + 0.5f * (2.0f - t);
            r9 = 1.0f;
        }
        if (r8 > 0.0f) s->f24 = (s32)(0.5f + 2048.0f * r8);
        else s->f24 = (s32)(2048.0f * r8 - 0.5f);
        if (r9 > 0.0f) s->f28 = (s32)(0.5f + 2048.0f * r9);
        else s->f28 = (s32)(2048.0f * r9 - 0.5f);
        func_0204304c(&out, pts, 3, t);
        s->h10 = (s32)(100.0f * out.x);
        s->h12 = (s32)(100.0f * out.y);
        s->h14 = (s32)(100.0f * out.z);
        o->wait(1);
        if (t >= 2.0f) break;
        t = t + 0.1f;
    }
    o->wait(0x28);
    i = 0x1f;
    while (s->b2e != 0) {
        o->wait(1);
        i -= 2;
        if (i < 0) i = 0;
        s->b2e = i;
    }
    s->f30 = 0;
    func_02103318(s->f34, s);
}
