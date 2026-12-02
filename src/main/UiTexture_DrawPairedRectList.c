#include "types.h"
typedef struct { s16 x, y; u16 w, h; } UiTextureRect;
typedef struct { u32 f0; u32 depthValue; UiTextureRect screenRect; UiTextureRect textureRect; u16 colorBgr555; u8 f1a; u8 polygonAlpha; u8 colorIntensity; u8 pad[3]; } UiTextureQuadDrawParameters;
typedef struct { u8 pad[7]; u8 rectCount; u8 pad2[4]; u16 flags; } UiTextureRectListView;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern UiTextureRect *UiTexture_GetRect(UiTextureRectListView *o, u32 i);
extern void UiTexture_DrawTexturedQuad(UiTextureRectListView *texture, UiTextureQuadDrawParameters *drawParameters, u32 drawContext, u32 refreshScaledModulation);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiTexture_DrawPairedRectList(UiTextureRectListView *texture, s32 x, s32 y, s32 depthValue, u32 unused, u32 renderContextAddress)
{
    u8 rectCount;
    UiTextureQuadDrawParameters drawParameters;
    s16 destinationX;
    UiTextureRect *placementRect;
    s32 i;
    UiTextureRect *sourceRect;
    if (texture == 0) return;
    if ((texture->flags & 4) == 0) return;
    rectCount = texture->rectCount;
    MI_CpuFill8(&drawParameters, 0, 0x20);
    drawParameters.depthValue = depthValue;
    drawParameters.colorIntensity = 0x1f;
    drawParameters.colorBgr555 = 0x7fff;
    drawParameters.polygonAlpha = 0x1f;
    i = 0;
    goto cond;
body:
    sourceRect = UiTexture_GetRect(texture, i);
    placementRect = UiTexture_GetRect(texture, i + (rectCount / 2));
    if ((texture->flags & 0x8000) == 0) {
        destinationX = placementRect->x + x;
    } else {
        destinationX = x - placementRect->x - placementRect->w;
    }
    {
    u16 sourceHeight;
    u16 sourceWidth;
    s32 sourceY;
    drawParameters.textureRect.x = sourceRect->x;
    sourceY = sourceRect->y;
    drawParameters.textureRect.y = sourceY;
    sourceWidth = sourceRect->w;
    drawParameters.textureRect.w = sourceWidth;
    sourceHeight = sourceRect->h;
    drawParameters.screenRect.w = sourceWidth;
    drawParameters.screenRect.x = destinationX;
    drawParameters.textureRect.h = sourceHeight;
    drawParameters.screenRect.h = sourceHeight;
    drawParameters.screenRect.y = y - placementRect->y;
    }
    UiTexture_DrawTexturedQuad(texture, &drawParameters, renderContextAddress, 0);
    i++;
cond:
    if (i < (rectCount / 2)) goto body;
}
