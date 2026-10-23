#include "types.h"
extern void func_0203a94c(u32 a, void *b, u32 c);
extern u32 func_0203a9c4(u32 a, u32 b, u32 c);
extern u8 data_0211c4c4[];
u32 func_02066964(u32 a, u32 b)
{
    func_0203a94c(a, data_0211c4c4, b);
    return func_0203a9c4(a, 0, 1);
}
