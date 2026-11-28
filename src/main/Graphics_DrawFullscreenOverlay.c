#include "types.h"
#pragma opt_loop_invariants off

typedef struct {
    u32 f0;
    u32 depthOffset;
    u32 f8;
    u32 drawWidthFx12;
    u32 drawHeightFx12;
    u16 vertexColors[4];
    u8 polygonAlpha;
    u8 pad[3];
    u32 textureFormat;
    u8 rest[0x54 - 0x24];
} GraphicsFullscreenOverlayQuadView;

extern struct { u8 pad[0x44]; s32 overlayMode; u32 overlayDepthOffset; } gMenuGraphicsCharacterStagingBufferReserved;
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void Graphics_DrawQuadWithVertexColors(GraphicsFullscreenOverlayQuadView *quad);

#pragma opt_strength_reduction off
void Graphics_DrawFullscreenOverlay(void)
{
    GraphicsFullscreenOverlayQuadView quad;
    s32 vertexIndex;
    u32 whiteColorRgb15;
    u16 copiedWhiteColor;
    u32 blackColorRgb15;
    u32 redColorRgb15;
    u32 depthOffset;

    if (gMenuGraphicsCharacterStagingBufferReserved.overlayMode == 0) {
        return;
    }
    MI_CpuFill8(&quad, 0, 0x54);
    whiteColorRgb15 = 0x7fff;
    quad.vertexColors[3] = whiteColorRgb15;
    copiedWhiteColor = ((volatile GraphicsFullscreenOverlayQuadView *)&quad)->vertexColors[3];
    depthOffset = *(volatile u32 *)&gMenuGraphicsCharacterStagingBufferReserved.overlayDepthOffset;
    vertexIndex = 0;
    quad.vertexColors[2] = copiedWhiteColor;
    quad.vertexColors[1] = copiedWhiteColor;
    quad.vertexColors[0] = copiedWhiteColor;
    quad.textureFormat = 0;
    quad.depthOffset = depthOffset;
    quad.drawWidthFx12 = 0x100000;
    quad.drawHeightFx12 = 0xc0000;
    switch (gMenuGraphicsCharacterStagingBufferReserved.overlayMode) {
    default:
        redColorRgb15 = 0x1f;
        goto c4;
    b4:
        quad.vertexColors[vertexIndex] = redColorRgb15;
        vertexIndex++;
    c4:
        if (vertexIndex < 4) goto b4;
        quad.polygonAlpha = 10;
        break;
    case 1:
        goto c1;
    b1:
        quad.vertexColors[vertexIndex] = whiteColorRgb15;
        vertexIndex++;
    c1:
        if (vertexIndex < 4) goto b1;
        quad.polygonAlpha = 0x1f;
        break;
    case 2:
        blackColorRgb15 = vertexIndex;
        goto c2;
    b2:
        quad.vertexColors[vertexIndex] = blackColorRgb15;
        vertexIndex++;
    c2:
        if (vertexIndex < 4) goto b2;
        quad.polygonAlpha = 0x1f;
        break;
    case 3:
        blackColorRgb15 = vertexIndex;
        goto c3;
    b3:
        quad.vertexColors[vertexIndex] = blackColorRgb15;
        vertexIndex++;
    c3:
        if (vertexIndex < 4) goto b3;
        quad.polygonAlpha = 0x10;
        break;
    }
    quad.textureFormat = 0;
    Graphics_DrawQuadWithVertexColors(&quad);
}
