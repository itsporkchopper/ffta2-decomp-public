#include "types.h"
typedef struct E { u32 a[4]; } E;
typedef struct T { u8 pad[8]; u32 n; E e[1]; } T;
typedef struct H { u8 pad[0x34]; u8 f34[0x50]; T *f84; u32 f88; u32 f8c; u32 f90; } H;
extern H *gNnsCurrentSoundArchive;
extern s32 FS_SeekFile(void *p, u32 a, u32 b);
extern s32 FS_ReadFile(void *p, u8 *buf, s32 n);
#pragma opt_lifetimes off
s32 NNS_SndArcReadFile(u32 idx, u8 *buf, s32 count, u32 off)
{
    s32 total;
    s32 lim;
    H *h;
    E *e;
    s32 chunk;
    T *t;
    s32 n;
    h = gNnsCurrentSoundArchive;
    t = h->f84;
    if (idx >= t->n) return -1;
    e = &t->e[idx];
    lim = h->f90;
    if (lim == 0) lim = count;
    total = 0;
    if (count > 0) {
        do {
            chunk = count - total;
            if (chunk > lim) chunk = lim;
            if ((u32)chunk > e->a[1] - off) chunk = e->a[1] - off;
            if (chunk == 0) break;
            if (FS_SeekFile(h->f34, e->a[0] + off, 0) == 0) return -1;
            n = FS_ReadFile(h->f34, buf, chunk);
            if (n < 0) return n;
            total += n;
            off += n;
            buf += n;
        } while (total < count);
    }
    return total;
}
