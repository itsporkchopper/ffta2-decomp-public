#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 f0; u8 pad4[4]; u8 w; u8 h; u8 pad[0x1084 - 0xa]; s32 n; } S;
typedef struct { u8 pad[0x10]; u32 f10; } Ent;
typedef struct { u16 arr[0x400]; u16 cnt; } W;

extern void *__alloca(u32 n);
extern s32 func_020b5424(u32 a, u32 b);
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *p, u32 a);
extern s32 func_02044294(u32 x, u32 y);
extern s32 func_020c9674(S *s, u32 id);
extern Ent *func_020c96a4(S *s, s32 k);
extern s32 func_020c968c(S *s, s32 k, u32 id);
extern s32 func_020c5758(S *s, u8 *list, u32 idx, u32 b, u32 c, u32 d, u32 e);
extern void func_020c5850(S *s, s8 *buf, u32 c, u32 d, u8 *list, s32 count);
extern W *func_020c0d74(S *s);
extern s32 _s32_div_f(s32 a, s32 b);
extern u8 *func_020c2910(S *s, u8 x, u8 y);
extern s32 func_020c56fc(S *s, s8 *buf, u8 x, u8 y);
extern u32 func_020c41a4(S *s, s32 i, u8 *r, u8 *q);
extern s32 func_020c0300(u32 a, u32 b, u32 x, u32 y);
extern s32 func_020c09ec(u8 *q, s32 x, s32 y, u32 n);
extern s32 func_020c0fa0(void *s, u8 *base, u32 n, u32 b, u32 x, u32 y, u32 z);
extern u8 *func_020c4bec(S *s);
extern u32 func_0201eb88(u32 a);

typedef struct { s32 lim; u8 *q; W *w; s32 total; u8 *base; s32 t; s32 cnt2; s32 ij; u8 b2c; u8 b2d; } L;


#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
s32 func_020c59e4(S *s, u32 id, s32 flag)
{
    s8 *buf;
    L l;
    u16 *cp;

    if (flag >= 0) {
        l.lim = flag & 0xff;
    } else {
        l.lim = func_020b5424(s->f0, 0x34) & 0xff;
    }
    l.q = func_0205d828(func_020672ec() + 0x9db8, s->f0);
    l.total = (s16)s->w * (s16)s->h;
    buf = (s8 *)__alloca(l.total);
    {
        u32 yy;
        s32 x;
        s32 y;
        y = 0;
        goto yc;
    yb:
        x = 0;
        yy = y & 0xff;
        goto xc;
    xb:
        if (func_02044294(x & 0xff, yy) != 0) {
            buf[(u16)(s->w * yy + (x & 0xff))] = 1;
        } else {
            buf[(u16)(s->w * yy + (x & 0xff))] = -1;
        }
        x++;
    xc:
        if (x < s->w) goto xb;
        y++;
    yc:
        if (y < s->h) goto yb;
    }
    s->n = 0;
    l.base = (u8 *)s + 8 + 0x10000;
    {
        Ent *ent;
        s32 k;
        u32 o;
        s32 ux;
        k = func_020c9674(s, id);
        goto kc;
    kb:
        ent = func_020c96a4(s, k);
        o = ent->f10;
        if (o != s->f0) {
            s32 uy;
            s32 c;
            ux = func_020b5424(o, 0x2e);
            uy = func_020b5424(o, 0x2f);
            c = func_020c5758(s, l.base, 0x200, ent->f10, id, ux & 0xff, uy & 0xff);
            func_020c5850(s, buf, ent->f10, id, l.base, c);
        }
        k = func_020c968c(s, k, id);
    kc:
        if (k >= 0) goto kb;
    }
    {
        s32 wd;
        s32 rx;
        s32 ry;
        u8 *e2;
        l.w = func_020c0d74(s);
        cp = &l.w->cnt;
        l.ij = 0;
        *cp = 0;
        goto ic;
    ib:
        if (buf[l.ij] > 0) {
            wd = s->w;
            ry = (u8)(l.ij / wd);
            rx = (u8)(l.ij % wd);
            if (wd > rx && s->h > ry) {
                l.w->arr[(*cp)++] = l.ij;
                e2 = func_020c2910(s, rx, ry);
                e2[2] = func_020c56fc(s, buf, rx, ry);
            }
        }
        l.ij++;
    ic:
        if (l.ij < l.total) goto ib;
    }
    {
        u8 *e;
        u8 *q2;
        s32 m;
        Pr *p;
        l.ij = 0;
        goto jc;
    jb:
        func_020c41a4(s, l.ij, &l.b2d, &l.b2c);
        l.cnt2 = func_020c5758(s, l.base, 0x200, s->f0, id, l.b2d, l.b2c);
        l.t = func_020c56fc(s, buf, l.b2d, l.b2c) & 0xff;
        m = 0;
        goto mc;
    mb:
        p = &((Pr *)l.base)[m];
        if (func_020c0300(s->f0, id, ((Pr *)l.base)[m].x, p->y) == 0) goto mnext;
        if (func_020c09ec(l.q, (s8)p->x, (s8)p->y, l.lim) == 0) goto mnext;
        q2 = func_020c2910(s, p->x, p->y);
        e = func_020c4bec(s);
        if (e == 0) {
            return s->n;
        }
        { u8 a = q2[0], b = q2[1]; e[4] = a; e[5] = b; }
        { u8 a = q2[2], b = q2[3]; e[6] = a; e[7] = b; }
        e[6] = l.t;
        e[7] = func_0201eb88(0);
        e[2] = l.b2d;
        e[3] = l.b2c;
        e[0] = p->x;
        e[1] = p->y;
    mnext:
        m++;
    mc:
        if (m < l.cnt2) goto mb;
        l.ij++;
    jc:
        if (l.ij < l.w->cnt) goto jb;
    }
    return s->n;
}
