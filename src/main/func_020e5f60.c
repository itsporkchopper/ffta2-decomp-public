#include "types.h"

extern u32 func_020b1cfc(u32 a, u32 b, void *fn, void *s);
extern void func_020e21d8();
extern void func_020b278c(u32 h, u32 a, u32 b, u32 c, u32 d);

u32 func_020e5f60(u32 o)
{
    struct { u32 a; u32 o; u32 c; } s;
    u32 h;
    s.o = o;
    h = func_020b1cfc(0, 0x104, func_020e21d8, &s);
    func_020b278c(h, 0, 0, 0x100, 0xc0);
    return h;
}
