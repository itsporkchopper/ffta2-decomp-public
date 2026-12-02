#include "world_map_state.h"
#include "ui_object.h"


extern WorldMapState *gWorldMap;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 resourceAddress, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_UpdateImagePolygonIds(u32 elementAddress);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleLayoutBMessage(UiObj *object, u32 *message)
{
    UiLayoutHeader *layoutGeometry;
    u32 layoutResourceAddress;
    switch (*message) {
    case 1:
        layoutResourceAddress = gWorldMap->worldGraLayoutResource;
        if (object == 0) {
            layoutGeometry = 0;
        } else {
            layoutGeometry = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, layoutResourceAddress, 0xb, object);
        }
        UiObj_SetRect(object, layoutGeometry->originX, layoutGeometry->originY, layoutGeometry->width, layoutGeometry->height);
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x63);
        if (object != 0) object->treeSelector = 1;
    case 8:
        UiElement_UpdateImagePolygonIds(UiElement_FindById(&((UiObj *)object)->elementStorage, 0));
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
