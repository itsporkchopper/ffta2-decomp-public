#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad[0xc];
    s32 f10;
    s32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u16 h24;
} N;
typedef struct { u8 pad[4]; u8 b4; u8 b5; } A;

extern s32 func_020c965c(A *, s32);
extern N *func_020c96a4(A *, s32);
extern s32 func_020c9648(A *, s32, s32);
extern s32 func_020c8240(A *, u32, s32, s32, s32, s32, u8 *, u8 *, u8 *);

#pragma opt_lifetimes off
s32 func_020c96dc(A *pa, s32 pb, s32 c, u32 *d, s32 e, u8 *pf, s32 pg, s32 ph)
{
    u8 l[4];
    s32 h;
    s32 idx;
    N *n;
    u8 *f;
    s32 b;
    A *a;
    s32 g;
    s32 r;
    u32 m;
    volatile s32 ve;
    a = pa;
    b = pb;
    f = pf;
    l[3] = 0xff;
    l[2] = 0xff;
    l[0] = a->b4;
    l[1] = a->b5;
    idx = func_020c965c(a, b);
    ve = e;
    h = ph;
    g = pg;
    goto cond;
body:
    n = func_020c96a4(a, idx);
    if (n->f14 <= 0) goto after;
    if ((n->f20 & 0x108) != 0) goto next;
    m = n->f18 & 7;
    if (g != 0) {
        if (m == 1) goto next;
        if (h == 0) {
            if (m != 2) goto next;
            if ((n->f18 & 0x100) != 0) goto act;
            goto next;
        } else {
            if ((n->f18 & 0x40) != 0) goto next;
            if ((n->f18 & 0x10) != 0) goto next;
            if ((n->f18 & 0x400) == 0) goto act;
            goto next;
        }
    } else {
        if (m == 2) goto next;
        if (h == 0) {
            if (m != 1) goto act;
            if ((n->f18 & 0x100) != 0) goto act;
            goto next;
        } else {
            if ((n->f18 & 0x80) != 0) goto next;
        }
    }
act:
    r = func_020c8240(a, n->h24, b, 6, c, ve, f, &l[0], &l[2]);
    if (r < -1) return 0;
    if (r != -1 && r != 0) {
        *d = n->h24;
        return r;
    }
next:
    idx = func_020c9648(a, idx, b);
cond:
    if (idx >= 0) goto body;
after:
    if (l[2] == 0xff || f == 0) return 0;
    f[0] = l[2];
    f[1] = l[3];
    return 3;
}
