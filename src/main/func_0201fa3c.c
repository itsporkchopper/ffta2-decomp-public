#include "types.h"

typedef struct {
    u32 flag : 1;
    u32 off : 25;
    u32 hi : 6;
    u32 f1 : 17;
    u32 pad1 : 15;
    u32 f2 : 23;
    u32 pad2 : 9;
    u8 pad[0x24];
} L9;
typedef struct {
    u8 *base;
    u32 b;
} E;

extern E *data_02126e30;
extern struct {
    u32 pad;
    u32 f4;
} data_02126194;

extern s32 func_02013fbc(void);
extern s32 func_0201f590(u8 *a, u32 b);
extern void func_02009650(void *src, void *dst, u32 n);

#define LE32(p) ((p)[0] + ((p)[1] << 8) + ((p)[2] << 16) + ((p)[3] << 24))

void func_0201fa3c(u8 *a, u32 *o0, u32 *o1, u32 *o2)
{
    L9 l;
    L9 *pl;
    s32 n;
    s32 idx;
    u8 *base;
    u8 *p;
    u8 *q;
    u32 v;
    u32 lr;
    u32 cnt;
    s32 j;
    s32 ok;
    u32 key;
    u32 k;
    pl = &l;
    *(u32 *)((u8 *)pl + 8) = 0;
    n = func_02013fbc();
    idx = func_0201f590(a, data_02126194.f4);
    func_02009650(data_02126e30->base + 8 + idx * 9, pl, 9);
    if (pl->flag == 0) {
        *o1 = pl->off << 2;
        *o0 = ((pl->f1 << 6) + pl->hi) << 2;
        *o2 = pl->f2 << 2;
        return;
    }
    base = data_02126e30->base;
    j = 0;
    p = base + pl->off;
    v = (pl->f1 << 6) + pl->hi;
    lr = pl->f2;
    cnt = base[pl->off];
    q = p + 1;
    goto cond;
body:
    p = q;
    q += 4;
    if (j != 0) {
        q += 8;
    }
    ok = 1;
    goto chk;
loop:
    k = q[1];
    if (n > k) {
        if (key != a[k]) {
            ok = 0;
        }
    } else {
        ok = 0;
    }
    q += 2;
chk:
    key = q[0];
    if (key != 0) goto loop;
    q += 1;
    if (ok != 0) {
        u32 v0 = LE32(p);
        if (j != 0) {
            u8 *r = p + 4;
            v = LE32(r);
            r = p + 8;
            lr = LE32(r);
        }
        *o1 = v0 << 2;
        *o0 = v << 2;
        *o2 = lr << 2;
        return;
    }
    j++;
cond:
    if (j < cnt) goto body;
}
