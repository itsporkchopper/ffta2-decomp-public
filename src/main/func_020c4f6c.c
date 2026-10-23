#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 f0; u8 pad4[4]; u8 w; u8 h; u8 pad[0x1084 - 0xa]; s32 n; } S;
typedef struct { u8 pad[5]; u8 f5; } Inf;
typedef struct { u8 pad[0x38]; u32 f38; u8 pad2[8]; } Res;

extern s32 func_020b5424(u32 a, u32 b);
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *p, u32 a);
extern s32 func_0205d368(u8 *buf, u32 a, u32 b, u32 c);
extern u32 func_0205ea6c(u32 a, u32 b);
extern s32 func_02045f50(u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h);
extern s32 func_020c0300(u32 a, u32 b, u32 x, u32 y);
extern s32 func_020c09ec(u8 *q, u32 x, u32 y, u32 n);
extern s32 func_020c0934(u8 *p, s32 n, u32 a);
extern s32 func_02048c08(u32 a, u32 b);
extern Inf *func_020cb3bc(u32 id);
extern s32 func_020ed764(u32 a, u32 b, u32 x, u32 y, u32 px, u32 py, u32 f5, Res *r, u32 z);
extern s32 func_020c0fa0(void *s, u8 *base, u32 n, u32 b, u32 x, u32 y, u32 z);
extern u8 *func_020c2910(S *s, u32 x, u32 y);
extern u8 *func_020c4bec(S *s);
extern u8 func_0201eb88(u32 a);

#pragma opt_strength_reduction off
s32 func_020c4f6c(S *s, u32 a, u32 c, s32 flag)
{
    u32 lim;
    u8 *q;
    u32 id;
    u8 *base0;
    u8 *base1;
    s32 cnt;
    s32 n1;
    s32 k;
    s32 j;
    Pr buf[10];
    Res res;
    Pr *p;
    Pr *r7;
    s32 m;
    s32 r;
    u8 *q2;
    u8 *e;
    s32 x;
    s32 y;

    if (flag >= 0) {
        lim = flag & 0xff;
    } else {
        lim = func_020b5424(s->f0, 0x34) & 0xff;
    }
    s->n = 0;
    q = func_0205d828(func_020672ec() + 0x9db8, s->f0);
    x = func_020b5424(c, 0x2e);
    y = func_020b5424(c, 0x2f);
    cnt = func_0205d368((u8 *)buf, c, x & 0xff, y & 0xff);
    id = func_0205ea6c(s->f0, 0);
    base0 = (u8 *)s + 8;
    base1 = base0 + 0x10000;
    k = 0;
    goto kc;
kb:
    p = &buf[k];
    n1 = func_02045f50(base1, s->f0, id, a, 0x10, p->x, p->y, (s8)p->x, (s8)p->y);
    j = 0;
    goto jc;
jb:
    r7 = &((Pr *)base1)[j];
    if (func_020c0300(s->f0, a, ((Pr *)base1)[j].x, r7->y) == 0) goto next;
    if (func_020c09ec(q, r7->x, r7->y, lim) == 0) goto next;
    m = func_02045f50(base0 + 0x10800, s->f0, id, a, 1, r7->x, r7->y, (s8)p->x, (s8)p->y);
    if (func_020c0934(base0 + 0x10800, m, c) == 0) goto next;
    if (func_02048c08(id, a) != 0) {
        Inf *o = func_020cb3bc(id);
        if (func_020ed764(s->f0, c, r7->x, r7->y, p->x, p->y, o->f5, &res, 0) == 0) goto next;
        if (res.f38 != c) goto next;
    }
    r = func_020c0fa0(s, base0 + 0x10800, m, a, r7->x, r7->y, s->f0);
    if (r == 0) goto next;
    if (r > 0xff) r = 0xff;
    if (r < 0) r = 0;
    q2 = func_020c2910(s, r7->x, r7->y);
    e = func_020c4bec(s);
    if (e == 0) {
        return s->n;
    }
    e[4] = q2[0];
    e[5] = q2[1];
    e[6] = q2[2];
    e[7] = q2[3];
    e[6] = r;
    e[7] = func_0201eb88(0);
    e[2] = p->x;
    e[3] = p->y;
    e[0] = r7->x;
    e[1] = r7->y;
next:
    j++;
jc:
    if (j < n1) goto jb;
    k++;
kc:
    if (k < cnt) goto kb;
    return s->n;
}
