#include "types.h"
extern u8 *data_0212e4a4;
extern s32 func_02083470(u8 *, u32, u32, u32, u32, u32);
s32 func_0208364c(u32 a, u32 b, u32 c, u32 d)
{
    u8 *p = data_0212e4a4;
    if (p == 0) return 0;
    return func_02083470(p + 8 + 0x800, a, b, c, d, 0);
}
