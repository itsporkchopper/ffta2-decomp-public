#include "types.h"

extern BOOL func_0203cbb4(void *c, u32 a, u32 b, s32 i, s32 j);
extern void func_0203d78c(void *c, s32 v);
extern void func_0203ce04(void *c, u32 a, u32 b, u32 c3, u32 d);

typedef struct {
    u8 pad[0x5fa0];
    void *fa0;
} G;

typedef struct {
    u8 pad[0x10];
    s32 f10[8];
    u8 pad2[0x140 - 0x30];
    s16 f140;
    u8 pad3[2];
    u32 f144;
} E;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 func_0203dde0(G *g, u8 *e, u32 x, u32 a, u32 b, u32 c, u32 d)
{
    u32 i, j, k;
    u32 all = 1;
    u32 n;
    u8 *row;
    u8 *p;
    s32 v;

    k = 0;
    goto l1;
b1:
    if (func_0203cbb4(g->fa0, a, b, 0, k)) {
        if (a != *(u16 *)(e + k * 0x44 + 0x5c)) {
            all = 0;
        }
    }
    k++;
l1:
    if (k < 4) goto b1;
    if (all != 0) return 1;
    i = 0;
    if ((((E *)e)->f144 & 0x20000000) == 0) {
        goto o2;
    b2o:
        j = 0;
        row = e + i * 0x10;
        goto i2;
    b2i:
        if (func_0203cbb4(g->fa0, a, b, i, j)) {
            v = *(s32 *)(row + j * 4 + 0x10);
            if (v != -1) {
                if (v == 0) {
                    ((E *)e)->f144 &= ~0x1000;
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
        row = e + i * 0x10;
        goto i3;
    b3i:
        if (func_0203cbb4(g->fa0, a, b, i, j)) {
            v = *(s32 *)(row + j * 4 + 0x10);
            if (v != -1) {
                func_0203d78c(g->fa0, v);
            }
            *(s32 *)(row + j * 4 + 0x10) = 0;
        }
        j++;
    i3:
        if (j < 4) goto b3i;
        i++;
    o3:
        if (i < 2) goto b3o;
    } else {
        k = 0;
        goto o4;
    b4:
        v = *(s32 *)(e + k * 0x10 + x * 4 + 0x10);
        if (v != -1) {
            func_0203d78c(g->fa0, v);
        }
        *(s32 *)(e + k * 0x10 + x * 4 + 0x10) = 0;
        k++;
    o4:
        if (k < 2) goto b4;
    }
    n = 0;
    if ((((E *)e)->f144 & 0x20000000) == 0) {
        i = 0;
        goto o5;
    b5:
        if (func_0203cbb4(g->fa0, a, b, 0, i)) {
            p = e + i * 0x44;
            *(u16 *)(p + 0x58) = 0xffff;
            p[0x5a] = 0xff;
            p[0x5b] = 0;
            *(u16 *)(p + 0x5c) = a;
            *(u16 *)(p + 0x5e) = b;
            p[0x60] = 0;
            *(u16 *)(p + 0x62) = 0;
            *(u16 *)(p + 0x64) = 0;
            ((E *)e)->f144 |= 0x10000;
            n = i + 1;
        }
        i++;
    o5:
        if (i < 4) goto b5;
    } else {
        p = e + x * 0x44;
        *(u16 *)(p + 0x58) = 0xffff;
        p[0x5a] = 0xff;
        p[0x5b] = n;
        *(u16 *)(p + 0x5c) = a;
        *(u16 *)(p + 0x5e) = b;
        p[0x60] = n;
        *(u16 *)(p + 0x62) = n;
        *(u16 *)(p + 0x64) = n;
        n = x + 1;
        ((E *)e)->f144 |= 0x10000;
    }
    if (((E *)e)->f140 < (s32)n) {
        ((E *)e)->f140 = (u8)n;
    }
    func_0203ce04(g->fa0, a, b, c, d);
    return 1;
}
