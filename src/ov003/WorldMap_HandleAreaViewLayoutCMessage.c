#include "types.h"

typedef struct { u8 pad[4]; s16 originX; s16 originY; u16 width; u16 height; } WorldMapAreaViewLayoutCGeometryPrefixView;
typedef struct { u8 pad[0x6b]; u8 treeSelector; u8 pad2[4]; u32 renderDepthBase; } WorldMapAreaViewLayoutCObjectPrefixView;
typedef struct { u8 pad[0x4c]; u32 f4c; } X;
extern u8 *gWorldMap;
extern WorldMapAreaViewLayoutCGeometryPrefixView *UiElements_BuildFromLayout(void *elementStorage, u32 resourceAddress, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_UpdateImagePolygonIds(u32 elementAddress);
extern void UiElement_SetVisibleWithChildren(u32 elementAddress, u32 visible);
extern void UiElement_SetOpacityWeightWithChildren(u32 elementAddress, u32 opacityWeight);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaViewLayoutCMessage(WorldMapAreaViewLayoutCObjectPrefixView *object, u32 *message)
{
    WorldMapAreaViewLayoutCGeometryPrefixView *layoutGeometry;
    u32 layoutResourceAddress;
    u32 elementAddress;
    u32 visible;
    switch (*message) {
    case 1:
        layoutResourceAddress = *(u32 *)(gWorldMap + 0x18c);
        if (object == 0) {
            layoutGeometry = 0;
        } else {
            layoutGeometry = UiElements_BuildFromLayout((u8 *)object + 0x24, layoutResourceAddress, 0xc, object);
        }
        UiObj_SetRect(object, layoutGeometry->originX, layoutGeometry->originY, layoutGeometry->width, layoutGeometry->height);
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x62);
        if (object != 0) object->treeSelector = 1;
    case 8:
        elementAddress = UiElement_FindById((u8 *)object + 0x24, 0);
        visible = 0;
        if (*(u32 *)(gWorldMap + 0x8398) == 0) {
            if (*(u32 *)(gWorldMap + 0x839c) != 0) visible = 1;
        }
        UiElement_SetVisibleWithChildren(elementAddress, visible & 0xff);
        if (*(X **)(gWorldMap + 0x887c) != 0) {
            UiElement_SetOpacityWeightWithChildren(elementAddress, (*(X **)(gWorldMap + 0x887c))->f4c & 0xff);
        }
        if (visible != 0) {
            UiElement_UpdateImagePolygonIds(UiElement_FindById((u8 *)object + 0x24, 0));
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
