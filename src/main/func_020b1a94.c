#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad1[0x60];
    s16 f68;
} Ent;

typedef struct {
    Ent *e;
    s16 key;
    s16 idx;
} Item;

typedef struct {
    Ent *a[28];
    Ent *b[28];
    u32 n;
} G;

extern G data_02130fc8;
extern void func_02009594(void *p, s32 v, u32 n);
extern s32 func_020b1a70();
extern void func_0208a780(void *work, void *base, u32 size, u32 n, void *cmp);

void func_020b1a94(void)
{
    G *g;
    s32 i;
    u8 work[0x68];
    s32 cnt;
    Item buf[28];
    Ent *e;
    s32 n;
    g = &data_02130fc8;

    func_02009594(buf, 0, 0xe0);
    n = 0;
    i = 0;
    goto c1;
b1:
    e = g->a[i];
    if (e != 0 && e->f4 == 0) {
        buf[n].e = e;
        *(s16 *)((u8 *)buf + 6 + n * 8) = n;
        *(s16 *)((u8 *)buf + 4 + n * 8) = e->f68;
        n++;
    }
    i++;
c1:
    if (i < 0x1c) goto b1;
    cnt = n;
    i = 0;
    goto c2;
b2:
    e = g->a[i];
    if (e != 0 && e->f4 != 0) {
        buf[n].e = e;
        *(s16 *)((u8 *)buf + 6 + n * 8) = n;
        *(s16 *)((u8 *)buf + 4 + n * 8) = e->f68;
        n++;
    }
    i++;
c2:
    if (i < 0x1c) goto b2;
    if (cnt > 0) {
        func_0208a780(work, buf, 8, cnt, func_020b1a70);
    }
    func_02009594(g->b, 0, 0x70);
    n = 0;
    i = 0;
    goto c3;
b3:
    {
        Ent *p = buf[i].e;
        i++;
        if (p != 0) {
            g->b[n] = p;
            n++;
        }
    }
c3:
    if (i < 0x1c) goto b3;
}
