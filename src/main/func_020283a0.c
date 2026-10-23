#include "types.h"

typedef struct V { s32 x, y, z, w; } V;
typedef struct M { s32 m[16]; } M;
extern s16 data_02114774[];
extern void func_ov000_01ffe980(void *a, void *b);
extern void func_ov000_01ffe7a4(void *a, void *b, void *c);
extern s32 func_ov000_01ffeff4(void *a, void *b);
extern void func_ov000_01ffe444(void *a, s32 b);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);

void func_020283a0(u8 *a, void *b, void *c, V *d, V *out)
{
    V v50;
    V v40;
    M m;
    s32 r;
    s32 x;
    s32 y;
    u32 idx;
    v40 = *d;
    func_ov000_01ffe980(&v40, c);
    v50.x = 0;
    v50.z = 0;
    v50.y = 0x1000;
    func_ov000_01ffe7a4(&m, &v40, &v50);
    r = func_ov000_01ffeff4(a, b);
    func_ov000_01ffe444(&v40, r);
    func_ov000_01ffe94c(&v40, c);
    *(V *)&m.m[12] = v40;
    func_ov000_01ffd224(&m);
    x = func_ov000_01ffeff4(a + 0x10, b);
    y = func_ov000_01ffeff4(a + 0x20, b);
    v50.x = 0;
    idx = ((u16)y >> 4) * 2;
    v50.y = (x * data_02114774[idx]) >> 12;
    v50.z = (x * data_02114774[idx + 1]) >> 12;
    func_ov000_01ffd29c(&v50, &v50);
    *out = v50;
}
