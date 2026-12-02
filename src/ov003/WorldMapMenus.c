#include "pad.h"
#include "ui_object.h"
#include "world_map_state.h"
#include "obj_window.h"

extern void TextObject_DestroyById(s32 textObjectId);

typedef struct {
    void *pad[3];
    void (*yieldCallback)(s32);
} WorldMapMenuTaskPrefixView;

extern WorldMapState *gWorldMap;
extern s8 gWorldMapSaveLoadOptionsMenuResumeState;
extern s8 gWorldMapSaveLoadOptionsMenuChoiceIndexStorage;

extern void MI_CpuFill8(void *, u32, u32);
extern void Msg_GetString(u32, void *, void *);
extern void *Obj_CreateListWindow(void *, void *);
extern s32 Language_GetLeadingByteOne(void);
extern s32 Language_GetLeadingByteZero(void);
extern void *Obj_FindItemIndexById(void *, u32);
extern void Obj_DisableChoiceById(void *, void *);
extern void Obj_RequestOpenById(void *);
extern s32 Obj_GetStateById(void *);
extern s32 SaveData_GetByteVariable(s32);
extern void WorldMap_ReleaseListedEffects(void);
extern void WorldMap_CreateEffectList(void);
extern void WorldMap_RunScreenFade(void *, s32);
extern void Obj_SetCurrentById(void *);
extern void Obj_ClearCurrentById(void *);
extern s32 Obj_GetChoiceIndexById(void *);
extern void Obj_CloseAndDestroy(void *, void *, s32);
extern void SaveMenu_SetMode(s32);
extern void WorldMap_ExitAndRequestScene(void *, s32);

s32 WorldMap_RunSaveLoadOptionsMenu(WorldMapMenuTaskPrefixView *taskContext)
{
    ObjListWindowCreateInfo listConfiguration;
    ObjListWindowRowData *choiceListData;
    void *menuWindowId;
    s32 choiceConfirmed;
    s32 r4;

    choiceListData = (ObjListWindowRowData *)(gWorldMap->choiceListData);
    MI_CpuFill8(&listConfiguration, 0, 0x4c);
    listConfiguration.primaryTitleSelector = 0;
    listConfiguration.secondaryTitleSelector = 0;
    listConfiguration.listLayoutMode = 0;
    listConfiguration.widthMode = 1;
    listConfiguration.transitionMode = 3;
    listConfiguration.frameStyle = 1;
    listConfiguration.xOffsetPixels = -4;
    listConfiguration.yOffsetPixels = 4;
    listConfiguration.visibleRowCount = 0;
    listConfiguration.placementCornerMode = 1;
    listConfiguration.minimumWidthPixels = 0x48;
    if (gWorldMapSaveLoadOptionsMenuResumeState == 2) {
        listConfiguration.openSoundSuppressed = 1;
    }
    MI_CpuFill8(choiceListData, 0, 0x510);
    choiceListData->rowItemIds[0] = 0x2345;
    Msg_GetString(choiceListData->rowItemIds[0], &choiceListData->primaryTexts[0], &choiceListData->unk_404);
    choiceListData->rowItemIds[1] = 0x2346;
    Msg_GetString(choiceListData->rowItemIds[1], (u8 *)choiceListData->primaryTexts + 4, &choiceListData->unk_404);
    choiceListData->rowItemIds[2] = 0x2348;
    Msg_GetString(choiceListData->rowItemIds[2], (u8 *)choiceListData->primaryTexts + 8, &choiceListData->unk_404);
    listConfiguration.visibleRowCount = 3;
    listConfiguration.initialChoice = gWorldMapSaveLoadOptionsMenuChoiceIndexStorage;
    choiceListData->rowCount = listConfiguration.visibleRowCount;
    menuWindowId = Obj_CreateListWindow(&listConfiguration, choiceListData);
    if (Language_GetLeadingByteOne() != 0) {
        Obj_DisableChoiceById(menuWindowId, Obj_FindItemIndexById(menuWindowId, 0x2345));
    }
    if (Language_GetLeadingByteZero() != 0) {
        Obj_DisableChoiceById(menuWindowId, Obj_FindItemIndexById(menuWindowId, 0x2345));
    }
    Obj_RequestOpenById(menuWindowId);
    r4 = 1;
    for (;;) {
        if (Obj_GetStateById(menuWindowId) == 2) break;
        taskContext->yieldCallback(r4);
    }
    if (gWorldMapSaveLoadOptionsMenuResumeState != 0) {
        if (SaveData_GetByteVariable(0x14) == 0) {
            WorldMap_ReleaseListedEffects();
            WorldMap_CreateEffectList();
        }
        WorldMap_RunScreenFade(taskContext, 0);
        gWorldMapSaveLoadOptionsMenuResumeState = 0;
    }
    Obj_SetCurrentById(menuWindowId);
    choiceConfirmed = 0;
    r4 = 1;
    for (;;) {
        if (Obj_GetStateById(menuWindowId) == 7) {
            choiceConfirmed = 1;
            break;
        }
        if (Obj_GetStateById(menuWindowId) == 9) break;
        taskContext->yieldCallback(r4);
    }
    Obj_ClearCurrentById(menuWindowId);
    r4 = Obj_GetChoiceIndexById(menuWindowId);
    Obj_CloseAndDestroy(taskContext, &menuWindowId, 0);
    gWorldMapSaveLoadOptionsMenuChoiceIndexStorage = r4;
    if (choiceConfirmed != 0) {
        switch (r4) {
        case 0:
            WorldMap_RunScreenFade(taskContext, 1);
            gWorldMapSaveLoadOptionsMenuResumeState = 2;
            SaveMenu_SetMode(1);
            WorldMap_ExitAndRequestScene(taskContext, 8);
            break;
        case 1:
            WorldMap_RunScreenFade(taskContext, 1);
            gWorldMapSaveLoadOptionsMenuResumeState = 2;
            SaveMenu_SetMode(0);
            WorldMap_ExitAndRequestScene(taskContext, 8);
            break;
        case 2:
            gWorldMapSaveLoadOptionsMenuResumeState = 1;
            return 1;
        }
    }
    return 0;
}

