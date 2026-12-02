#include "world_map_state.h"
#include "ui_object.h"
#pragma opt_propagation off
#pragma opt_lifetimes off

extern WorldMapState *gWorldMap;
extern void WorldMap_DestroyAreaLabel(void);
extern void WorldMap_CreateCursorAreaLabel(void);
extern void WorldMap_SetAreaInfoPanelVisible(s32);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern UiElement *UiElement_FindById(void *, s32);
extern void *Msg_GetString(u32, s32, void *);
extern void UiText_SetString(UiElement *, void *, s32);
extern void *Text_GetNextSegment(void *);

void WorldMap_UpdateCursorAreaInfo(void)
{
    UiElement *a;
    WorldMapState *worldMap;
    void *messageText;
    s32 textAux;
    s32 messageId;
    UiElement *thirdTextElement;
    UiElement *secondTextElement;
    s32 areaId;

    if (gWorldMap->areaLabelTextObjectId == -1) {
        if (gWorldMap->cursorAreaId != 0) {
            gWorldMap->cachedAreaId = gWorldMap->cursorAreaId - 1;
        }
    }
    if (gWorldMap->cachedAreaId == gWorldMap->cursorAreaId) return;
    gWorldMap->cachedAreaId = gWorldMap->cursorAreaId;
    WorldMap_DestroyAreaLabel();
    if (gWorldMap->cursorAreaId != 0) {
        WorldMap_CreateCursorAreaLabel();
    }
    worldMap = gWorldMap;
    if (worldMap->cursorAreaId != 0) {
        if (WorldMap_IsAreaEntryEnabled(worldMap->cursorAreaId) == 0) return;
        worldMap = gWorldMap;
        areaId = worldMap->cursorAreaId;
        textAux = 0;
        messageId = areaId + 0x7d00;
        a = UiElement_FindById(&((UiObj *)worldMap->areaInfoPanel)->elementStorage, 4);
        secondTextElement = UiElement_FindById(&((UiObj *)gWorldMap->areaInfoPanel)->elementStorage, 5);
        thirdTextElement = UiElement_FindById(&((UiObj *)gWorldMap->areaInfoPanel)->elementStorage, 6);
        messageText = Msg_GetString((u16)messageId, 0, &textAux);
        UiText_SetString(a, messageText, textAux);
        a->visible = 1;
        a = Text_GetNextSegment(messageText);
        secondTextElement->visible = (a != 0);
        if (a != 0) {
            UiText_SetString(secondTextElement, a, textAux);
        } else {
            UiText_SetString(secondTextElement, 0, 0);
        }
        if (a != 0) {
            a = Text_GetNextSegment(a);
            thirdTextElement->visible = (a != 0);
            if (a != 0) {
                UiText_SetString(thirdTextElement, a, textAux);
            } else {
                UiText_SetString(thirdTextElement, 0, 0);
            }
        } else {
            UiText_SetString(thirdTextElement, 0, 0);
            thirdTextElement->visible = 0;
        }
        gWorldMap->areaPanelVisibilityRequest = 1;
        WorldMap_SetAreaInfoPanelVisible(1);
        return;
    }
    if (worldMap->areaPanelVisibilityRequest == 0) return;
    gWorldMap->areaPanelVisibilityRequest = 0;
    WorldMap_SetAreaInfoPanelVisible(0);
}
