#include "types.h"
typedef struct { s32 paletteSlotIndex; s32 depthValue; u16 positionX; u16 positionY; u16 width; u16 height; u16 textureStartS; u16 textureStartT; u16 textureWidth; u16 textureHeight; u16 colorBgr555; u8 polygonId; u8 polygonAlpha; u8 colorIntensity; u8 paletteBankIndex; } UiTextureQuadDrawParameters;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiTexture_DrawTexturedQuad(u16 *, UiTextureQuadDrawParameters *, s32, s32);
void UiTexture_DrawFullTexture(u16 *texture, u16 positionX, u16 positionY, s32 depthValue, s32 paletteSlotIndex, u8 polygonId, u8 polygonAlpha, s32 drawContext) {
    UiTextureQuadDrawParameters drawParameters;
    u16 textureWidth;
    MI_CpuFill8(&drawParameters, 0, 0x20);
    drawParameters.polygonAlpha = 0x1f;
    drawParameters.colorBgr555 = 0x7fff;
    drawParameters.colorIntensity = 0x1f;
    textureWidth = texture[1];
    drawParameters.textureWidth = textureWidth;
    drawParameters.height = drawParameters.textureHeight = texture[2];
    drawParameters.positionX = positionX;
    drawParameters.positionY = positionY;
    drawParameters.width = textureWidth;
    drawParameters.depthValue = depthValue;
    drawParameters.paletteSlotIndex = paletteSlotIndex;
    drawParameters.polygonId = polygonId;
    drawParameters.polygonAlpha = polygonAlpha;
    UiTexture_DrawTexturedQuad(texture, &drawParameters, drawContext, 1);
}
