#include "types.h"

typedef struct { u8 pad[4]; s16 originX; s16 originY; u16 width; u16 height; } WorldMapLayoutBGeometryPrefixView;
typedef struct { u8 pad[0x6b]; u8 treeSelector; u8 pad2[4]; u32 renderDepthBase; } WorldMapLayoutBObjectPrefixView;
typedef struct { u8 pad[0x18c]; u32 worldGraLayoutResourceAddress; } WorldMapLayoutBResourcePrefixView;
extern WorldMapLayoutBResourcePrefixView *gWorldMap;
extern WorldMapLayoutBGeometryPrefixView *UiElements_BuildFromLayout(void *elementStorage, u32 resourceAddress, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_UpdateImagePolygonIds(u32 elementAddress);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleLayoutBMessage(WorldMapLayoutBObjectPrefixView *object, u32 *message)
{
    WorldMapLayoutBGeometryPrefixView *layoutGeometry;
    u32 layoutResourceAddress;
    switch (*message) {
    case 1:
        layoutResourceAddress = gWorldMap->worldGraLayoutResourceAddress;
        if (object == 0) {
            layoutGeometry = 0;
        } else {
            layoutGeometry = UiElements_BuildFromLayout((u8 *)object + 0x24, layoutResourceAddress, 0xb, object);
        }
        UiObj_SetRect(object, layoutGeometry->originX, layoutGeometry->originY, layoutGeometry->width, layoutGeometry->height);
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x63);
        if (object != 0) object->treeSelector = 1;
    case 8:
        UiElement_UpdateImagePolygonIds(UiElement_FindById((u8 *)object + 0x24, 0));
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
