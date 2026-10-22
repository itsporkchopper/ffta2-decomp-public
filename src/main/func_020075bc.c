#include "types.h"

extern struct { u32 pad0; u32 n; } data_0211e9a4;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

u32 func_020075bc(void)
{
    u32 s = func_02008b2c();
    u32 old;
    u32 n;

    n = data_0211e9a4.n;
    if (n < 0xffffffff) {
        old = n;
        data_0211e9a4.n = n + 1;
    }
    func_02008b40(s);
    return old;
}
