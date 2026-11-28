#include "types.h"

typedef struct AirLineUiObjectPrefixView {
    u8 pad0[0x1c]; s16 xPosition; s16 yPosition;
    u8 pad1[0x44 - 0x20]; void *renderContext;
    u8 pad2[0x6b - 0x48]; u8 processingSelector; u8 pad6c[3]; u32 drawDepthBase;
} AirLineUiObjectPrefixView;
typedef struct WorldMapAirLineStatePrefixView {
    u8 pad0[0xe8]; void *airLineTexture; s32 scrollXFx12; s32 scrollYFx12;
    u8 pad1[0x100 - 0xf4]; s16 cursorAreaId;
    u8 pad2[0x8880 - 0x102]; s16 airLineMapX; s16 airLineMapY; s16 airLineFullWidth; s16 airLineHeight; s16 airLineVisibleWidth;
} WorldMapAirLineStatePrefixView;
typedef struct {
    u8 pad0[8];
    s16 positionX, positionY, width, height, textureStartS, textureStartT; u16 textureWidth, textureHeight; s16 colorBgr555;
    u8 polygonId, polygonAlpha, colorIntensity, paletteBankIndex;
} AirLineQuadDrawParametersPrefixView;
extern WorldMapAirLineStatePrefixView *gWorldMap;
extern void UiObj_SetDrawPriority(AirLineUiObjectPrefixView *object, u32 drawPriority);
extern u32 Stub_ReturnZero(AirLineUiObjectPrefixView *o, u32 a);
extern void MI_CpuFill8(void *, u32, u32);
extern void UiTexture_DrawTexturedQuad(void *, void *, void *, s32);

#pragma opt_propagation off
u32 WorldMap_HandleAirLineMessage(AirLineUiObjectPrefixView *airLineObject, u32 *message)
{
    AirLineQuadDrawParametersPrefixView drawParameters;
    s32 horizontalCropOffset;
    s32 visibleWidth;
    void *renderContext;
    switch (message[0]) {
    case 1:
        if (airLineObject != 0) airLineObject->drawDepthBase = 0x20000;
        UiObj_SetDrawPriority(airLineObject, 0x64);
        if (airLineObject != 0) airLineObject->processingSelector = 1;
        break;
    case 11:
        if (gWorldMap->airLineTexture == 0) break;
        airLineObject->xPosition = gWorldMap->airLineMapX - gWorldMap->scrollXFx12 / 4096;
        airLineObject->yPosition = gWorldMap->airLineMapY - gWorldMap->scrollYFx12 / 4096;
        if (gWorldMap->cursorAreaId == 9) {
            visibleWidth = gWorldMap->airLineVisibleWidth;
            horizontalCropOffset = gWorldMap->airLineFullWidth - visibleWidth;
        } else {
            visibleWidth = gWorldMap->airLineVisibleWidth;
            horizontalCropOffset = 0;
        }
        MI_CpuFill8(&drawParameters, 0, 0x20);
        drawParameters.textureStartT = 0;
        drawParameters.textureWidth = visibleWidth;
        drawParameters.polygonAlpha = 0x1f;
        drawParameters.colorBgr555 = 0x7fff;
        drawParameters.colorIntensity = 0x1f;
        drawParameters.textureStartS = horizontalCropOffset;
        drawParameters.textureHeight = gWorldMap->airLineHeight;
        drawParameters.width = drawParameters.textureWidth;
        drawParameters.positionX = (u16)horizontalCropOffset;
        drawParameters.height = drawParameters.textureHeight;
        drawParameters.polygonId = 1;
        renderContext = airLineObject->renderContext;
        UiTexture_DrawTexturedQuad(gWorldMap->airLineTexture, &drawParameters, renderContext, 1);
        break;
    default:
        return Stub_ReturnZero(airLineObject, 0);
    }
    return 0;
}
