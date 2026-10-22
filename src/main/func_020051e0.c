#include "types.h"

extern void func_0200280c(u32, u32, u32, u32, u32, u32, u32 *);
extern void func_02004bac(u32 *);

void func_020051e0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, u32 *buf)
{
    u32 local[16];
    if (buf == 0) {
        buf = local;
    }
    func_0200280c(a, b, c, d, e, f, buf);
    if (g != 0) {
        *(vu32 *)0x4000440 = 0;
        func_02004bac(buf);
    }
}
