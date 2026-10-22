#include "types.h"

extern u32 func_0200aae4(u32 *a, u32 b);
extern u32 func_0200aaa8(u32 *a);
extern void func_0200aab0(u32 *a, u32 b, u32 c);
extern u32 func_0201c5dc(u32 a, u32 b, void *c, u32 *d, u32 e);
extern u32 func_0201c38c(u32 a, u32 b, u32 c, u32 d);
extern void func_02007b60(u32 a, u32 b);
extern void func_0201cd20(void);

u32 func_0201cd68(u32 *a, u32 b, u32 c, u32 d)
{
    u32 *p;
    u32 s;
    u32 e;
    u32 r;
    u32 n;
    if (func_0200aae4(a, b) != 0) {
        return 1;
    }
    n = func_0200aaa8(a);
    p = a + a[0x38 / 4] + b;
    s = p[0x3c / 4];
    if (b < n - 1) {
        e = p[0x40 / 4];
    } else {
        e = a[8 / 4];
    }
    e -= s;
    if (d == 0) {
        return 0;
    }
    r = func_0201c5dc(d, e + 0x20, (void *)func_0201cd20, a, b);
    if (r == 0) {
        return 0;
    }
    if (e != func_0201c38c(c, r, e, s)) {
        return 0;
    }
    func_02007b60(r, e);
    func_0200aab0(a, b, r);
    return 1;
}
