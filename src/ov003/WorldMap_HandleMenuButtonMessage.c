#include "world_map_state.h"
#include "ui_object.h"

typedef struct WorldMapMenuButtonLayoutGeometryPrefixView { u8 pad[4]; s16 originX; s16 originY; u16 width; u16 height; } WorldMapMenuButtonLayoutGeometryPrefixView;

extern WorldMapState *gWorldMap;
extern void *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, u32 layoutId, void *parentObject);
extern void HitRects_Init(void *hitRectList);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void HitRects_Add(void *hitRectList, void *rectangle, u32 flags);
extern UiElement *UiElement_FindById(UiElementStorage *elementStorage, u32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 c);
extern void HitRects_SetEnabled(void *hitRectList, u32 enabledBit);
extern void HitRects_Register(void *hitRectList);
extern void HitRects_Unregister(void *hitRectList);
extern void UiImage_UpdatePolygonId(UiImageElement *image);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 WorldMap_HandleMenuButtonMessage(u8 *object, u32 *message)
{
    switch (message[0]) {
    case 1: {
        WorldMapMenuButtonLayoutGeometryPrefixView *layoutGeometry;
        s32 hitRectangle[4];
        void *layoutResource = gWorldMap->worldGraLayoutResource;
        if (object == 0) layoutGeometry = 0;
        else layoutGeometry = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, layoutResource, 0x13, object);
        HitRects_Init(object + 0x7c);
        UiObj_SetRect(object, layoutGeometry->originX, layoutGeometry->originY, layoutGeometry->width, layoutGeometry->height);
        hitRectangle[0] = ((UiObj *)object)->x;
        hitRectangle[1] = ((UiObj *)object)->y;
        hitRectangle[2] = ((UiObj *)object)->x + ((UiObj *)object)->widthBits;
        hitRectangle[3] = ((UiObj *)object)->y + ((UiObj *)object)->heightBits;
        HitRects_Add(object + 0x7c, hitRectangle, 4);
        UiText_SetMessage(UiElement_FindById(&((UiObj *)object)->elementStorage, 2), 0x23c9, 0);
        break;
    }
    case 5:
        HitRects_SetEnabled(object + 0x7c, 1);
        HitRects_Register(object + 0x7c);
        break;
    case 4:
        HitRects_SetEnabled(object + 0x7c, 0);
        HitRects_Unregister(object + 0x7c);
        break;
    case 8:
        UiImage_UpdatePolygonId((UiImageElement *)UiElement_FindById(&((UiObj *)object)->elementStorage, 0));
        UiImage_UpdatePolygonId((UiImageElement *)UiElement_FindById(&((UiObj *)object)->elementStorage, 1));
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
