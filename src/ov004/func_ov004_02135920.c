#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020a42d0(u32 a, void *b, u32 c, s32 flag);

typedef struct {
    u32 a;
    u32 b;
    u16 c, d, e, f, g, h, i, j, k;
    u8 l, m, n, o;
} S;

void func_ov004_02135920(u8 *self, s32 x, s32 y, u32 p, s32 n)
{
    S s;
    u32 r4;
    if (*(u32 *)(data_ov004_0213e0c8.q + 0x4c) == 0) return;
    r4 = *(u32 *)(self + 0x44);
    func_02009594(&s, 0, 0x20);
    s.g = (u32)n * 0x18;
    s.m = 0x1f;
    s.b = p;
    s.n = 0x1f;
    s.k = 0x7fff;
    s.l = 1;
    s.h = 0x20;
    s.i = 0x18;
    s.j = 0x18;
    s.e = 0x18;
    s.c = x;
    s.f = 0x18;
    s.d = y;
    func_020a42d0(*(u32 *)(data_ov004_0213e0c8.q + 0x4c), &s, r4, 1);
}
