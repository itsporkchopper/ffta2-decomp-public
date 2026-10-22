#include "types.h"

extern u32 func_0201c454(u32 a);
extern u32 func_0201c0ec(void);
extern u32 func_0201c934(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_0201c47c(u32 a, u32 b);
extern void func_0201ccd0(void);

u32 func_0201caac(u32 a, u32 b, u32 c)
{
    u32 r = func_0201c454(a);
    if (r == 0) {
        u32 x;
        if (c == 0) {
            x = 0;
        } else {
            x = func_0201c0ec();
        }
        r = func_0201c934(a, (u32)func_0201ccd0, x, a, b);
        if (c != 0 && r != 0) {
            func_0201c47c(a, r);
        }
    }
    return r;
}
