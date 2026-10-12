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
} T;

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

extern void func_02084e74(u16 a, U *u);
extern void func_02009594(void *p, s32 v, s32 n);
extern u32 func_02054da8(T *t, U *u);
extern void func_02054f48(u32 h, s32 v);
extern void func_0205370c(u32 h);
extern s32 func_0205355c(u32 h);
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *a, u8 *b);
extern void func_0201e80c(void *self, u32 *h, s32 v);

void func_ov004_021355c8(C *self, s32 id)
{
    U u;
    T t;
    u32 h;
    u8 bytes[2];
    u32 r;

    s32 one = 1;
    s32 zero = 0;
    s32 two = 2;
    func_02084e74((u16)id, &u);
    func_02009594(&t, 0, 0x24);
    t.f3 = 1;
    t.f0 = 0;
    t.f1 = 0;
    t.d = two;
    t.g = zero;
    t.h = one;
    t.e = 0x7fff;
    t.f = 0x7fff;
    t.b = zero;
    t.a = one;
    t.c = one;
    h = func_02054da8(&t, &u);
    func_02054f48(h, zero);
    func_0205370c(h);
    {
        
        for (;;) {
            if (func_0205355c(h) == 2) break;
            self->cb(one);
        }
    }
    self->cb(0x1e);
    {
        s32 y = 1;
        s32 z = y;
        for (;;) {
            r = func_0201ead8();
            if (func_020ca450() & 2) {
                if (func_020ca3f8(&bytes[1], &bytes[0])) r = y;
            }
            if (r & 3) break;
            self->cb(z);
        }
    }
    func_0201e80c(self, &h, 0);
}
