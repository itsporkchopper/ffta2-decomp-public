#include "world_map_state.h"
#include "ui_object.h"

extern WorldMapState *gWorldMap;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetPaletteIndex(u32 textElement, u32 paletteIndex);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaInfoPanelMessage(u8 *object, u32 *message)
{
    u32 worldGraLayoutResourceAddress;
    UiLayoutHeader *layoutHeader;
    if (*message == 1) {
        worldGraLayoutResourceAddress = gWorldMap->worldGraLayoutResource;
        if (object == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, worldGraLayoutResourceAddress, 0x12, object);
        }
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        UiText_SetPaletteIndex(UiElement_FindById(&((UiObj *)object)->elementStorage, 4), 0xb);
        UiText_SetPaletteIndex(UiElement_FindById(&((UiObj *)object)->elementStorage, 5), 0xb);
        UiText_SetPaletteIndex(UiElement_FindById(&((UiObj *)object)->elementStorage, 6), 0xb);
    } else {
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
