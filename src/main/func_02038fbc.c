#include "types.h"

typedef struct {
    u8 pad0[0x1dc];
    u16 f1dc;
    u16 f1de;
    s32 f1e0;
    u8 pad1[0x8];
    u8 f1ec_0 : 2;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 pad2[3];
    s32 f1f0;
    s32 f1f4;
    s32 f1f8;
} G;
typedef struct { void *a[16]; s32 f40; s32 f44; } H;
extern G *data_021289dc;
extern H *data_02128f30;
extern struct { u32 f0; u32 f4; } *data_02128b80;
extern void func_02039fb0(void *, s32);
extern void func_02039ef8(void *, s32);
extern s32 _s32_div_f(s32, s32);
extern void func_0202fdec(s32);
extern s32 func_02039838(void *, s32);
extern void func_0203965c(void *);
extern void func_02030454(void *);

#pragma opt_lifetimes off
s32 func_02038fbc(s32 dt)
{
    u32 z = 0;
    H **pp = &data_02128f30;
    s32 i;
    G *g;
    s32 r = 0;
    s32 one2 = 1;
    s32 one = 1;
    if (data_021289dc->flag2) {
        data_021289dc->f1de -= dt >> 12;
        if (data_021289dc->f1de == 0) {
            i = 0;
            goto c1;
b1:
            if ((*pp)->a[i]) func_02039fb0((*pp)->a[i], (s16)data_021289dc->f1f8);
            i++;
c1:
            if (i < 16) goto b1;
            data_021289dc->flag2 = 0;
        } else {
            data_021289dc->f1e0 = data_021289dc->f1de << 12;
            g = data_021289dc;
            g->f1e0 = _s32_div_f(g->f1e0, g->f1dc);
        }
    }
    if (data_021289dc->flag3) {
        data_021289dc->f1de -= dt >> 12;
        if (data_021289dc->f1de == 0) {
            i = 0;
            goto c2;
b2:
            if ((*pp)->a[i]) func_02039ef8((*pp)->a[i], (s16)data_021289dc->f1f8);
            i++;
c2:
            if (i < 16) goto b2;
            data_021289dc->flag3 = 0;
        } else {
            data_021289dc->f1e0 = data_021289dc->f1de << 12;
            g = data_021289dc;
            g->f1e0 = _s32_div_f(g->f1e0, g->f1dc);
        }
    }
    func_0202fdec(dt);
    (*pp)->f44 = ((*pp)->f44 + dt) & 0x7fffffff;
    i = 0;
    goto c3;
b3:
    if ((*pp)->a[i] != 0) {
        if (func_02039838((*pp)->a[i], dt) != 0) {
            r = one;
        } else {
            func_0203965c((*pp)->a[i]);
            func_02030454((*pp)->a[i]);
            r = one2;
            (*pp)->a[i] = (void *)z;
        }
    }
    i++;
c3:
    if (i < 16) goto b3;
    (*pp)->f40 = (*pp)->f44 >> 12;
    if (data_02128b80->f4 != 0) r = 1;
    return r != 0;
}
