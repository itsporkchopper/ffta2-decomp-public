#include "types.h"

typedef struct { s16 x0, y0, x1, y1; } R;
typedef struct { s16 x0, x1, x2, x3, y0, y1, y2, y3; u16 c0, c1, c2, c3; u32 w0, w1, w2, w3, w4, w5, w6, w7; } Q;

extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern u32 Color_InterpolateRgb555(s32 a, s32 b, s32 c, s32 d);
extern Q *Graphics_SubtractRectsFromTexturedColorQuad(Q *q, R *rects, s32 n, Q *out);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_propagation off
Q *Graphics_SubtractRectsFromTexturedColorQuad(Q *q, R *rects, s32 n, Q *o)
{
    s32 den;
    u32 wn;
    enum { T_MIN=(-2147483647 - 1), T_MAX=2147483647 } t;
    s16 rx0;
    s16 ry0;
    s16 rx1;
    Q p2;
    s16 ry1;
    u32 c3n;
    s32 i;
    u32 c2n;
    Q p1;
    u32 c1n;

    i = 0;
    goto c1;
b1:
    {
        s16 ax = rects[i].x0;
        R *r = &rects[i];
        s16 bx = r->x1;
        if (ax <= q->x0 && q->x2 <= bx) {
            s16 ay = r->y0;
            s16 by = r->y1;
            if (ay <= q->y0 && q->y2 <= by) return o;
        }
    }
    i++;
c1:
    if (i < n) goto b1;

    i = 0;
    goto c2;
b2:
    rx0 = rects[i].x0;
    if (q->x2 <= rx0) goto next;
    rx1 = rects[i].x1;
    if (q->x0 >= rx1) goto next;
    ry0 = rects[i].y0;
    if (q->y2 <= ry0) goto next;
    ry1 = rects[i].y1;
    if (q->y0 >= ry1) goto next;
    if (q->y0 < ry0) {
    t = ry0 - q->y0;
    den = q->y1 - q->y0;
    c1n = Color_InterpolateRgb555(q->c0, q->c1, den, t);
    c2n = Color_InterpolateRgb555(q->c3, q->c2, den, t);
    p1.c0 = q->c0;
    p1.c1 = c1n;
    p1.c2 = c2n;
    p1.c3 = q->c3;
    wn = q->w4 + t * (q->w5 - q->w4) / den;
    p1.w0 = q->w0;
    p1.w4 = q->w4;
    p1.w1 = q->w1;
    p1.w5 = wn;
    p1.w2 = q->w2;
    p1.w6 = wn;
    p1.w3 = q->w3;
    p1.w7 = q->w7;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = ry0;
    p1.x2 = q->x2;
    p1.y2 = ry0;
    p1.x3 = q->x3;
    p1.y3 = q->y3;
    p2.c0 = c1n;
    p2.c1 = q->c1;
    p2.c2 = q->c2;
    p2.c3 = c2n;
    p2.w0 = q->w0;
    p2.w4 = wn;
    p2.w1 = q->w1;
    p2.w5 = q->w5;
    p2.w2 = q->w2;
    p2.w6 = q->w6;
    p2.w3 = q->w3;
    p2.w7 = wn;
    p2.x0 = q->x0;
    p2.y0 = ry0;
    p2.x1 = q->x1;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    p2.x3 = q->x3;
    p2.y3 = ry0;
    o = Graphics_SubtractRectsFromTexturedColorQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedColorQuad(&p2, rects, n, o);
    }
    if (q->y2 > ry1) {
    t = ry1 - q->y0;
    den = q->y1 - q->y0;
    c1n = Color_InterpolateRgb555(q->c0, q->c1, den, t);
    c2n = Color_InterpolateRgb555(q->c3, q->c2, den, t);
    p1.c0 = q->c0;
    p1.c1 = c1n;
    p1.c2 = c2n;
    p1.c3 = q->c3;
    wn = q->w4 + t * (q->w5 - q->w4) / den;
    p1.w0 = q->w0;
    p1.w4 = q->w4;
    p1.w1 = q->w1;
    p1.w5 = wn;
    p1.w2 = q->w2;
    p1.w6 = wn;
    p1.w3 = q->w3;
    p1.w7 = q->w7;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = ry1;
    p1.x2 = q->x2;
    p1.y2 = ry1;
    p1.x3 = q->x3;
    p1.y3 = q->y3;
    p2.c0 = c1n;
    p2.c1 = q->c1;
    p2.c2 = q->c2;
    p2.c3 = c2n;
    p2.w0 = q->w0;
    p2.w4 = wn;
    p2.w1 = q->w1;
    p2.w5 = q->w5;
    p2.w2 = q->w2;
    p2.w6 = q->w6;
    p2.w3 = q->w3;
    p2.w7 = wn;
    p2.x0 = q->x0;
    p2.y0 = ry1;
    p2.x1 = q->x1;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    p2.x3 = q->x3;
    p2.y3 = ry1;
    o = Graphics_SubtractRectsFromTexturedColorQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedColorQuad(&p2, rects, n, o);
    }
    if (q->x0 < rx0) {
    t = rx0 - q->x0;
    den = q->x3 - q->x0;
    c3n = Color_InterpolateRgb555(q->c0, q->c3, den, t);
    c2n = Color_InterpolateRgb555(q->c1, q->c2, den, t);
    p1.c0 = q->c0;
    p1.c1 = q->c1;
    p1.c2 = c2n;
    p1.c3 = c3n;
    wn = q->w0 + t * (q->w3 - q->w0) / den;
    p1.w0 = q->w0;
    p1.w4 = q->w4;
    p1.w1 = q->w1;
    p1.w5 = q->w5;
    p1.w2 = wn;
    p1.w6 = q->w6;
    p1.w3 = wn;
    p1.w7 = q->w7;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = q->y1;
    p1.x2 = rx0;
    p1.y2 = q->y2;
    p1.x3 = rx0;
    p1.y3 = q->y3;
    p2.c0 = c3n;
    p2.c1 = c2n;
    p2.c2 = q->c2;
    p2.c3 = q->c3;
    p2.w0 = wn;
    p2.w4 = q->w4;
    p2.w1 = wn;
    p2.w5 = q->w5;
    p2.w2 = q->w2;
    p2.w6 = q->w6;
    p2.w3 = q->w3;
    p2.w7 = q->w7;
    p2.x0 = rx0;
    p2.y0 = q->y0;
    p2.x1 = rx0;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    p2.x3 = q->x3;
    p2.y3 = q->y3;
    o = Graphics_SubtractRectsFromTexturedColorQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedColorQuad(&p2, rects, n, o);
    }
    if (q->x2 > rx1) {
    t = rx1 - q->x0;
    den = q->x3 - q->x0;
    c3n = Color_InterpolateRgb555(q->c0, q->c3, den, t);
    c2n = Color_InterpolateRgb555(q->c1, q->c1, den, t);
    p1.c0 = q->c0;
    p1.c1 = q->c1;
    p1.c2 = c2n;
    p1.c3 = c3n;
    wn = q->w0 + t * (q->w3 - q->w0) / den;
    p1.w0 = q->w0;
    p1.w4 = q->w4;
    p1.w1 = q->w1;
    p1.w5 = q->w5;
    p1.w2 = wn;
    p1.w6 = q->w6;
    p1.w3 = wn;
    p1.w7 = q->w7;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = q->y1;
    p1.x2 = rx1;
    p1.y2 = q->y2;
    p1.x3 = rx1;
    p1.y3 = q->y3;
    p2.c0 = c3n;
    p2.c1 = c2n;
    p2.c2 = q->c2;
    p2.c3 = q->c3;
    p2.w0 = wn;
    p2.w4 = q->w4;
    p2.w1 = wn;
    p2.w5 = q->w5;
    p2.w2 = q->w2;
    p2.w6 = q->w6;
    p2.w3 = q->w3;
    p2.w7 = q->w7;
    p2.x0 = rx1;
    p2.y0 = q->y0;
    p2.x1 = rx1;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    p2.x3 = q->x3;
    p2.y3 = q->y3;
    o = Graphics_SubtractRectsFromTexturedColorQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedColorQuad(&p2, rects, n, o);
    }
next:
    i++;
c2:
    if (i < n) goto b2;
    MI_CpuCopy8(q, o, 0x38);
    return o + 1;
}
