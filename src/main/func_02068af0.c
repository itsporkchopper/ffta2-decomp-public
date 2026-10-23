#include "types.h"
extern void func_01ff9218(void *, const void *, ...);
extern void func_020a06e4(u32, u32);
extern const u8 data_0211c4e0[];
s32 func_02068af0(void *self)
{
    u32 a;
    u32 b;
    func_01ff9218(self, data_0211c4e0, &a, &b);
    func_020a06e4((u8)a, (u8)b);
    return 2;
}
