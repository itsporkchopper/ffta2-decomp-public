#include "types.h"

extern u8 *func_020de0cc(void);

s32 func_020e02d4(s32 a)
{
    u8 *p = func_020de0cc();

    if (p == 0) return 0;
    if (*(s32 *)(p + 0x7c) != a) return 0;
    return p[0x84];
}
