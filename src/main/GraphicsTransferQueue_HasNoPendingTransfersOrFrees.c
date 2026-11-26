#include "types.h"
extern u8 *gGraphicsTransferState;
BOOL GraphicsTransferQueue_HasNoPendingTransfersOrFrees(void)
{
    u8 *p = gGraphicsTransferState;
    if (p == 0) return 1;
    if (p[0x807] == 0 && p[0x100f] == 0 && *(u16 *)(p + 0x1210) == 0) return 1;
    return 0;
}
