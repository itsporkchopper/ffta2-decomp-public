#include "types.h"
typedef struct { u16 textureStartS, textureStartT, textureWidth, textureHeight; } UiTextureRect;
typedef struct { s32 paletteSlotIndex; s32 depthValue; u16 positionX; u16 positionY; u16 width; u16 height; u16 textureStartS; u16 textureStartT; u16 textureWidth; u16 textureHeight; u16 colorBgr555; u8 polygonId; u8 polygonAlpha; u8 colorIntensity; u8 paletteBankIndex; } UiTextureQuadDrawParameters;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiTexture_DrawTexturedQuad(s32, UiTextureQuadDrawParameters *, s32, s32);
extern UiTextureRect *UiTexture_GetRect(s32, s32);
void UiTexture_DrawIndexedRect(s32 texture, s32 rectIndex, u8 paletteBankIndex, u16 positionX, s16 positionY, s32 depthValue, u8 polygonId, s32 drawContext) {
    UiTextureQuadDrawParameters drawParameters;
    UiTextureRect *rect;
    u16 rectWidth, rectHeight;
    rect = UiTexture_GetRect(texture, rectIndex);
    if (rect == 0) {
        return;
    }
    rectWidth = rect ? rect->textureWidth : (u16)0;
    rectHeight = rect ? rect->textureHeight : (u16)0;
    MI_CpuFill8(&drawParameters, 0, 0x20);
    drawParameters.polygonAlpha = 0x1f;
    drawParameters.colorIntensity = 0x1f;
    drawParameters.colorBgr555 = 0x7fff;
    drawParameters.textureStartS = rect ? rect->textureStartS : 0;
    drawParameters.textureStartT = rect ? rect->textureStartT : 0;
    drawParameters.textureWidth = rectWidth;
    drawParameters.textureHeight = rectHeight;
    drawParameters.width = rectWidth;
    drawParameters.height = rectHeight;
    drawParameters.positionX = positionX;
    drawParameters.positionY = positionY;
    drawParameters.depthValue = depthValue;
    drawParameters.polygonId = polygonId;
    drawParameters.paletteBankIndex = paletteBankIndex;
    UiTexture_DrawTexturedQuad(texture, &drawParameters, drawContext, 1);
}
