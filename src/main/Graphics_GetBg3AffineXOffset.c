#include "graphics_transfer_queue.h"

s32 Graphics_GetBg3AffineXOffset(void)
{
    GraphicsTransferState *graphicsTransferState = gGraphicsTransferState.state;
    if (graphicsTransferState == 0) return 0;
    return graphicsTransferState->affineOriginX;
}
