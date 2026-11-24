#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3, f4, f5, f6, f7;
    u16 f8, fa, fc, fe;
} S;

typedef struct {
    u8 p0[5];
    u8 f5, f6, f7, p8[2];
    u16 fa, fc;
    u8 fe, ff;
    u16 f10, f12;
    u8 p14[7];
    u8 f1b, f1c, f1d, f1e, f1f, f20, f21, f22, f23, f24, f25;
} U;

typedef struct {
    u8 p0[0x10];
    u16 f10;
    u8 f12;
    u8 p13;
    u16 f14, f16;
} T;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern T *UnitTemplate_GetData(void);
extern u32 Unit_GetDataProperty(U *u, u32 n);
extern u32 Unit_GetProperty(U *u, u32 n);
extern s32 func_020b9054(U *u);
extern u16 func_020b92f4(U *u);
extern void func_020b92c4(U *u, S *s);

static inline BOOL tst(U *u)
{
    return (Unit_GetProperty(u, 8) & 0x40) != 0;
}

U *func_020b9360(U *u, S *s)
{
    T *t;
    u32 fl;
    s32 i;

    if (u == 0 || s == 0) return 0;

    fl = s->fe & 0x8000;
    if (fl == 0) {
        if (s->fe & 0x40) {
            MI_CpuFill8(u, 0, 0x14);
        } else {
            MI_CpuFill8(u, 0, 0x11c);
        }
    }
    s->fe &= ~0x8000;
    u->f5 = s->f0;
    u->fa = s->fe;
    if (u->f5 != 0) {
        t = UnitTemplate_GetData();
        u->f6 = t->f12;
        if (s->f1 != 0) u->f6 = s->f1;
        u->fc = t->f10 | 0x8000;
        u->f10 = Unit_GetDataProperty(u, 0x4d);
        u->f12 = Unit_GetDataProperty(u, 0x4e);
        if (t->f14 != 0) u->f10 = t->f14;
        if (t->f16 != 0) u->f12 = t->f16;
    } else {
        u->f6 = s->f1;
        u->fc = func_020b92f4(u);
        u->f10 = Unit_GetDataProperty(u, 0x4d);
        u->f12 = Unit_GetDataProperty(u, 0x4e);
    }
    if (s->f8 != 0) u->fc = s->f8 | 0x8000;
    if (s->fa != 0) u->f10 = s->fa;
    if (s->fc != 0) u->f12 = s->fc;
    if (Unit_GetDataProperty(u, 0x8d) != 0) u->fa |= 0x80;
    u->fe = Unit_GetDataProperty(u, 0x7a);
    u->ff = s->f2;
    if (tst(u)) return u;
    u->f7 = Unit_GetDataProperty(u, 0x5a);
    if (fl == 0) u->f1c = 0x32;
    i = 0;
    goto cond;
body:
    if (func_020b9054(u) == 0) goto done;
    i++;
cond:
    if (i < s->f3) goto body;
done:
    func_020b92c4(u, s);
    u->f1d = 1;
    u->f1e = Unit_GetDataProperty(u, 0x6d);
    u->f1f = Unit_GetDataProperty(u, 0x6e);
    u->f20 = Unit_GetDataProperty(u, 0x6f);
    u->f21 = Unit_GetDataProperty(u, 0x70);
    u->f22 = Unit_GetDataProperty(u, 0x71);
    u->f23 = Unit_GetDataProperty(u, 0x72);
    u->f24 = Unit_GetDataProperty(u, 0x73);
    u->f25 = Unit_GetDataProperty(u, 0x74);
    return u;
}
