#include "types.h"
extern u8 *func_020e89a0(void);
extern u16 *func_020cb7e0(u32 a);
extern s32 func_020d0bf8(u16 a);
extern u32 func_0201eb88(u32 a);
extern u64 func_02019f48(u32 a, u32 b);

#define ADD(o)                                   \
    if (p[(o) + 1] == 0) {                       \
        buf[n++] = p[o];                         \
    } else if (func_020d0bf8(p[(o) + 1]) != 0) { \
        buf[n++] = p[o];                         \
    }

void func_ov003_02133990(u32 idx)
{
    u16 *base = (u16 *)(func_020e89a0() + 0x2c);
    u16 *p;
    u16 buf[8];
    s32 n;
    base[idx] = 0;
    if (idx == 0) {
        return;
    }
    p = func_020cb7e0(idx);
    n = 0;
    ADD(0)
    ADD(2)
    ADD(4)
    ADD(6)
    ADD(8)
    ADD(10)
    ADD(12)
    ADD(14)
    base[idx] = buf[(u32)(func_02019f48(func_0201eb88(0), n) >> 32)];
}