extern s8 gWorldMapMainMenuChoiceIndexStorage;
extern s8 gWorldMapMainMenuResumeState;

extern u32 EventScript_GetSavedEventState(void);
extern s32 Obj_GetSelectedItemById(void *);
extern void Scene_SetTableEntryThirdWord(s32, s32);
extern s32 EventScript_QueueSceneEntry(s32);

s32 WorldMap_RunMainMenu(WorldMapMenuTaskPrefixView *taskContext)
{
    ObjListWindowCreateInfo listConfiguration;
    ObjListWindowRowData *choiceListData;
    void *menuWindowId;
    s32 choiceConfirmed;
    s32 choiceIndex;
    s32 r4;

    choiceListData = (ObjListWindowRowData *)(gWorldMap->choiceListData);
    MI_CpuFill8(&listConfiguration, 0, 0x4c);
    listConfiguration.secondaryTitleSelector = 0;
    listConfiguration.listLayoutMode = 0;
    listConfiguration.widthMode = 1;
    listConfiguration.transitionMode = 3;
    listConfiguration.frameStyle = 1;
    listConfiguration.xOffsetPixels = -4;
    listConfiguration.yOffsetPixels = 4;
    listConfiguration.visibleRowCount = 0;
    listConfiguration.placementCornerMode = 1;
    listConfiguration.primaryTitleSelector = 7;
    listConfiguration.minimumWidthPixels = 0x48;
    if (gWorldMapMainMenuResumeState == 2) {
        listConfiguration.openSoundSuppressed = 1;
    }
    MI_CpuFill8(choiceListData, 0, 0x510);
    listConfiguration.initialChoice = gWorldMapMainMenuChoiceIndexStorage;
    choiceListData->rowItemIds[0] = 0;
    Msg_GetString(0x2342, &choiceListData->primaryTexts[0], &choiceListData->unk_404);
    choiceListData->rowItemIds[1] = 1;
    Msg_GetString(0x2343, (u8 *)choiceListData->primaryTexts + 4, &choiceListData->unk_404);
    choiceListData->rowItemIds[2] = 2;
    Msg_GetString(0x2344, (u8 *)choiceListData->primaryTexts + 8, &choiceListData->unk_404);
    listConfiguration.visibleRowCount = 3;
    choiceListData->rowCount = listConfiguration.visibleRowCount;
    menuWindowId = Obj_CreateListWindow(&listConfiguration, choiceListData);
    if (Language_GetLeadingByteOne() != 0) {
        Obj_DisableChoiceById(menuWindowId, Obj_FindItemIndexById(menuWindowId, 1));
    }
    if (EventScript_GetSavedEventState() < 0x46) {
        Obj_DisableChoiceById(menuWindowId, Obj_FindItemIndexById(menuWindowId, 0));
        Obj_FindItemIndexById(menuWindowId, 1);
        Obj_DisableChoiceById(menuWindowId, (void *)1);
    }
    Obj_RequestOpenById(menuWindowId);
    r4 = 1;
    for (;;) {
        if (Obj_GetStateById(menuWindowId) == 2) break;
        taskContext->yieldCallback(r4);
    }
    if (gWorldMapMainMenuResumeState != 0) {
        if (SaveData_GetByteVariable(0x14) == 0) {
            WorldMap_ReleaseListedEffects();
            WorldMap_CreateEffectList();
        }
        WorldMap_RunScreenFade(taskContext, 0);
        gWorldMapMainMenuResumeState = 0;
    }
    Obj_SetCurrentById(menuWindowId);
    choiceConfirmed = 0;
    r4 = 1;
    for (;;) {
        if (Obj_GetStateById(menuWindowId) == 7) {
            choiceConfirmed = 1;
            break;
        }
        if (Obj_GetStateById(menuWindowId) == 9) break;
        taskContext->yieldCallback(r4);
    }
    Obj_ClearCurrentById(menuWindowId);
    choiceIndex = Obj_GetChoiceIndexById(menuWindowId);
    r4 = Obj_GetSelectedItemById(menuWindowId);
    Obj_CloseAndDestroy(taskContext, &menuWindowId, 0);
    gWorldMapMainMenuChoiceIndexStorage = choiceIndex;
    if (choiceConfirmed != 0) {
        switch (r4) {
        case 0:
            WorldMap_RunScreenFade(taskContext, 1);
            gWorldMapMainMenuResumeState = 2;
            Scene_SetTableEntryThirdWord(4, 6);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(0xa));
            break;
        case 1:
            WorldMap_RunScreenFade(taskContext, 0x21);
            gWorldMapMainMenuResumeState = 2;
            Scene_SetTableEntryThirdWord(4, 5);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(6));
            break;
        case 2:
            gWorldMapMainMenuResumeState = 1;
            return 1;
        }
    }
    return 0;
}

