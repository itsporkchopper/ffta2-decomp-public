#include "types.h"
extern u8 *gGraphicsTransferState;
s32 func_020838c4(void)
{
    u8 *p = gGraphicsTransferState;
    if (p == 0) return 0;
    return *(s16 *)(p + 0x1228);
}
