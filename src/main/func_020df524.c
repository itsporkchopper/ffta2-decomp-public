#include "types.h"

extern const u16 data_0211b0d0[];
extern s32 func_020b1888(void *p, s32 n);
extern s32 func_ov000_01ffcf68(void);
extern void func_020e6550(s32 a, s32 b, s32 c);

void func_020df524(u8 *self)
{
    u32 i;

    for (i = 0; i < 5; i++) {
        s32 h = func_020b1888(self + 0x24, data_0211b0d0[i]);
        func_020e6550(h, 2, func_ov000_01ffcf68());
    }
}
