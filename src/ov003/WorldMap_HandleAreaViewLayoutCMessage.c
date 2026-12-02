#include "world_map_state.h"
#include "ui_object.h"


extern WorldMapState *gWorldMap;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 resourceAddress, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_UpdateImagePolygonIds(u32 elementAddress);
extern void UiElement_SetVisibleWithChildren(u32 elementAddress, u32 visible);
extern void UiElement_SetOpacityWeightWithChildren(u32 elementAddress, u32 opacityWeight);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaViewLayoutCMessage(UiObj *object, u32 *message)
{
    UiLayoutHeader *layoutGeometry;
    u32 layoutResourceAddress;
    u32 elementAddress;
    u32 visible;
    switch (*message) {
    case 1:
        layoutResourceAddress = gWorldMap->worldGraLayoutResource;
        if (object == 0) {
            layoutGeometry = 0;
        } else {
            layoutGeometry = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, layoutResourceAddress, 0xc, object);
        }
        UiObj_SetRect(object, layoutGeometry->originX, layoutGeometry->originY, layoutGeometry->width, layoutGeometry->height);
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x62);
        if (object != 0) object->treeSelector = 1;
    case 8:
        elementAddress = UiElement_FindById(&((UiObj *)object)->elementStorage, 0);
        visible = 0;
        if (((u32)gWorldMap->areaEfxChoice) == 0) {
            if (((u32)gWorldMap->areaViewActive) != 0) visible = 1;
        }
        UiElement_SetVisibleWithChildren(elementAddress, visible & 0xff);
        if (gWorldMap->areaViewEffectSlot != 0) {
            UiElement_SetOpacityWeightWithChildren(elementAddress, gWorldMap->areaViewEffectSlot->spriteAlphaMultiplier & 0xff);
        }
        if (visible != 0) {
            UiElement_UpdateImagePolygonIds(UiElement_FindById(&((UiObj *)object)->elementStorage, 0));
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
