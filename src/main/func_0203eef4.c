#include "types.h"

extern u32 func_0203ee80(void *e, u32 b);
extern u32 func_0203dbc4(void *e, s32 i, u16 *a, u16 *b);
extern u32 func_02041624(void *l, u32 k);
extern s32 func_0209171c(void);
extern u32 func_0203e4e0(void *g, void *p, u32 a, u32 b, u32 c, u32 d, u32 e);

typedef struct {
    u8 pad[0x3dc0];
    void *f3dc0;
} C;

typedef struct {
    u8 pad[0x5fa0];
    C *fa0;
} G;

typedef struct {
    u8 pad[0x10];
    u32 f10[8];
    u8 pad2[0x140 - 0x30];
    s16 f140;
    u8 f142;
    u8 f143;
    u32 f144;
    u8 pad3[0x14c - 0x148];
    u32 f14c;
} E;

#pragma opt_strength_reduction off

void func_0203eef4(G *g, E *e)
{
    u32 flags = e->f144;
    u32 w;
    u32 ok2; 
    u32 *row; 
    s32 j; 
    u32 k; 
    u32 ok1; 
    u32 i; 
    u32 v; 
    u16 x, y;
    u32 key;
    u32 r6, r8, res;

    w = func_0203ee80(e, e->f143);
    if ((e->f144 & 0x1000) == 0) {
        row = (u32 *)((u8 *)e + w * 16);
        j = i = 0;
        ok1 = 1;
        goto lc;
    lb:
        v = row[4 + j];
        if (v == 0xffffffff) goto lnext;
        if (v == 0) {
            func_0203dbc4(e, i, &x, &y);
            if (j > 0 && (e->f144 & 0x20000000)) {
                key = ((y << 8) | ((w & 3) << 4) | 1) | (x << 16);
            } else {
                key = (j | ((y << 8) | ((w & 3) << 4))) | (x << 16);
            }
            v = func_02041624(g->fa0->f3dc0, key);
            row[4 + j] = v;
            if (v == 0) ok1 = 0;
        }
        if (v != 0) {
            u8 *p = (u8 *)e + i * 0x44;
            *(u32 *)(p + 0x30) = v;
            *(u16 *)(p + 0x58) = 0xffff;
            p[0x5a] = 0xff;
        }
        i++;
    lnext:
        j++;
    lc:
        if (j < 4) goto lb;
        if (ok1 == 0) return;
        e->f144 = (e->f144 | 0x1000) & ~0x10000000;
    }
    if ((e->f144 & 1) == 0) return;
    if (func_0209171c() == 0 && (e->f144 & 0x18000000) == 0x18000000) {
        goto done;
    }
    ok2 = 1;
    k = 0;
    goto kc;
kb:
    r6 = flags;
    if (k != 0) r6 = r6 & ~0x20000;
    r8 = ((e->f144 & 0xc000000) == 0x4000000) ? 1 : 0;
    if (func_0209171c() != 0) r8 = 0;
again:
    res = func_0203e4e0(g, (u8 *)e + 0x30 + k * 0x44, (e->f144 & 0x800) ? 1 : 0, (k == 0) ? 0 : 1,
                        r6 | ((k == 0) ? 0x10000 : 0), (k == 0) ? e->f14c : 0, r8);
    if (r8 != 0) {
        r8 = 0;
        goto again;
    }
    if (k == 0 && (res & 1)) {
        e->f144 |= 0x100;
        e->f142 = e->f143;
    }
    if ((res & 2) == 0) ok2 = 0;
    k++;
kc:
    if ((s32)k < e->f140) goto kb;
    if (ok2 != 0) e->f144 |= 0x80;
done:
    e->f144 ^= 0x10000000;
}
