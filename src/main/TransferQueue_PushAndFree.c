#include "types.h"
extern u32 gGraphicsTransferState;
extern s32 GraphicsTransferQueue_Submit(u32, u32, u32, u32, u32, u32);
s32 TransferQueue_PushAndFree(u32 a, u32 b, u32 c, u32 d)
{
    if (gGraphicsTransferState == 0) return 0;
    return GraphicsTransferQueue_Submit(gGraphicsTransferState, a, b, c, d, 1);
}
