#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u8 pad4[4];
    u8 b8, b9, ba, bb;
} E;

typedef struct {
    u8 pad0[0x14];
    u8 b14[0x15];
    u8 pad29[0x74 - 0x29];
    u8 tab[8][5];
    u8 pad9c[0x9c - 0x74 - 40];
    u8 f9c;
} G;

extern u8 data_021318a4;
extern u8 data_021318a5;
extern G *func_020e89a0(void);
extern u8 func_020e88e8(s32);
extern u32 func_020d3a5c(void);
extern E *func_020cb7a8(s32);
extern s32 func_020cad30(s32);
extern void func_ov003_02133e80(E *, s32);

void func_ov003_02133ecc(void)
{
    s32 fl;
    s32 k;
    E *e;
    u32 n;
    s32 j;
    G *g;
    s32 i;

    g = func_020e89a0();
    g->f9c &= ~2;
    g->f9c &= ~4;
    g->f9c &= ~8;
    g->f9c &= ~0x10;
    g->f9c &= ~0x20;
    data_021318a5 = 0;
    data_021318a4 = 0;
    i = 0;
    goto c1;
b1:
    g->b14[i] = func_020e88e8(i);
    i++;
c1:
    if (i < 0x15) goto b1;
    i = 0;
    goto c2;
b2:
    j = 0;
    goto c3;
b3:
    g->tab[i][j] = 0;
    j++;
c3:
    if (j < 5) goto b3;
    i++;
c2:
    if (i < 8) goto b2;
    n = func_020d3a5c();
    i = 0;
    goto c4;
b4:
    fl = 0;
    e = func_020cb7a8(i);
    if (e->b0 != 0) {
        if (e->h2 != 0) {
            if (n >= e->h2) fl = 1;
        }
        if (e->b1 != 0) {
            if (func_020cad30(e->b1) != 0) fl |= 1;
        }
    }
    if (fl != 0) {
        func_ov003_02133e80(e, i);
        k = 0;
        if (e->b8 != 0) {
            if (func_020cad30(e->b8) != 0) {
                k = 1;
                g->tab[i][0] = e->b8;
            }
        }
        if (e->b9 != 0) {
            if (func_020cad30(e->b9) != 0) {
                g->tab[i][k] = e->b9;
                k++;
            }
        }
        if (e->ba != 0) {
            if (func_020cad30(e->ba) != 0) {
                g->tab[i][k] = e->ba;
                k++;
            }
        }
        if (e->bb != 0) {
            if (func_020cad30(e->bb) != 0) {
                g->tab[i][k] = e->bb;
            }
        }
    }
    i++;
c4:
    if (i < 8) goto b4;
}
