#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct S {
    u32 f0; u32 f4; u32 f8; u32 fc; u16 h10; u16 h12; u32 f14; u32 f18; u32 f1c;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 rest : 25;
} S;
typedef struct T2 { u32 w[4]; } T2;

extern void func_02084e74(u16 a, T2 *o);
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_02054da8(S *s, T2 *t);
extern void func_0205370c(void);
extern u32 func_0205355c(u32 h);
extern void func_0205373c(u32 h);
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *a, u8 *b);
extern void func_020ca4ac(void);
extern void func_0201e80c(T *t, u32 *h, u32 f);

void func_0201e698(T *t, u32 a, u32 b, u32 c, s32 d, u32 e, u32 f)
{
    T2 t2;
    S s;
    u32 h;
    u8 b1;
    u8 b0;
    u32 q;
    u32 w;
    if (d > 0) {
        t->f0c(d);
    }
    func_02084e74(a, &t2);
    func_02009594(&s, 0, 0x24);
    s.b3 = 1;
    s.b0 = 0;
    s.b1 = 0;
    s.b6 = c;
    s.f14 = 0;
    s.f18 = 0;
    s.f4 = 0;
    q = f & 1;
    if (q) {
        s.b3 = 0;
        s.b5 = 1;
    }
    s.f1c = 1;
    if (e != 0) s.f18 = e;
    s.f0 = 1;
    s.f8 = 1;
    s.h10 = 0x7fff;
    s.h12 = b;
    h = func_02054da8(&s, &t2);
    func_0205370c();
    if (q == 0) {
        for (;;) {
            if (func_0205355c(h) == 2) break;
            t->f0c(1);
        }
        for (;;) {
            u32 r10 = func_0201ead8();
            u32 r9 = func_020ca450();
            if (func_020ca3f8(&b1, &b0) != 0 && (r9 & 2)) {
                r10 = 1;
                func_020ca4ac();
            }
            if ((r10 & 3) != 0) break;
            t->f0c(1);
        }
        func_0205373c(h);
    }
    func_0201e80c(t, &h, 1);
}
