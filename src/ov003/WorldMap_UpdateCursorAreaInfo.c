#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct WorldMapAreaTextAccess {
    u8 pad0[8];
    u32 lo : 22;
    u32 visible : 1;
} WorldMapAreaTextAccess;
typedef struct WorldMapAreaInfoAccess {
    u8 pad0[0x100]; s16 cursorAreaId; s16 h102; s16 cachedAreaId;
    u8 pad1[0x168 - 0x106]; u8 *areaInfoPanel;
    u8 pad2[0x837c - 0x16c]; s16 areaLabelId;
    u8 pad3[0x8393 - 0x837e]; s8 areaPanelVisibilityRequest;
} WorldMapAreaInfoAccess;

extern WorldMapAreaInfoAccess *gWorldMap;
extern void WorldMap_DestroyAreaLabel(void);
extern void WorldMap_CreateCursorAreaLabel(void);
extern void WorldMap_SetAreaInfoPanelVisible(s32);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern WorldMapAreaTextAccess *UiElement_FindById(void *, s32);
extern void *Msg_GetString(u32, s32, void *);
extern void UiText_SetString(WorldMapAreaTextAccess *, void *, s32);
extern WorldMapAreaTextAccess *Text_GetNextSegment(void *);

void WorldMap_UpdateCursorAreaInfo(void)
{
    WorldMapAreaTextAccess *a;
    WorldMapAreaInfoAccess *worldMap;
    void *messageText;
    s32 sp0;
    s32 messageId;
    WorldMapAreaTextAccess *thirdTextElement;
    WorldMapAreaTextAccess *secondTextElement;
    s32 areaId;

    if (gWorldMap->areaLabelId == -1) {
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
        sp0 = 0;
        messageId = areaId + 0x7d00;
        a = UiElement_FindById(worldMap->areaInfoPanel + 0x24, 4);
        secondTextElement = UiElement_FindById(gWorldMap->areaInfoPanel + 0x24, 5);
        thirdTextElement = UiElement_FindById(gWorldMap->areaInfoPanel + 0x24, 6);
        messageText = Msg_GetString((u16)messageId, 0, &sp0);
        UiText_SetString(a, messageText, sp0);
        a->visible = 1;
        a = Text_GetNextSegment(messageText);
        secondTextElement->visible = (a != 0);
        if (a != 0) {
            UiText_SetString(secondTextElement, a, sp0);
        } else {
            UiText_SetString(secondTextElement, 0, 0);
        }
        if (a != 0) {
            a = Text_GetNextSegment(a);
            thirdTextElement->visible = (a != 0);
            if (a != 0) {
                UiText_SetString(thirdTextElement, a, sp0);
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
