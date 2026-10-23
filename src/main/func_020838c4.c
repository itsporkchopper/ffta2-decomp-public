#include "types.h"
extern u8 *data_0212e4a4;
s32 func_020838c4(void)
{
    u8 *p = data_0212e4a4;
    if (p == 0) return 0;
    return *(s16 *)(p + 0x1228);
}
