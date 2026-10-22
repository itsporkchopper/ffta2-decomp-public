#include "types.h"

extern void func_02009650(void *dst, void *src, u32 n);

u32 func_ov007_02141d40(u8 *s, void *src)
{
    if (s == 0 || src == 0) return 0;
    if (s[0x7c] != 10) return 0;
    func_02009650(s + 0x704, src, 6);
    return 1;
}
