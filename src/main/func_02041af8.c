#include "types.h"

typedef struct {
    u8 f0;
    u8 pad[3];
    u8 *f4;
} E;

typedef struct {
    u32 pad[4];
    u8 f10;
    u8 pad1[3];
    E *f14;
    u32 f18;
    u8 *f1c;
    s32 f20;
} S;

extern void func_02041a68(S *s);
extern void func_02009650(u8 *src, void *dst, u32 n);
extern void func_02009594(void *p, u32 v, u32 n);
extern void *func_02030214(u32 n, u32 b);
extern void *func_02086094(s32 a, u32 n);
extern s32 func_020a1768(s32 a, u32 n);
extern void func_020835f8(s32 a, s32 b, u8 *c, u32 d);
extern s32 data_0211c110;

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
u8 *func_02041af8(S *s, u8 *p)
{
    u32 ten;
    s32 i;
    s32 j;
    E *base;
    u8 *c;
    E *e;
    u8 *it;
    u32 n;
    func_02041a68(s);
    func_02009650(p, &s->f10, 1);
    c = p + 1;
    s->f14 = func_02030214(s->f10 << 3, 0);
    func_02009594(s->f14, 0, s->f10 << 3);
    i = 0;
    ten = 10;
    goto icond;
ibody:
    {
        base = s->f14;
        e = (E *)((u8 *)base + (i << 3));
        func_02009650(c, e, 1);
        c++;
        {
            u8 *q = func_02030214(*((u8 *)base + (i << 3)) << 4, 0);
            e->f4 = q;
            func_02009594(q, 0, *((u8 *)base + (i << 3)) << 4);
        }
        j = 0;
        goto jcond;
    jbody:
        {
            it = e->f4 + j * 16;
            func_02009650(c, it, ten);
            func_02009650(c + 11, it + 10, 3);
            func_02009650(c + 15, it + 13, 3);
            c += 0x14;
            j++;
        }
    jcond:
        if (j < e->f0) goto jbody;
    }
    i++;
icond:
    if (i < s->f10) goto ibody;
    func_02009650(c, &s->f18, 4);
    c += 4;
    s->f1c = func_02086094(5, s->f18);
    func_02009650(c, s->f1c, s->f18);
    n = s->f18;
    if (data_0211c110 == 4) {
        s->f20 = func_020a1768(4, n);
        func_020835f8(0x13, s->f20, s->f1c, s->f18);
        s->f1c = 0;
    } else {
        s->f20 = func_020a1768(6, n);
        func_020835f8(0x21, s->f20, s->f1c, s->f18);
        s->f1c = 0;
    }
    return c + n;
}
