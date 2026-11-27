#include "types.h"
extern u8 *gGraphicsTransferState;
extern s32 GraphicsTransferQueue_Submit(u8 *, u32, u32, u32, u32, u32);
s32 TransferQueue_PushPriority(u32 a, u32 b, u32 c, u32 d)
{
    u8 *p = gGraphicsTransferState;
    if (p == 0) return 0;
    return GraphicsTransferQueue_Submit(p + 8 + 0x800, a, b, c, d, 0);
}
