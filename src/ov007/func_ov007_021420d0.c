#include "types.h"

extern u32 func_ov007_02141b2c(void *s, u32 f);

u32 func_ov007_021420d0(u8 *s)
{
    if (s == 0) return 0xffff;
    if (s[0x7c] != 10) return 0xffff;
    return func_ov007_02141b2c(s, 1);
}
