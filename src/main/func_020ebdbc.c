#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const char data_0211e2f0[];
extern void func_02006be8(char *, const char *, s32);
extern void *func_02049018(char *, u32 *, T *);
extern void func_0201ff60(void *, u32, u32);
extern s32 func_02020000(void *);
extern void func_0201ffe8(void *);
u32 func_020ebdbc(s32 a, u32 (*f)(u32), T *t)
{
    u32 sz;
    char buf[0x104];
    void *h;
    u32 r;
    func_02006be8(buf, data_0211e2f0, a);
    h = func_02049018(buf, &sz, t);
    if (h == 0) return 0;
    r = f(sz);
    func_0201ff60(h, r, sz);
    do {
        t->f0c(1);
    } while (func_02020000(h) == 0);
    t->f0c(1);
    func_0201ffe8(h);
    return r;
}
