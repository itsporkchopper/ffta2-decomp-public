#include "types.h"

typedef struct { s16 x0, y0, x1, y1; } R;
typedef struct { s16 x0, x1, x2, x3, y0, y1, y2, y3; s32 a0, a1, a2, a3, b0, b1, b2, b3; } Q;

extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern Q *Graphics_SubtractRectsFromTexturedQuad(Q *q, R *rects, s32 n, Q *out);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_propagation off
Q *Graphics_SubtractRectsFromTexturedQuad(Q *q, R *rects, s32 n, Q *o)
{
    s32 i;
    Q p2;
    s16 rx0;
    s32 an;
    s32 bn;
    enum { a2n_MIN = (-2147483647 - 1), a2n_MAX = 2147483647 } a2n;
    s16 ry0;
    Q p1;
    s16 rx1;
    s32 den;
    s32 b2n;
    s16 ry1;
    s32 t;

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
    bn = q->b0 + t * (q->b1 - q->b0) / den;
    b2n = q->b3 + t * (q->b2 - q->b3) / den;
    an = q->a0 + t * (q->a1 - q->a0) / den;
    a2n = q->a3 + t * (q->a2 - q->a3) / den;
    p1.a0 = q->a0;
    p1.b0 = q->b0;
    p1.a1 = an;
    p1.b1 = bn;
    p1.a2 = a2n;
    p1.b2 = b2n;
    p1.a3 = q->a3;
    p1.b3 = q->b3;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = ry0;
    p1.x2 = q->x2;
    p1.y2 = ry0;
    p1.x3 = q->x3;
    p1.y3 = q->y3;
    p2.a0 = an;
    p2.b0 = bn;
    p2.a1 = q->a1;
    p2.b1 = q->b1;
    p2.a2 = q->a2;
    p2.b2 = q->b2;
    p2.a3 = a2n;
    p2.b3 = b2n;
    p2.x0 = q->x0;
    p2.y0 = ry0;
    p2.x1 = q->x1;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    p2.x3 = q->x3;
    p2.y3 = ry0;
    o = Graphics_SubtractRectsFromTexturedQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedQuad(&p2, rects, n, o);
    }
    if (q->y2 > ry1) {
    t = ry1 - q->y0;
    den = q->y1 - q->y0;
    bn = q->b0 + t * (q->b1 - q->b0) / den;
    b2n = q->b3 + t * (q->b2 - q->b3) / den;
    an = q->a0 + t * (q->a1 - q->a0) / den;
    a2n = q->a3 + t * (q->a2 - q->a3) / den;
    p1.a0 = q->a0;
    p1.b0 = q->b0;
    p1.a1 = an;
    p1.b1 = bn;
    p1.a2 = a2n;
    p1.b2 = b2n;
    p1.a3 = q->a3;
    p1.b3 = q->b3;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = ry1;
    p1.x2 = q->x2;
    p1.y2 = ry1;
    p1.x3 = q->x3;
    p1.y3 = q->y3;
    p2.a0 = an;
    p2.b0 = bn;
    p2.a1 = q->a1;
    p2.b1 = q->b1;
    p2.a2 = q->a2;
    p2.b2 = q->b2;
    p2.a3 = a2n;
    p2.b3 = b2n;
    p2.x0 = q->x0;
    p2.y0 = ry1;
    p2.x1 = q->x1;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    p2.x3 = q->x3;
    p2.y3 = ry1;
    o = Graphics_SubtractRectsFromTexturedQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedQuad(&p2, rects, n, o);
    }
    if (q->x0 < rx0) {
    t = rx0 - q->x0;
    den = q->x3 - q->x0;
    an = q->a0 + t * (q->a3 - q->a0) / den;
    a2n = q->a1 + t * (q->a2 - q->a1) / den;
    bn = q->b0 + t * (q->b3 - q->b0) / den;
    b2n = q->b1 + t * (q->b2 - q->b1) / den;
    p1.a0 = q->a0;
    p1.b0 = q->b0;
    p1.a1 = q->a1;
    p1.b1 = q->b1;
    p1.a2 = a2n;
    p1.b2 = b2n;
    p1.a3 = an;
    p1.b3 = bn;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = q->y1;
    p1.x2 = rx0;
    p1.y2 = q->y2;
    p1.x3 = rx0;
    p1.y3 = q->y3;
    p2.a0 = an;
    p2.b0 = bn;
    p2.a1 = a2n;
    p2.b1 = b2n;
    p2.a2 = q->a2;
    p2.b2 = q->b2;
    p2.a3 = q->a3;
    p2.b3 = q->b3;
    p2.x0 = rx0;
    p2.y0 = q->y0;
    p2.x1 = rx0;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    a2n = q->x3;
    p2.x3 = a2n;
    a2n = q->y3;
    p2.y3 = a2n;
    o = Graphics_SubtractRectsFromTexturedQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedQuad(&p2, rects, n, o);
    }
    if (q->x2 > rx1) {
    t = rx1 - q->x0;
    den = q->x3 - q->x0;
    an = q->a0 + t * (q->a3 - q->a0) / den;
    a2n = q->a1 + t * (q->a2 - q->a1) / den;
    bn = q->b0 + t * (q->b3 - q->b0) / den;
    b2n = q->b1 + t * (q->b2 - q->b1) / den;
    p1.a0 = q->a0;
    p1.b0 = q->b0;
    p1.a1 = q->a1;
    p1.b1 = q->b1;
    p1.a2 = a2n;
    p1.b2 = b2n;
    p1.a3 = an;
    p1.b3 = bn;
    p1.x0 = q->x0;
    p1.y0 = q->y0;
    p1.x1 = q->x1;
    p1.y1 = q->y1;
    p1.x2 = rx1;
    p1.y2 = q->y2;
    p1.x3 = rx1;
    p1.y3 = q->y3;
    p2.a0 = an;
    p2.b0 = bn;
    p2.a1 = a2n;
    p2.b1 = b2n;
    p2.a2 = q->a2;
    p2.b2 = q->b2;
    p2.a3 = q->a3;
    p2.b3 = q->b3;
    p2.x0 = rx1;
    p2.y0 = q->y0;
    p2.x1 = rx1;
    p2.y1 = q->y1;
    p2.x2 = q->x2;
    p2.y2 = q->y2;
    a2n = q->x3;
    p2.x3 = a2n;
    a2n = q->y3;
    p2.y3 = a2n;
    o = Graphics_SubtractRectsFromTexturedQuad(&p1, rects, n, o);
    return Graphics_SubtractRectsFromTexturedQuad(&p2, rects, n, o);
    }
next:
    i++;
c2:
    if (i < n) goto b2;
    MI_CpuCopy8(q, o, 0x30);
    return o + 1;
}