extern void UiObj_SetVisible(u32 object, u32 visibilityValue);
extern void HitRects_SetEnabled(u8 *hitRects, u32 enabled);
void WorldMap_SetMenuButtonVisible(u32 visible)
{
    UiObj_SetVisible(((u32)gWorldMap->menuButton), visible);
    HitRects_SetEnabled(gWorldMap->menuButton + 0x7c, visible & 0xff);
}

void WorldMap_SetAreaInfoPanelVisible(u32 visible)
{
    UiObj_SetVisible(((u32)gWorldMap->areaInfoPanel), visible);
}

extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetString(u32 a, u32 b, u32 c);
extern void UiText_Clear(u32 textElement);
void WorldMap_HideAreaInfoPanel(void)
{
    u32 textElementAddress;
    gWorldMap->areaPanelVisibilityRequest = 0;
    WorldMap_SetAreaInfoPanelVisible(0);
    textElementAddress = UiElement_FindById(&((UiObj *)gWorldMap->areaInfoPanel)->elementStorage, 4);
    UiText_SetString(textElementAddress, 0, 0);
    UiText_Clear(textElementAddress);
    textElementAddress = UiElement_FindById(&((UiObj *)gWorldMap->areaInfoPanel)->elementStorage, 5);
    UiText_SetString(textElementAddress, 0, 0);
    UiText_Clear(textElementAddress);
    textElementAddress = UiElement_FindById(&((UiObj *)gWorldMap->areaInfoPanel)->elementStorage, 6);
    UiText_SetString(textElementAddress, 0, 0);
    UiText_Clear(textElementAddress);
}

