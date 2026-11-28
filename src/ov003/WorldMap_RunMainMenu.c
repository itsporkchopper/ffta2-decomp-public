#include "types.h"

typedef struct {
    u32 configuredListLayoutMode;
    u32 configuredWidthMode;
    u32 configuredTransitionMode;
    u32 placementCornerMode;
    u32 configuredFrameStyle;
    s16 placementOffsetX;
    s16 placementOffsetY;
    u8 pad18[2];
    u8 configuredVisibleRowCount;
    u8 configuredInitialChoice;
    u8 pad1c[4];
    u32 primaryTitleSelector;
    u32 secondaryTitleSelector;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0xf];
    u32 f48 : 1;
} WorldMapMenuListCreationParametersView;

typedef struct {
    u8 choiceCount;
    u8 pad[3];
    u32 arr[0x101];
    u16 firstChoiceId, secondChoiceId, thirdChoiceId;
} WorldMapMenuListInputPrefixView;

typedef struct {
    void *pad[3];
    void (*yieldCallback)(s32);
} WorldMapMenuTaskPrefixView;

extern u8 *gWorldMap;
extern s8 gWorldMapMainMenuChoiceIndexStorage;
extern s8 gWorldMapMainMenuResumeState;

extern void MI_CpuFill8(void *, u32, u32);
extern void Msg_GetString(u32, void *, void *);
extern void *Obj_CreateListWindow(void *, void *);
extern s32 Language_GetLeadingByteOne(void);
extern u32 EventScript_GetSavedEventState(void);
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
extern s32 Obj_GetSelectedItemById(void *);
extern void Obj_CloseAndDestroy(void *, void *, s32);
extern void Scene_SetTableEntryThirdWord(s32, s32);
extern s32 EventScript_QueueSceneEntry(s32);
extern void WorldMap_ExitAndRequestScene(void *, s32);

s32 WorldMap_RunMainMenu(WorldMapMenuTaskPrefixView *taskContext)
{
    WorldMapMenuListCreationParametersView listConfiguration;
    WorldMapMenuListInputPrefixView *choiceListData;
    void *menuWindowId;
    s32 choiceConfirmed;
    s32 choiceIndex;
    s32 r4;

    choiceListData = (WorldMapMenuListInputPrefixView *)(gWorldMap + 0x88b4);
    MI_CpuFill8(&listConfiguration, 0, 0x4c);
    listConfiguration.secondaryTitleSelector = 0;
    listConfiguration.configuredListLayoutMode = 0;
    listConfiguration.configuredWidthMode = 1;
    listConfiguration.configuredTransitionMode = 3;
    listConfiguration.configuredFrameStyle = 1;
    listConfiguration.placementOffsetX = -4;
    listConfiguration.placementOffsetY = 4;
    listConfiguration.configuredVisibleRowCount = 0;
    listConfiguration.placementCornerMode = 1;
    listConfiguration.primaryTitleSelector = 7;
    listConfiguration.b38 = 0x48;
    if (gWorldMapMainMenuResumeState == 2) {
        listConfiguration.f48 = 1;
    }
    MI_CpuFill8(choiceListData, 0, 0x510);
    listConfiguration.configuredInitialChoice = gWorldMapMainMenuChoiceIndexStorage;
    choiceListData->firstChoiceId = 0;
    Msg_GetString(0x2342, &choiceListData->arr[0], (u8 *)choiceListData->arr + 0x400);
    choiceListData->secondChoiceId = 1;
    Msg_GetString(0x2343, (u8 *)choiceListData->arr + 4, (u8 *)choiceListData->arr + 0x400);
    choiceListData->thirdChoiceId = 2;
    Msg_GetString(0x2344, (u8 *)choiceListData->arr + 8, (u8 *)choiceListData->arr + 0x400);
    listConfiguration.configuredVisibleRowCount = 3;
    choiceListData->choiceCount = listConfiguration.configuredVisibleRowCount;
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
