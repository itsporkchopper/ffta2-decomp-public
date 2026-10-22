#include "types.h"
extern u32 func_020b48f4(u32 a, u32 b);
u32 func_ov007_0213dd6c(u8 *a, u32 b)
{
    return func_020b48f4(*(u32 *)(*(u8 **)(a + 0xb4) + 0x1d8), b != 0);
}
