#include "graphics_overlay_view_tables.h"
extern const s16 gFxSinCosTable[8192];
extern void G3i_LookAt_(GraphicsViewVector *, GraphicsViewVector *, GraphicsViewVector *, s32, void *);
void Graphics_SetProjectionOffsetViewMatrix(s32 offsetX, s32 offsetY, u32 rollAngleIndex, void *viewMatrixOut)
{
    s32 sinCosTableIndex = ((s32)(u16)rollAngleIndex >> 4) * 2;
    GraphicsViewVector eyePosition = gGraphicsProjectionOffsetViewEyeTemplate;
    GraphicsViewVector targetPosition = {0, 0, 0};
    GraphicsViewVector upVector;
    upVector = gGraphicsProjectionOffsetViewUpTemplate;
    eyePosition.x -= offsetX << 5;
    eyePosition.y -= offsetY << 5;
    targetPosition.x -= offsetX << 5;
    targetPosition.y -= offsetY << 5;
    upVector.x = gFxSinCosTable[sinCosTableIndex];
    upVector.y = -gFxSinCosTable[sinCosTableIndex + 1];
    G3i_LookAt_(&eyePosition, &upVector, &targetPosition, 1, viewMatrixOut);
}
