#include "types.h"
typedef struct E { u32 a[4]; } E;
typedef struct T { u8 pad[8]; u32 n; E e[1]; } T;
typedef struct H { u8 pad[0x34]; u8 f34[0x50]; T *f84; u32 f88; u32 f8c; u32 f90; } H;
extern H *data_02124d70;
extern s32 func_0200c57c(void *p, u32 a, u32 b);
extern s32 func_0200c56c(void *p, u8 *buf, s32 n);
#pragma opt_lifetimes off
s32 func_0201c38c(u32 idx, u8 *buf, s32 count, u32 off)
{
    s32 total;
    s32 lim;
    s32 chunk;
    H *h;
    E *e;
    T *t;
    s32 n;
    h = data_02124d70;
    t = h->f84;
    if (idx >= t->n) return -1;
    lim = h->f90;
    if (lim == 0) lim = count;
    e = &t->e[idx];
    total = 0;
    if (count > 0) {
        do {
            chunk = count - total;
            if (chunk > lim) chunk = lim;
            if ((u32)chunk > e->a[1] - off) chunk = e->a[1] - off;
            if (chunk == 0) break;
            if (func_0200c57c(h->f34, e->a[0] + off, 0) == 0) return -1;
            n = func_0200c56c(h->f34, buf, chunk);
            if (n < 0) return n;
            total += n;
            off += n;
            buf += n;
        } while (total < count);
    }
    return total;
}
