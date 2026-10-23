#include "types.h"
extern void func_01ff9218(void *, const void *, ...);
extern void func_020a0798(u8);
extern const u8 data_0211c4e8[];
s32 func_02068b2c(void *self)
{
    u32 a;
    func_01ff9218(self, data_0211c4e8, &a);
    func_020a0798(a != 0);
    return 2;
}
