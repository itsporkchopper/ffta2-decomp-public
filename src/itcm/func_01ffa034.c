#include "types.h"
typedef struct {
    s16 s[8];
    u16 c[4];
    u32 w[8];
} Q;
typedef struct {
    s16 l;
    s16 t;
    s16 r;
    s16 b;
} Rc;
extern u32 func_01ff9808(u32 a, u32 b, s32 c, s32 d);
extern void func_02009650(void *src, void *dst, u32 n);
extern Q *func_01ffa034(Q *q, Rc *rects, s32 n, Q *out);

Q *func_01ffa034(Q *q, Rc *rects, s32 n, Q *out)
{
    Q a, b;
    s32 i = 0;
    goto c1;
l1:
    if (rects[i].l <= q->s[0] && q->s[2] <= rects[i].r &&
        rects[i].t <= q->s[4] && q->s[6] <= rects[i].b) {
        return out;
    }
    i++;
c1:
    if (i < n) goto l1;
    i = 0;
    goto c2;
l2:
    {
        s16 rl = rects[i].l;
        s16 rr = rects[i].r;
        s16 rt = rects[i].t;
        s16 rb = rects[i].b;
        if (q->s[2] <= rl) goto nx;
        if (q->s[0] >= rr) goto nx;
        if (q->s[6] <= rt) goto nx;
        if (q->s[4] >= rb) goto nx;
        if (q->s[4] < rt) {
            s32 part = rt - q->s[4];
            s32 total = q->s[5] - q->s[4];
            u16 m1 = func_01ff9808(q->c[0], q->c[1], total, part);
            u16 m2 = func_01ff9808(q->c[3], q->c[2], total, part);
            a.c[0] = q->c[0];
            a.c[1] = m1;
            a.c[2] = m2;
            a.c[3] = q->c[3];
            a.s[0] = q->s[0];
            a.s[1] = q->s[1];
            a.s[2] = q->s[2];
            a.s[3] = q->s[3];
            a.s[4] = q->s[4];
            a.s[5] = rt;
            a.s[6] = rt;
            a.s[7] = q->s[7];
            b.c[0] = m1;
            b.c[1] = q->c[1];
            b.c[2] = q->c[2];
            b.c[3] = m2;
            b.s[0] = q->s[0];
            b.s[1] = q->s[1];
            b.s[2] = q->s[2];
            b.s[3] = q->s[3];
            b.s[4] = rt;
            b.s[5] = q->s[5];
            b.s[6] = q->s[6];
            b.s[7] = rt;
            return func_01ffa034(&b, rects, n, func_01ffa034(&a, rects, n, out));
        }
        if (q->s[6] > rb) {
            s32 part = rb - q->s[4];
            s32 total = q->s[5] - q->s[4];
            u16 m1 = func_01ff9808(q->c[0], q->c[1], total, part);
            u16 m2 = func_01ff9808(q->c[3], q->c[2], total, part);
            a.c[0] = q->c[0];
            a.c[1] = m1;
            a.c[2] = m2;
            a.c[3] = q->c[3];
            a.s[0] = q->s[0];
            a.s[1] = q->s[1];
            a.s[2] = q->s[2];
            a.s[3] = q->s[3];
            a.s[4] = q->s[4];
            a.s[5] = rb;
            a.s[6] = rb;
            a.s[7] = q->s[7];
            b.c[0] = m1;
            b.c[1] = q->c[1];
            b.c[2] = q->c[2];
            b.c[3] = m2;
            b.s[0] = q->s[0];
            b.s[1] = q->s[1];
            b.s[2] = q->s[2];
            b.s[3] = q->s[3];
            b.s[4] = rb;
            b.s[5] = q->s[5];
            b.s[6] = q->s[6];
            b.s[7] = rb;
            return func_01ffa034(&b, rects, n, func_01ffa034(&a, rects, n, out));
        }
        if (q->s[0] < rl) {
            s32 part = rl - q->s[0];
            s32 total = q->s[3] - q->s[0];
            u16 m1 = func_01ff9808(q->c[0], q->c[3], total, part);
            u16 m2 = func_01ff9808(q->c[1], q->c[2], total, part);
            a.c[0] = q->c[0];
            a.c[1] = q->c[1];
            a.c[2] = m2;
            a.c[3] = m1;
            a.s[0] = q->s[0];
            a.s[1] = q->s[1];
            a.s[2] = rl;
            a.s[3] = rl;
            a.s[4] = q->s[4];
            a.s[5] = q->s[5];
            a.s[6] = q->s[6];
            a.s[7] = q->s[7];
            b.c[0] = m1;
            b.c[1] = m2;
            b.c[2] = q->c[2];
            b.c[3] = q->c[3];
            b.s[0] = rl;
            b.s[1] = rl;
            b.s[2] = q->s[2];
            b.s[3] = q->s[3];
            b.s[4] = q->s[4];
            b.s[5] = q->s[5];
            b.s[6] = q->s[6];
            b.s[7] = q->s[7];
            return func_01ffa034(&b, rects, n, func_01ffa034(&a, rects, n, out));
        }
        if (q->s[2] > rr) {
            s32 part = rr - q->s[0];
            s32 total = q->s[3] - q->s[0];
            u16 m1 = func_01ff9808(q->c[0], q->c[3], total, part);
            u16 m2 = func_01ff9808(q->c[1], q->c[2], total, part);
            a.c[0] = q->c[0];
            a.c[1] = q->c[1];
            a.c[2] = m2;
            a.c[3] = m1;
            a.s[0] = q->s[0];
            a.s[1] = q->s[1];
            a.s[2] = rr;
            a.s[3] = rr;
            a.s[4] = q->s[4];
            a.s[5] = q->s[5];
            a.s[6] = q->s[6];
            a.s[7] = q->s[7];
            b.c[0] = m1;
            b.c[1] = m2;
            b.c[2] = q->c[2];
            b.c[3] = q->c[3];
            b.s[0] = rr;
            b.s[1] = rr;
            b.s[2] = q->s[2];
            b.s[3] = q->s[3];
            b.s[4] = q->s[4];
            b.s[5] = q->s[5];
            b.s[6] = q->s[6];
            b.s[7] = q->s[7];
            return func_01ffa034(&b, rects, n, func_01ffa034(&a, rects, n, out));
        }
    }
nx:
    i++;
c2:
    if (i < n) goto l2;
    func_02009650(q, out, 0x38);
    return out + 1;
}
