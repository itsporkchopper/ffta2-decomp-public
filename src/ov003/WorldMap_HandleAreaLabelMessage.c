#include "world_map_state.h"
#include "ui_object.h"


extern WorldMapState *gWorldMap;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiText_SetOffsetGlyphPassEnabled(void *textElement, u32 enabled);
extern void UiObj_SetDrawPriority(void *object, u32 drawPriority);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 WorldMap_HandleAreaLabelMessage(UiObj *object, u32 *message)
{
    UiLayoutHeader *layoutBounds;
    u32 resourceArg;
    u32 currentAreaId;
    void *labelText;
    u32 labelEnabled;
    switch (*message) {
    case 1:
        resourceArg = gWorldMap->worldGraLayoutResource;
        if (object == 0) {
            layoutBounds = 0;
        } else {
            layoutBounds = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, resourceArg, 0x10, object);
        }
        UiObj_SetRect(object, layoutBounds->originX, layoutBounds->originY, layoutBounds->width, layoutBounds->height);
        currentAreaId = SaveData_GetByteVariable(0x16);
        labelText = UiElement_FindById(&((UiObj *)object)->elementStorage, 0);
        UiText_SetMessage(labelText, (u16)(currentAreaId + 0xfa0), 0);
        UiText_SetOffsetGlyphPassEnabled(labelText, 1);
        if (object != 0) object->renderDepthBase = 0x20000;
        UiObj_SetDrawPriority(object, 0x62);
        if (object != 0) object->treeSelector = 1;
    case 8:
        labelEnabled = 0;
        if (gWorldMap->areaEfxChoice != -1 && ((u32)gWorldMap->areaViewActive) != 0) labelEnabled = 1;
        UiElement_FindById(&((UiObj *)object)->elementStorage, 0)->visible = labelEnabled;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
