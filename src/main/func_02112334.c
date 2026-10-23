#include "types.h"

extern s32 func_021121e0(void);

BOOL func_02112334(void)
{
    s32 r = func_021121e0();
    if (r == 1 || (u32)(r - 3) <= 1) return 1;
    return 0;
}
