#include "world_map_state.h"
#include "ui_object.h"


typedef struct {
    u8 pad0[8];
    s16 positionX, positionY, width, height, textureStartS, textureStartT; u16 textureWidth, textureHeight; s16 colorBgr555;
    u8 polygonId, polygonAlpha, colorIntensity, paletteBankIndex;
} AirLineQuadDrawParametersPrefixView;
extern WorldMapState *gWorldMap;
extern void UiObj_SetDrawPriority(UiObj *object, u32 drawPriority);
extern u32 Stub_ReturnZero(UiObj *o, u32 a);
extern void MI_CpuFill8(void *, u32, u32);
extern void UiTexture_DrawTexturedQuad(void *, void *, void *, s32);

#pragma opt_propagation off
u32 WorldMap_HandleAirLineMessage(UiObj *airLineObject, u32 *message)
{
    AirLineQuadDrawParametersPrefixView drawParameters;
    s32 horizontalCropOffset;
    s32 visibleWidth;
    void *renderContext;
    switch (message[0]) {
    case 1:
        if (airLineObject != 0) airLineObject->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(airLineObject, 0x64);
        if (airLineObject != 0) airLineObject->treeSelector = 1;
        break;
    case 11:
        if (gWorldMap->airLineTexture == 0) break;
        airLineObject->x = gWorldMap->airLineMapX - gWorldMap->scrollX / 4096;
        airLineObject->y = gWorldMap->airLineMapY - gWorldMap->scrollY / 4096;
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
