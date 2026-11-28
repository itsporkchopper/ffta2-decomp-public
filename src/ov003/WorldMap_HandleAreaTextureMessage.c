#include "types.h"

typedef struct WorldMapAreaTextureDrawContextPrefixView { u8 pad[0x3d]; u8 colorIntensityScaleQ7; } WorldMapAreaTextureDrawContextPrefixView;
typedef struct WorldMapAreaTextureObjectPrefixView {
    u8 pad0[0x1c]; s16 positionX; s16 positionY;
    u8 pad1[0x44 - 0x20]; WorldMapAreaTextureDrawContextPrefixView *renderContext;
    u8 pad2[0x6b - 0x48]; u8 treeSelector; s16 pivotX; s16 pivotY; u32 renderDepthBase;
} WorldMapAreaTextureObjectPrefixView;
typedef struct WorldMapAreaTextureStatePrefixView {
    u8 pad0[0x114]; u32 areaTextureScale; s32 areaTranslationX; s32 areaTranslationY; s32 areaPivotDeltaX; s32 areaPivotDeltaY;
    u8 pad1[0x8368 - 0x128]; void *areaTexture;
    u8 pad2[0x8376 - 0x836c]; s8 areaTextureDrawSuppressed; u8 pad3; u32 areaViewOpacity;
} WorldMapAreaTextureStatePrefixView;
extern WorldMapAreaTextureStatePrefixView *gWorldMap;
extern void UiObj_SetDrawPriority(WorldMapAreaTextureObjectPrefixView *object, u32 drawPriority);
extern void UiObj_SetXYScaleF32(WorldMapAreaTextureObjectPrefixView *object, u32 scaleBits);
extern u32 Stub_ReturnZero(WorldMapAreaTextureObjectPrefixView *o, u32 a);
extern void UiTexture_DrawFullTexture(void *texture, u32 xPosition, u32 yPosition, u32 depthValue, u32 paletteSlotIndex, u32 polygonId, u32 polygonAlpha, void *drawContext);

u32 WorldMap_HandleAreaTextureMessage(WorldMapAreaTextureObjectPrefixView *object, u32 *message)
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
            UiObj_SetXYScaleF32(object, gWorldMap->areaTextureScale);
        }
        break;
    case 11: {
        u8 savedIntensityScaleQ7;
        WorldMapAreaTextureDrawContextPrefixView *renderContext = object->renderContext;
        savedIntensityScaleQ7 = renderContext->colorIntensityScaleQ7;
        if (gWorldMap->areaTextureDrawSuppressed == 0 && gWorldMap->areaTexture != 0 && gWorldMap->areaViewOpacity != 0) {
            object->positionX = gWorldMap->areaTranslationX / 4096;
            object->positionY = gWorldMap->areaTranslationY / 4096;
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
