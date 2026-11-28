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
    WorldMapMenuListCreationParametersView listConfiguration;
    WorldMapMenuListInputPrefixView *choiceListData;
    void *menuWindowId;
    s32 choiceConfirmed;
    s32 r4;

    choiceListData = (WorldMapMenuListInputPrefixView *)(gWorldMap + 0x88b4);
    MI_CpuFill8(&listConfiguration, 0, 0x4c);
    listConfiguration.primaryTitleSelector = 0;
    listConfiguration.secondaryTitleSelector = 0;
    listConfiguration.configuredListLayoutMode = 0;
    listConfiguration.configuredWidthMode = 1;
    listConfiguration.configuredTransitionMode = 3;
    listConfiguration.configuredFrameStyle = 1;
    listConfiguration.placementOffsetX = -4;
    listConfiguration.placementOffsetY = 4;
    listConfiguration.configuredVisibleRowCount = 0;
    listConfiguration.placementCornerMode = 1;
    listConfiguration.b38 = 0x48;
    if (gWorldMapSaveLoadOptionsMenuResumeState == 2) {
        listConfiguration.f48 = 1;
    }
    MI_CpuFill8(choiceListData, 0, 0x510);
    choiceListData->firstChoiceId = 0x2345;
    Msg_GetString(choiceListData->firstChoiceId, &choiceListData->arr[0], (u8 *)choiceListData->arr + 0x400);
    choiceListData->secondChoiceId = 0x2346;
    Msg_GetString(choiceListData->secondChoiceId, (u8 *)choiceListData->arr + 4, (u8 *)choiceListData->arr + 0x400);
    choiceListData->thirdChoiceId = 0x2348;
    Msg_GetString(choiceListData->thirdChoiceId, (u8 *)choiceListData->arr + 8, (u8 *)choiceListData->arr + 0x400);
    listConfiguration.configuredVisibleRowCount = 3;
    listConfiguration.configuredInitialChoice = gWorldMapSaveLoadOptionsMenuChoiceIndexStorage;
    choiceListData->choiceCount = listConfiguration.configuredVisibleRowCount;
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
