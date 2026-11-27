#include "types.h"
extern u8 *gGraphicsTransferState;
s32 Graphics_GetBg3AffineXOffset(void)
{
    u8 *p = gGraphicsTransferState;
    if (p == 0) return 0;
    return *(s16 *)(p + 0x1228);
}
