#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
extern u8 *data_ov004_0213e0c8[];
extern s32 _s32_div_f(s32 a, s32 b);
extern u16 func_020a4e88(u32 a);
extern void func_ov004_02135a80(u16 *a, u16 *b, u16 *c, s32 d, s32 e);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020a42d0(u32 a, void *b, u32 c, s32 flag);

typedef struct {
    u32 a;
    u32 b;
    u16 c, d, e, f, g, h, i, j, k;
    u8 l, m, n, o;
} S135;

void func_ov004_02135b34(u8 *self)
{
    u16 v2, v1, v0;
    S135 s;
    s32 r4, r5, r6, r8;
    u8 *g;
    s32 idx;

    g = data_ov004_0213e0c8[2];
    if (*(u32 *)(g + 0x50) == 0) return;
    r6 = *(s32 *)(g + 0x60);
    r4 = _s32_div_f((s32)((u32)r6 * 0xd1), *(s32 *)(g + 0x64));
    if (r4 == 0) return;
    g = data_ov004_0213e0c8[2];
    if (r4 > 0xd1) r4 = 0xd1;
    idx = *(s8 *)(g + 0x96d);
    r5 = *(s32 *)(g + 0x9a4);
    if (idx == 0) {
        r8 = *(s32 *)(g + 0xf0);
    } else {
        s32 p = *(s32 *)(g + (idx - 1) * 4 + 0xf0);
        s32 q = *(s32 *)(g + idx * 4 + 0xf0);
        r6 = (s32)((u32)r6 - (u32)p);
        r8 = (s32)((u32)q - (u32)p);
    }
    v0 = func_020a4e88(0x20);
    v1 = func_020a4e88(0x21);
    func_ov004_02135a80(&v0, &v1, &v2, _s32_div_f((s32)((u32)r6 << 8), r8), 2);
    r6 = _s32_div_f((s32)((u32)r6 * 5), r8);
    if (r6 > 5) r6 = 5;
    func_02009594(&s, 0, 0x20);
    {
        u16 one;
        s32 m;
        s32 t1;
        s32 t2;
        s32 t3;
        u16 e;
        u16 f;
        u16 k;
        s32 d;
        t1 = 10;
        m = 0x1f;
        e = r4 + 1;
        s.g = t1;
        f = (u32)r6 * 2 + 4;
        s.m = m;
        d = 0xb5u - (u32)r6;
        t2 = 5;
        t3 = 0;
        s.h = t2;
        one = 1;
        s.n = m;
        s.e = e;
        k = v2;
        s.i = one;
        s.j = one;
        s.f = f;
        s.c = r5;
        s.d = d;
        s.b = t3;
        s.l = one;
        s.k = k;
    }
    func_020a42d0(*(u32 *)(data_ov004_0213e0c8[2] + 0x50), &s, *(u32 *)(self + 0x44), 1);
}
