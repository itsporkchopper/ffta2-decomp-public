#include "types.h"

typedef struct { u8 pad[4]; s16 originX; s16 originY; u16 width; u16 height; } WorldMapLayoutFHeaderPrefixView;
typedef struct { u8 pad[0x6b]; u8 treeSelector; u8 pad2[4]; u32 renderDepthBase; } WorldMapLayoutFObjectPrefixView;
typedef struct { u8 pad[0x4c]; u32 opacityWeight; } WorldMapLayoutFEffectOpacityPrefixView;
extern u8 *gWorldMap;
extern WorldMapLayoutFHeaderPrefixView *UiElements_BuildFromLayout(void *elementStorage, u32 resource, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_UpdateImagePolygonIds(u32 element);
extern void UiElement_SetVisibleWithChildren(u32 element, u32 visible);
extern void UiElement_SetOpacityWeightWithChildren(u32 element, u32 opacityWeight);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaViewLayoutFMessage(WorldMapLayoutFObjectPrefixView *object, u32 *message)
{
    WorldMapLayoutFHeaderPrefixView *layoutHeader;
    u32 layoutResource;
    u32 element;
    u32 elementVisible;
    switch (*message) {
    case 1:
        layoutResource = *(u32 *)(gWorldMap + 0x18c);
        if (object == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout((u8 *)object + 0x24, layoutResource, 0xf, object);
        }
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x62);
        if (object != 0) object->treeSelector = 1;
    case 8:
        element = UiElement_FindById((u8 *)object + 0x24, 0);
        elementVisible = 0;
        if (*(u32 *)(gWorldMap + 0x8398) == 3) {
            if (*(u32 *)(gWorldMap + 0x839c) != 0) elementVisible = 1;
        }
        UiElement_SetVisibleWithChildren(element, elementVisible & 0xff);
        if (*(WorldMapLayoutFEffectOpacityPrefixView **)(gWorldMap + 0x887c) != 0) {
            UiElement_SetOpacityWeightWithChildren(element, (*(WorldMapLayoutFEffectOpacityPrefixView **)(gWorldMap + 0x887c))->opacityWeight & 0xff);
        }
        if (elementVisible != 0) {
            UiElement_UpdateImagePolygonIds(UiElement_FindById((u8 *)object + 0x24, 0));
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
