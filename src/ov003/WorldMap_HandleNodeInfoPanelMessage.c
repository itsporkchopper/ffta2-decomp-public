#include "world_map_state.h"
#include "ui_object.h"

extern WorldMapState *gWorldMap;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetPaletteIndex(void *textElement, u32 paletteIndex);
extern void UiElement_SetVisibleWithChildren(void *element, u32 visible);
extern void UiElement_SetDrawCallback(void *element, void *drawCallback, void *callbackData, u32 callbackFlags);
extern void WorldMap_DrawNodeImage(void);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleNodeInfoPanelMessage(u8 *object, u32 *message)
{
    UiLayoutHeader *layoutBounds;
    u32 resourceArg;
    u32 panelVisible;
    WorldMapState *worldMap;
    switch (*message) {
    case 1:
        resourceArg = gWorldMap->worldGraLayoutResource;
        if (object == 0) {
            layoutBounds = 0;
        } else {
            layoutBounds = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, resourceArg, 0x11, object);
        }
        UiObj_SetRect(object, layoutBounds->originX, layoutBounds->originY, layoutBounds->width, layoutBounds->height);
        UiText_SetPaletteIndex(UiElement_FindById(&((UiObj *)object)->elementStorage, 0xb), 0xa);
        UiText_SetPaletteIndex(UiElement_FindById(&((UiObj *)object)->elementStorage, 0xe), 0xa);
        UiText_SetPaletteIndex(UiElement_FindById(&((UiObj *)object)->elementStorage, 0xf), 0xa);
        UiText_SetPaletteIndex(UiElement_FindById(&((UiObj *)object)->elementStorage, 0x10), 0xa);
        gWorldMap->nodeInfoPanelValue = UiElement_FindById(&((UiObj *)object)->elementStorage, 0xd)->y;
        UiElement_SetDrawCallback(UiElement_FindById(&((UiObj *)object)->elementStorage, 6), (void *)WorldMap_DrawNodeImage, object, 0);
        break;
    case 8:
        worldMap = gWorldMap;
        if (worldMap->nodeGraTexture != 0 && worldMap->unk_8391 != 0 && worldMap->nodeLabelTextObjectId != -1 && worldMap->nodePanelShown != 0) {
            panelVisible = 1;
        } else {
            panelVisible = 0;
        }
        UiElement_SetVisibleWithChildren(UiElement_FindById(&((UiObj *)object)->elementStorage, 0), panelVisible & 0xff);
        UiElement_FindById(&((UiObj *)object)->elementStorage, 0xb)->visible = panelVisible;
        UiElement_FindById(&((UiObj *)object)->elementStorage, 0xe)->visible = panelVisible;
        UiElement_FindById(&((UiObj *)object)->elementStorage, 0xf)->visible = panelVisible;
        UiElement_FindById(&((UiObj *)object)->elementStorage, 0x10)->visible = panelVisible;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
