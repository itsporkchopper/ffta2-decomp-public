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

s32 func_02038fbc(s32 dt)
{
    s32 i;
    s32 r = 0;
    G *g;
    if (data_021289dc->flag2) {
        data_021289dc->f1de -= dt >> 12;
        if (data_021289dc->f1de == 0) {
            for (i = 0; i < 16; i++) {
                if (data_02128f30->a[i]) func_02039fb0(data_02128f30->a[i], (s16)data_021289dc->f1f8);
            }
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
            for (i = 0; i < 16; i++) {
                if (data_02128f30->a[i]) func_02039ef8(data_02128f30->a[i], (s16)data_021289dc->f1f8);
            }
            data_021289dc->flag3 = 0;
        } else {
            data_021289dc->f1e0 = data_021289dc->f1de << 12;
            g = data_021289dc;
            g->f1e0 = _s32_div_f(g->f1e0, g->f1dc);
        }
    }
    func_0202fdec(dt);
    data_02128f30->f44 = (data_02128f30->f44 + dt) & 0x7fffffff;
    for (i = 0; i < 16; i++) {
        if (data_02128f30->a[i] != 0) {
            if (func_02039838(data_02128f30->a[i], dt) != 0) {
                r = 1;
            } else {
                func_0203965c(data_02128f30->a[i]);
                func_02030454(data_02128f30->a[i]);
                r = 1;
                data_02128f30->a[i] = 0;
            }
        }
    }
    data_02128f30->f40 = data_02128f30->f44 >> 12;
    if (data_02128b80->f4 != 0) r = 1;
    return r != 0;
}
