#include "graphics_overlay_view_tables.h"
extern const s16 gFxSinCosTable[];
extern BOOL Map_IsInitialized(void);
extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern void G3i_LookAt_(GraphicsViewVector *eyePosition, GraphicsViewVector *upVector, GraphicsViewVector *targetPosition, u32 loadToGeometry, u32 viewMatrixOut);
void Graphics_SetMapRelativeViewMatrix(s32 offsetX, s32 offsetY, s32 ang, u32 viewMatrixOut)
{
    GraphicsViewVector eyePosition = gGraphicsMapRelativeViewEyeTemplate[0];
    GraphicsViewVector targetPosition = {0, 0, 0};
    GraphicsViewVector upVector = gGraphicsMapRelativeViewUpTemplate;
    s16 viewX, viewY;
    if (Map_IsInitialized()) {
        s32 x, y;
        Map_GetViewPosition(&viewX, &viewY);
        x = viewX + 0x80 - offsetX;
        y = viewY + 0x60 - offsetY;
        eyePosition.x = x;
        eyePosition.y = y;
        targetPosition.x = x;
        targetPosition.y = y;
    }
    upVector.x = gFxSinCosTable[(((u16)ang) >> 4) * 2];
    upVector.y = -gFxSinCosTable[(((u16)ang) >> 4) * 2 + 1];
    G3i_LookAt_(&eyePosition, &upVector, &targetPosition, 1, viewMatrixOut);
}
