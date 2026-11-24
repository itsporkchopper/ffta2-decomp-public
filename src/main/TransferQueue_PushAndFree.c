#include "types.h"
extern u32 data_0212e4a4;
extern s32 func_02083470(u32, u32, u32, u32, u32, u32);
s32 TransferQueue_PushAndFree(u32 a, u32 b, u32 c, u32 d)
{
    if (data_0212e4a4 == 0) return 0;
    return func_02083470(data_0212e4a4, a, b, c, d, 1);
}