void WorldMap_SetNodeInfoPanelVisible(u32 visible)
{
    UiObj_SetVisible(((u32)gWorldMap->nodeInfoPanel), visible);
}

void WorldMap_DestroyNodeLabel(s32 resetCachedNode)
{
    if (gWorldMap->nodeLabelTextObjectId == -1) return;
    TextObject_DestroyById(gWorldMap->nodeLabelTextObjectId);
    gWorldMap->nodeLabelTextObjectId = -1;
    if (resetCachedNode != 0) {
        gWorldMap->cachedInfoNodeIndex = -1;
    }
}

void WorldMap_DestroyAreaLabel(void)
{
    if (gWorldMap->areaLabelTextObjectId == -1) {
        return;
    }
    TextObject_DestroyById(gWorldMap->areaLabelTextObjectId);
    gWorldMap->areaLabelTextObjectId = -1;
}

extern void SaveData_SetFlag(u16, u32 flagValue);

void WorldMap_SetNodeSaveFlag4E0(s32 globalNodeIndex, u32 flagValue) {
    SaveData_SetFlag(globalNodeIndex + 0x4e0, flagValue);
}

extern u32 SaveData_GetFlag(u16 a);
u32 WorldMap_GetNodeSaveFlag4E0(u16 globalNodeIndex)
{
    return SaveData_GetFlag(globalNodeIndex + 0x4e0);
}

extern void System_RunOptionsMenu(u32 taskContext);


void WorldMap_RunMenu(u32 taskContextAddress)
{
    WorldMap_DestroyNodeLabel(0);
    WorldMap_DestroyAreaLabel();
    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
    WorldMap_SetMenuButtonVisible(0);
    if (gWorldMap->areaPanelVisibilityRequest != 0) {
        WorldMap_SetAreaInfoPanelVisible(0);
    }
    if (gWorldMap->nodePanelVisibilityRequest != 0) {
        WorldMap_SetNodeInfoPanelVisible(0);
    }
    while (1) {
        s32 menuResult;
        if (gWorldMapSaveLoadOptionsMenuResumeState <= 0) {
            menuResult = WorldMap_RunMainMenu((WorldMapMenuTaskPrefixView *)taskContextAddress);
            if (menuResult == 0) {
                break;
            }
            if (menuResult != 1) {
                continue;
            }
        }
        while (1) {
            menuResult = WorldMap_RunSaveLoadOptionsMenu((WorldMapMenuTaskPrefixView *)taskContextAddress);
            if (menuResult == 0) {
                break;
            }
            if (menuResult != 1) {
                continue;
            }
            System_RunOptionsMenu(taskContextAddress);
        }
    }
    gWorldMapMainMenuChoiceIndexStorage = 0;
    gWorldMapSaveLoadOptionsMenuChoiceIndexStorage = 0;
    gWorldMapMainMenuResumeState = 0;
    gWorldMapSaveLoadOptionsMenuResumeState = 0;
    gWorldMap->cachedAreaId = -1;
    gWorldMap->cachedInfoNodeIndex = -1;
    WorldMap_SetMenuButtonVisible(1);
    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 1;
    if (gWorldMap->areaPanelVisibilityRequest != 0) {
        WorldMap_SetAreaInfoPanelVisible(1);
    }
    if (gWorldMap->nodePanelVisibilityRequest != 0) {
        WorldMap_SetNodeInfoPanelVisible(1);
    }
    Pad_ClearPressed();
}
