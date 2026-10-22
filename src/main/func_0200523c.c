#include "types.h"

extern void func_02002958(u32, u32, u32, u32, u32, u32, u32, u32 *);
extern void func_02004bac(u32 *);

void func_0200523c(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, s32 h, u32 *buf)
{
    u32 local[16];
    if (buf == 0) {
        buf = local;
    }
    func_02002958(a, b, c, d, e, f, g, buf);
    if (h != 0) {
        *(vu32 *)0x4000440 = 0;
        func_02004bac(buf);
    }
}
