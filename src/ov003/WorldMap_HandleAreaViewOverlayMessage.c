#include "types.h"

typedef struct WorldMapAreaViewOverlayObjectPrefixView {
    u8 pad0[0x24]; u8 f24[0x47 - 0x24];
    u8 f6b_pad[0x6b - 0x47]; u8 treeSelector; u8 pad6c[3]; u32 renderDepthBase;
} WorldMapAreaViewOverlayObjectPrefixView;
typedef struct WorldMapAreaViewOverlayGeometryPrefixView {
    u8 pad0[4]; s16 originX, originY; u16 width, height;
} WorldMapAreaViewOverlayGeometryPrefixView;
typedef struct WorldMapAreaViewOverlayStatePrefixView {
    u8 pad0[0x18c]; u32 worldGraLayoutResourceAddress;
    u8 pad1[0x8378 - 0x190]; u32 areaViewOpacity;
} WorldMapAreaViewOverlayStatePrefixView;
extern WorldMapAreaViewOverlayStatePrefixView *gWorldMap;
extern WorldMapAreaViewOverlayGeometryPrefixView *UiElements_BuildFromLayout(void *, u32, s32, WorldMapAreaViewOverlayObjectPrefixView *);
extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetAssociatedImagesUseUiPolygonIds(void *, s32);
extern void UiObj_SetRect(WorldMapAreaViewOverlayObjectPrefixView *, s32, s32, u32, u32);
extern void UiElement_SetOpacityWeightWithChildren(void *, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiElement_UpdateImagePolygonIds(void *);
extern u32 Stub_ReturnZero(WorldMapAreaViewOverlayObjectPrefixView *, u32);

u32 WorldMap_HandleAreaViewOverlayMessage(WorldMapAreaViewOverlayObjectPrefixView *object, u32 *message)
{
    WorldMapAreaViewOverlayGeometryPrefixView *layoutGeometry;
    void *rootElement;
    u32 v;
    u32 visible;
    u32 opacityWeight;
    switch (message[0]) {
    case 1:
        v = gWorldMap->worldGraLayoutResourceAddress;
        if (object == 0) {
            layoutGeometry = 0;
        } else {
            layoutGeometry = UiElements_BuildFromLayout(object->f24, v, 2, object);
        }
        if (object != 0) object->renderDepthBase = 0x40000;
        if (object != 0) object->treeSelector = 1;
        UiElement_SetAssociatedImagesUseUiPolygonIds(UiElement_FindById(object->f24, 0), 1);
        UiObj_SetRect(object, layoutGeometry->originX, layoutGeometry->originY, layoutGeometry->width, layoutGeometry->height);
        break;
    case 8:
        v = gWorldMap->areaViewOpacity;
        opacityWeight = v & 0xff;
        switch (v) { default: visible = 1; break; case 0: visible = 0; }
        rootElement = UiElement_FindById(object->f24, 0);
        UiElement_SetOpacityWeightWithChildren(rootElement, opacityWeight);
        UiElement_SetVisibleWithChildren(rootElement, visible & 0xff);
        if (visible != 0) UiElement_UpdateImagePolygonIds(rootElement);
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
