#include "world_map_state.h"
#include "ui_object.h"


extern WorldMapState *gWorldMap;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 resource, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_UpdateImagePolygonIds(u32 element);
extern void UiElement_SetVisibleWithChildren(u32 element, u32 visible);
extern void UiElement_SetOpacityWeightWithChildren(u32 element, u32 opacityWeight);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaViewLayoutFMessage(UiObj *object, u32 *message)
{
    UiLayoutHeader *layoutHeader;
    u32 layoutResource;
    u32 element;
    u32 elementVisible;
    switch (*message) {
    case 1:
        layoutResource = gWorldMap->worldGraLayoutResource;
        if (object == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, layoutResource, 0xf, object);
        }
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x62);
        if (object != 0) object->treeSelector = 1;
    case 8:
        element = UiElement_FindById(&((UiObj *)object)->elementStorage, 0);
        elementVisible = 0;
        if (((u32)gWorldMap->areaEfxChoice) == 3) {
            if (((u32)gWorldMap->areaViewActive) != 0) elementVisible = 1;
        }
        UiElement_SetVisibleWithChildren(element, elementVisible & 0xff);
        if (gWorldMap->areaViewEffectSlot != 0) {
            UiElement_SetOpacityWeightWithChildren(element, gWorldMap->areaViewEffectSlot->spriteAlphaMultiplier & 0xff);
        }
        if (elementVisible != 0) {
            UiElement_UpdateImagePolygonIds(UiElement_FindById(&((UiObj *)object)->elementStorage, 0));
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
