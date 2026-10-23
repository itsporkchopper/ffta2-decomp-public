#include "types.h"
extern u32 func_020475bc(s32 a, s32 b);
s32 func_02046b28(s8 *a, s8 *b)
{
    u32 x = func_020475bc(a[0], a[1]);
    u32 y = func_020475bc(b[0], b[1]);
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
