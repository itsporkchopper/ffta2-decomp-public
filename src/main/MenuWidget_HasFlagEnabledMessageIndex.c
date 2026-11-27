#include "types.h"

extern u32 func_0210699c(u8 *, u32);

s32 MenuWidget_HasFlagEnabledMessageIndex(void)
{
    if (func_0210699c(0, 1) != 0) return 1;
    return 0;
}
