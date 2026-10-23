#include "types.h"

extern BOOL func_0203cbb4(void *c, u32 a, u32 b, s32 i, s32 j);
extern void func_0203d78c(void *c, s32 v);
extern void func_0203ce04(void *c, u32 a, u32 b, u32 c3, u32 d);

typedef struct {
    u8 pad[0x5fa0];
    void *fa0;
} G;

typedef struct {
    u8 b[0x44];
} Slot;

typedef struct {
    u8 pad[0x10];
    s32 tab[2][4];
    u8 pad2[0x140 - 0x30];
    s16 f140;
    u8 pad3[2];
    u32 f144;
} E;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

#pragma opt_loop_invariants off
u32 func_0203dde0(G *g, E *e, u32 x, u16 a, u16 b, u32 c, u32 d)
{
    u32 all;
    u32 j;
    Slot *s;
    s32 v;
    u32 i;

    all = 1;
    i = 0;
    goto l1;
b1:
    if (func_0203cbb4(g->fa0, a, b, 0, i)) {
        if (a != *(u16 *)((u8 *)&((Slot *)e)[i] + 0x5c)) {
            all = 0;
        }
    }
    i++;
l1:
    if (i < 4) goto b1;
    if (all != 0) return 1;
    i = 0;
    if ((e->f144 & 0x20000000) == 0) {
        goto o2;
    b2o:
        j = 0;
        goto i2;
    b2i:
        if (func_0203cbb4(g->fa0, a, b, i, j)) {
            v = e->tab[i][j];
            if (v != -1) {
                if (v == 0) {
                    e->f144 &= ~0x1000;
                    return 0;
                }
            }
        }
        j++;
    i2:
        if (j < 4) goto b2i;
        i++;
    o2:
        if (i < 2) goto b2o;
        i = 0;
        goto o3;
    b3o:
        j = 0;
        goto i3;
    b3i:
        if (func_0203cbb4(g->fa0, a, b, i, j)) {
            v = e->tab[i][j];
            if (v != -1) {
                func_0203d78c(g->fa0, v);
            }
            e->tab[i][j] = 0;
        }
        j++;
    i3:
        if (j < 4) goto b3i;
        i++;
    o3:
        if (i < 2) goto b3o;
    } else {
        i = 0;
        goto o4;
    b4:
        v = e->tab[i][x];
        if (v != -1) {
            func_0203d78c(g->fa0, v);
        }
        e->tab[i][x] = 0;
        i++;
    o4:
        if (i < 2) goto b4;
    }
    all = 0;
    if ((e->f144 & 0x20000000) == 0) {
        i = 0;
        goto o5;
    b5:
        if (func_0203cbb4(g->fa0, a, b, 0, i)) {
            s = &((Slot *)e)[i];
            *(u16 *)(s->b + 0x58) = 0xffff;
            s->b[0x5a] = 0xff;
            s->b[0x5b] = 0;
            *(u16 *)(s->b + 0x5c) = a;
            *(u16 *)(s->b + 0x5e) = b;
            s->b[0x60] = 0;
            *(u16 *)(s->b + 0x62) = 0;
            *(u16 *)(s->b + 0x64) = 0;
            e->f144 |= 0x10000;
            all = i + 1;
        }
        i++;
    o5:
        if (i < 4) goto b5;
    } else {
        s = &((Slot *)e)[x];
        s->b[0x5a] = 0xff;
        *(u16 *)(s->b + 0x58) = 0xffff;
        s->b[0x5b] = all;
        s->b[0x60] = all;
        *(u16 *)(s->b + 0x5c) = a;
        *(u16 *)(s->b + 0x5e) = b;
        *(u16 *)(s->b + 0x62) = all;
        *(u16 *)(s->b + 0x64) = all;
        all = x + 1;
        e->f144 |= 0x10000;
    }
    if (e->f140 < (s32)all) {
        e->f140 = (u8)all;
    }
    func_0203ce04(g->fa0, a, b, c, d);
    return 1;
}
