#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct O {
    u8 pad0[8];
    u32 lo : 22;
    u32 b22 : 1;
} O;
typedef struct G {
    u8 pad0[0x100]; s16 h100; s16 h102; s16 h104;
    u8 pad1[0x168 - 0x106]; u8 *f168;
    u8 pad2[0x837c - 0x16c]; s16 h837c;
    u8 pad3[0x8393 - 0x837e]; s8 b8393;
} G;

extern G *data_ov003_0213f0a0;
extern void func_ov003_021337b4(void);
extern void func_ov003_02138524(void);
extern void func_ov003_0213366c(s32);
extern s32 func_020cad30(s32);
extern O *func_020b1888(void *, s32);
extern void *func_020850f8(u32, s32, void *);
extern void func_020b02dc(O *, void *, s32);
extern O *func_0204b328(void *);

void func_ov003_0213861c(void)
{
    O *a;
    G *g;
    void *r7;
    s32 sp0;
    s32 v;
    O *c;
    O *b;
    s32 id;

    if (data_ov003_0213f0a0->h837c == -1) {
        if (data_ov003_0213f0a0->h100 != 0) {
            data_ov003_0213f0a0->h104 = data_ov003_0213f0a0->h100 - 1;
        }
    }
    if (data_ov003_0213f0a0->h104 == data_ov003_0213f0a0->h100) return;
    data_ov003_0213f0a0->h104 = data_ov003_0213f0a0->h100;
    func_ov003_021337b4();
    if (data_ov003_0213f0a0->h100 != 0) {
        func_ov003_02138524();
    }
    g = data_ov003_0213f0a0;
    if (g->h100 != 0) {
        if (func_020cad30(g->h100) == 0) return;
        g = data_ov003_0213f0a0;
        id = g->h100;
        sp0 = 0;
        v = id + 0x7d00;
        a = func_020b1888(g->f168 + 0x24, 4);
        b = func_020b1888(data_ov003_0213f0a0->f168 + 0x24, 5);
        c = func_020b1888(data_ov003_0213f0a0->f168 + 0x24, 6);
        r7 = func_020850f8((u16)v, 0, &sp0);
        func_020b02dc(a, r7, sp0);
        a->b22 = 1;
        a = func_0204b328(r7);
        b->b22 = (a != 0);
        if (a != 0) {
            func_020b02dc(b, a, sp0);
        } else {
            func_020b02dc(b, 0, 0);
        }
        if (a != 0) {
            a = func_0204b328(a);
            c->b22 = (a != 0);
            if (a != 0) {
                func_020b02dc(c, a, sp0);
            } else {
                func_020b02dc(c, 0, 0);
            }
        } else {
            func_020b02dc(c, 0, 0);
            c->b22 = 0;
        }
        data_ov003_0213f0a0->b8393 = 1;
        func_ov003_0213366c(1);
        return;
    }
    if (g->b8393 == 0) return;
    data_ov003_0213f0a0->b8393 = 0;
    func_ov003_0213366c(0);
}
