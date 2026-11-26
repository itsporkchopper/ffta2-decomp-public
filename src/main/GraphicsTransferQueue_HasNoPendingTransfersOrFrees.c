#include "types.h"
extern u8 *gGraphicsTransferState;
BOOL GraphicsTransferQueue_HasNoPendingTransfersOrFrees(void)
{
    u8 *transferState = gGraphicsTransferState;
    if (transferState == 0) return 1;
    if (transferState[0x807] == 0 && transferState[0x100f] == 0 && *(u16 *)(transferState + 0x1210) == 0) return 1;
    return 0;
}
