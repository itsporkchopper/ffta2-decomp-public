#include "types.h"

extern void func_02001db8(u32, u32, u32, u32 *);
extern void func_02004bc8(u32 *);

void func_020052a0(u32 a, u32 b, u32 c, s32 d, u32 *buf)
{
    u32 local[12];
    if (buf == 0) {
        buf = local;
    }
    func_02001db8(a, b, c, buf);
    if (d != 0) {
        *(vu32 *)0x4000440 = 2;
        func_02004bc8(buf);
    }
}
