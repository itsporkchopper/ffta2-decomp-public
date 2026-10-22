#include "types.h"

u32 func_ov007_021420ac(u8 *s)
{
    if (s == 0) return 0xffff;
    if (s[0x7c] != 10) return 0xffff;
    return *(u16 *)(s + 0x86);
}
