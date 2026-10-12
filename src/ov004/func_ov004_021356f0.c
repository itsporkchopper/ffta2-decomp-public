#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} U;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u16 e;
    u16 f;
    u32 pad;
    u32 g;
    u32 h;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
} T;

extern void func_02084e74(u16 a, U *u);
extern void func_02009594(void *p, s32 v, s32 n);
extern u32 func_02054da8(T *t, U *u);
extern void func_02054f48(u32 h, s32 v);
extern void func_0205370c(u32 h);
extern void func_0201e80c(void *self, u32 *h, s32 v);

void func_ov004_021356f0(void *self, s32 id, s32 c)
{
    U u;
    T t;
    u32 h;
    s32 one = 1;
    s32 zero = 0;

    func_02084e74((u16)id, &u);
    func_02009594(&t, 0, 0x24);
    t.f3 = 1;
    t.e = 0x7fff;
    t.f = 0x7fff;
    if (c != -999) t.f = c;
    t.f0 = 0;
    t.f1 = 0;
    t.f3 = 0;
    t.f5 = 1;
    t.a = one;
    t.b = zero;
    t.c = zero;
    t.d = zero;
    t.g = zero;
    t.h = one;
    t.a = 1;
    t.d = 2;
    t.c = 1;
    h = func_02054da8(&t, &u);
    func_02054f48(h, 0);
    func_0205370c(h);
    func_0201e80c(self, &h, 1);
}
