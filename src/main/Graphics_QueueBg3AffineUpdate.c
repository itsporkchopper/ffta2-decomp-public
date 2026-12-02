#include "graphics_transfer_queue.h"

void Graphics_QueueBg3AffineUpdate(GraphicsBg3InverseAffineMatrixFx12 affineMatrix, s16 centerX, s16 centerY, s16 originX, s16 originY)
{
    if (gGraphicsTransferState.state == 0) return;
    gGraphicsTransferState.state->affineUpdatePending = 1;
    gGraphicsTransferState.state->affineMatrix = affineMatrix;
    gGraphicsTransferState.state->affineCenterX = centerX;
    gGraphicsTransferState.state->affineCenterY = centerY;
    gGraphicsTransferState.state->affineOriginX = originX;
    gGraphicsTransferState.state->affineOriginY = originY;
}
