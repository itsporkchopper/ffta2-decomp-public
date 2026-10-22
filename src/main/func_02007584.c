#include "types.h"

extern struct { u8 pad[0x30]; u32 cb; } data_0211e9a4;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

u32 func_02007584(u32 cb)
{
    u32 s = func_02008b2c();
    u32 old = data_0211e9a4.cb;

    data_0211e9a4.cb = cb;
    func_02008b40(s);
    return old;
}
