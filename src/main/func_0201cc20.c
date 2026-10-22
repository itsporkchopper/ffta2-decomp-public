#include "types.h"

extern u32 func_02008b2c(void);
extern void func_02008b40(u32 a);
extern u32 func_0201c0d4(u32 a);
extern u32 func_0201c454(u32 a);
extern void func_0201c47c(u32 a, u32 b);

#pragma opt_lifetimes off
void func_0201cc20(u32 a, u32 b, u32 c)
{
    u32 r4;
    u32 r5;
    if (b == 0) {
        return;
    }
    r5 = func_02008b2c();
    r4 = func_0201c0d4(b);
    if (a == func_0201c454(c)) {
        func_0201c47c(c, 0);
    }
    func_0201c0d4(r4);
    func_02008b40(r5);
}
