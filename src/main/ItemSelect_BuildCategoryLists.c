#pragma opt_loop_invariants off
#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off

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

typedef struct { u16 h0, h2, h4, h6; } Q;

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    Q t[1];
} P;

extern const L gItemSelectCategoryOrder;
extern u32 ItemSelect_CollectOwnedItemsByCategory(u32 a, u16 *buf, u32 max);
extern void ItemMenu_SortItemIds(void *p, u32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void ItemSelect_BuildCategoryLists(Out *o0, s32 unused, u16 *buf, u8 *buf2, P *p0)
{
    L l;
    P *p = p0;
    Out *out = o0;
    u32 i;
    u32 mask;
    u32 n;
    u32 off;
    u32 b;
    u16 *dst;
    E *e;
    u32 k;
    Q *tb;
    s32 j;
    u32 t;
    Q *q;
    u32 h2v;

    l = gItemSelectCategoryOrder;
    off = 0;
    out->h0 = 0;
    out->h2 = 0;
    i = 0;
    mask = *(u16 *)((u8 *)p + 0x86);
    goto c1;
b1:
    if (mask != 0) {
        if (!(mask & (1 << ((u8 *)&l)[i]))) goto next;
    }
    b = ((u8 *)&l)[i];
    dst = buf + off;
    n = ItemSelect_CollectOwnedItemsByCategory(b, dst, (u16)(0xcc - off));
    if (mask == 0 && n == 0) goto next;
    e = &out->e[out->h0];
    e->b0 = b;
    e->h2 = n;
    e->h4 = 0;
    e->h6 = 0;
    e->f8 = dst;
    e->fc = buf2 + off;
    if (n != 0) {
        ItemMenu_SortItemIds(e->f8, (u8)n);
        MI_CpuFill8(e->fc, 0, n);
        off += n;
    }
    out->h0++;
next:
    i++;
c1:
    if (i < 8) goto b1;
    h2v = p->h2;
    out->h2 = h2v;
    if (h2v >= out->h0) {
        out->h2 = (u8)(out->h0 - 1);
    }
    i = 0;
    goto c2;
b2:
    if (p->h0 == out->e[i].b0) {
        out->h2 = (u8)i;
        goto d2;
    }
    i++;
c2:
    if ((s32)i < ((volatile Out *)out)->h0) goto b2;
d2:
    i = 0;
    goto c3;
b3:
    e = &out->e[i];
    j = 0;
    tb = p->t;
    goto c4;
b4:
    q = &tb[j];
    if (e->b0 == q->h0) {
        e->h4 = q->h2;
        e->b1 = q->h6;
        e->h6 = q->h2 + q->h6;
        { u16 h2 = e->h2; if (e->h6 >= h2) e->h6 = h2 - 1; }
        t = q->h4;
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
    i++;
c3:
    if ((s32)i < out->h0) goto b3;
}
