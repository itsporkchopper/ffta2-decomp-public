#include "types.h"

typedef struct {
    u32 w0, w1, w2, w3;
    u16 h4, h5;
    u8 b6, b7;
    u16 pad;
    u32 w6, w7;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} C;

typedef struct { u32 pad[3]; void (*fn)(int); } O;
extern void func_02084e74(u32, void *);
extern void func_02009594(void *, int, int);
extern int func_02054da8(C *, void *);
extern void func_0205370c(int);
extern int func_0205355c(int);
extern int func_02053a58(int);
extern int func_02053d0c(int);
extern void func_0201e80c(O *, int *, int);

int func_ov004_02138ad0(O *o, u32 id, u32 val)
{
    int h;
    u8 buf[16];
    C c;
    int r;
    int one = 1;
    func_02084e74((u16)id, buf);
    func_02009594(&c, 0, 0x24);
    c.h4 = 0x8000 - one;
    c.f3 = 1;
    c.f0 = 0;
    c.f1 = 0;
    c.f4 = 1;
    c.f6 = 0;
    c.h5 = val;
    c.w3 = 0;
    c.w7 = one;
    c.w1 = 0;
    c.w0 = one;
    c.w6 = 0;
    c.w2 = one;
    h = func_02054da8(&c, buf);
    func_0205370c(h);
    for (;;) {
        if (func_0205355c(h) == 7) break;
        o->fn(1);
    }
    r = func_02053a58(h);
    r = (r != func_02053d0c(h)) ? 1 : 0;
    func_0201e80c(o, &h, 1);
    return r;
}
