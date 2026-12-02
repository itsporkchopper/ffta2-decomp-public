#include "world_map_state.h"
#include "ui_object.h"


extern WorldMapState *gWorldMap;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, s32, UiObj *);
extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetAssociatedImagesUseUiPolygonIds(void *, s32);
extern void UiObj_SetRect(UiObj *, s32, s32, u32, u32);
extern void UiElement_SetOpacityWeightWithChildren(void *, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiElement_UpdateImagePolygonIds(void *);
extern u32 Stub_ReturnZero(UiObj *, u32);

u32 WorldMap_HandleAreaViewOverlayMessage(UiObj *object, u32 *message)
{
    UiLayoutHeader *layoutGeometry;
    void *rootElement;
    u32 v;
    u32 visible;
    u32 opacityWeight;
    switch (message[0]) {
    case 1:
        v = gWorldMap->worldGraLayoutResource;
        if (object == 0) {
            layoutGeometry = 0;
        } else {
            layoutGeometry = UiElements_BuildFromLayout(&object->elementStorage, v, 2, object);
        }
        if (object != 0) object->renderDepthBase = 0x40000;
        if (object != 0) object->treeSelector = 1;
        UiElement_SetAssociatedImagesUseUiPolygonIds(UiElement_FindById(&object->elementStorage, 0), 1);
        UiObj_SetRect(object, layoutGeometry->originX, layoutGeometry->originY, layoutGeometry->width, layoutGeometry->height);
        break;
    case 8:
        v = gWorldMap->areaViewOpacity;
        opacityWeight = v & 0xff;
        switch (v) { default: visible = 1; break; case 0: visible = 0; }
        rootElement = UiElement_FindById(&object->elementStorage, 0);
        UiElement_SetOpacityWeightWithChildren(rootElement, opacityWeight);
        UiElement_SetVisibleWithChildren(rootElement, visible & 0xff);
        if (visible != 0) UiElement_UpdateImagePolygonIds(rootElement);
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
