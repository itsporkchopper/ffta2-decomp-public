#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, f14; u8 *f18; s32 f1c; u32 f20; u32 f24; } O;
extern s32 func_02020000(void);
extern void func_0201ffe8(u32 h);
extern void func_02009650(void *src, void *dst, u32 n);
extern void *func_021143f0(u32 a, u32 n);
extern void func_02009594(void *p, u32 v, u32 n);
extern u8 *func_02086094(u32 a, u32 n);
extern void func_02030454(void *p);
#pragma opt_strength_reduction off
s32 func_021026a4(O *o)
{
    u32 i;
    u32 j;
    u32 pos = 0;
    u32 k;
    E *e;
    u8 *d;
    u8 *s;
    if (o->f0 == 0) {
        return 1;
    }
    if (func_02020000() != 0) {
        k = 5;
        if (o->f24 & 1) {
            k = o->f20;
        }
        func_0201ffe8(o->f0);
        o->f0 = 0;
        func_02009650(o->f4, &o->f8, 4);
        pos += 4;
        o->fc = func_021143f0(4, o->f8 * 8);
        func_02009594(o->fc, 0, o->f8 * 8);
        i = 0;
        goto icond;
    ibody:
        e = &o->fc[i];
        func_02009650(o->f4 + pos, e, 4);
        pos += 4;
        if (e->n != 0) {
            e->p = func_021143f0(4, e->n * 16);
            j = 0;
            goto jcond;
        jbody:
            d = e->p + j * 16;
            s = o->f4 + pos;
            func_02009650(s, d, 10);
            func_02009650(s + 11, d + 10, 3);
            func_02009650(s + 15, d + 13, 3);
            pos += 20;
            j++;
        jcond:
            if (j < e->n) goto jbody;
        }
        i++;
    icond:
        if (i < o->f8) goto ibody;
        func_02009650(o->f4 + pos, &o->f10, 4);
        func_02009650(o->f4 + (pos + 4), &o->f14, 4);
        o->f18 = func_02086094(k, o->f14);
        func_02009650(o->f4 + (pos + 8), o->f18, o->f14);
        o->f1c = -1;
        func_02030454(o->f4);
        o->f4 = 0;
        return 1;
    }
    return pos;
}
