#include "types.h"

extern struct { u32 pad0; u32 n; } data_0211e9a4;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

u32 func_020075f0(void)
{
    u32 s = func_02008b2c();
    u32 old = 0;
    u32 n;

    n = data_0211e9a4.n;
    if (n != 0) {
        data_0211e9a4.n = n - 1;
        old = n;
    }
    func_02008b40(s);
    return old;
}
