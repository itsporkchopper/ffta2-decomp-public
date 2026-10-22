#include "types.h"

extern u32 func_ov007_02140b24(void *s);

u32 func_ov007_02142158(u8 *s)
{
    if (s == 0) return 0;
    if (s[0x7c] != 10) return 0;
    return func_ov007_02140b24(s);
}
