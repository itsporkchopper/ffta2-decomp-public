#include "types.h"

typedef struct { u8 a, b; } Pr;
typedef struct { Pr p[4]; } L;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 *f8;
    u8 *fc;
} E;

typedef struct {
    u16 h0;
    u16 h2;
    E e[1];
} Out;

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    struct { u16 h0, h2, h4, h6; } t[1];
} P;

extern const L data_0211b8b8;
extern u32 func_0210b070(u32 a, u16 *buf, u32 max);
extern void func_0210aca0(void *p, u32 n);
extern void func_02009594(void *p, s32 v, s32 n);

void func_0210c044(Out *o0, s32 unused, u16 *buf, u8 *buf2, P *p0)
{
    L l;
    P *p = p0;
    Out *out = o0;
    u32 i;
    u32 mask;
    u32 n;
    u32 off;
    u32 b;
    E *base;
    u16 *dst;
    E *e;
    s32 ii;
    s32 j;
    u32 k;
    u32 t;

    l = data_0211b8b8;
    off = 0;
    out->h0 = 0;
    out->h2 = 0;
    i = 0;
    base = out->e;
    mask = *(u16 *)((u8 *)p + 0x86);
    goto c1;
b1:
    if (mask != 0) {
        if (!(mask & (1 << ((u8 *)&l)[i]))) goto next;
    }
    b = ((u8 *)&l)[i];
    dst = buf + off;
    n = func_0210b070(b, dst, (u16)(0xcc - off));
    if (mask == 0 && n == 0) goto next;
    e = &base[out->h0];
    e->b0 = b;
    e->h2 = n;
    e->h4 = 0;
    e->h6 = 0;
    e->f8 = dst;
    e->fc = buf2 + off;
    if (n != 0) {
        func_0210aca0(e->f8, (u8)n);
        func_02009594(e->fc, 0, n);
        off += n;
    }
    out->h0++;
next:
    i++;
c1:
    if (i < 8) goto b1;
    out->h2 = p->h2;
    if (p->h2 >= out->h0) {
        out->h2 = (u8)(out->h0 - 1);
    }
    ii = 0;
    goto c2;
b2:
    if (p->h0 == out->e[ii].b0) {
        out->h2 = (u8)ii;
        goto d2;
    }
    ii++;
c2:
    if (ii < out->h0) goto b2;
d2:
    ii = 0;
    goto c3;
b3:
    e = &out->e[ii];
    j = 0;
    goto c4;
b4:
    if (e->b0 == p->t[j].h0) {
        e->h4 = p->t[j].h2;
        e->b1 = p->t[j].h6;
        e->h6 = p->t[j].h2 + p->t[j].h6;
        if (e->h6 >= e->h2) e->h6 = e->h2 - 1;
        t = p->t[j].h4;
        if (t != 0) {
            k = 0;
            goto c5;
b5:
            if (t == e->f8[k]) {
                e->h6 = k;
                e->b1 = 0xff;
                goto n4;
            }
            k = (u16)(k + 1);
c5:
            if (k < e->h2) goto b5;
        }
    }
n4:
    j++;
c4:
    if (j < p->h4) goto b4;
    ii++;
c3:
    if (ii < out->h0) goto b3;
}
