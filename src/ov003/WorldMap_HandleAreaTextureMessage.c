#include "world_map_state.h"
#include "ui_object.h"

typedef struct WorldMapAreaTextureDrawContextPrefixView { u8 pad[0x3d]; u8 colorIntensityScaleQ7; } WorldMapAreaTextureDrawContextPrefixView;

extern WorldMapState *gWorldMap;
extern void UiObj_SetDrawPriority(UiObj *object, u32 drawPriority);
extern void UiObj_SetXYScaleF32(UiObj *object, u32 scaleBits);
extern u32 Stub_ReturnZero(UiObj *o, u32 a);
extern void UiTexture_DrawFullTexture(void *texture, u32 xPosition, u32 yPosition, u32 depthValue, u32 paletteSlotIndex, u32 polygonId, u32 polygonAlpha, void *drawContext);

u32 WorldMap_HandleAreaTextureMessage(UiObj *object, u32 *message)
{
    u32 messageCode = message[0];
    switch (messageCode) {
    case 1:
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x64);
        if (object != 0) object->treeSelector = 1;
        break;
    case 8:
        if (gWorldMap->areaTexture != 0) {
            s16 pivotY = gWorldMap->areaPivotDeltaY;
            s16 pivotX = gWorldMap->areaPivotDeltaX;
            if (object != 0) { object->pivotX = pivotX; object->pivotY = pivotY; }
            UiObj_SetXYScaleF32(object, *(u32 *)&gWorldMap->areaTextureScale);
        }
        break;
    case 11: {
        u8 savedIntensityScaleQ7;
        WorldMapAreaTextureDrawContextPrefixView *renderContext = object->renderContext;
        savedIntensityScaleQ7 = renderContext->colorIntensityScaleQ7;
        if (gWorldMap->areaTextureHidden == 0 && gWorldMap->areaTexture != 0 && gWorldMap->areaViewOpacity != 0) {
            object->x = gWorldMap->areaTranslationX / 4096;
            object->y = gWorldMap->areaTranslationY / 4096;
            UiTexture_DrawFullTexture(gWorldMap->areaTexture, 0, 0, 0, 0, 1, gWorldMap->areaViewOpacity & 0xff, object->renderContext);
            renderContext->colorIntensityScaleQ7 = 0;
            UiTexture_DrawFullTexture(gWorldMap->areaTexture, 0, 8, 8 - 0x3f0, 0, 1, gWorldMap->areaViewOpacity & 0xff, object->renderContext);
            renderContext->colorIntensityScaleQ7 = savedIntensityScaleQ7;
        }
        break;
    }
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
