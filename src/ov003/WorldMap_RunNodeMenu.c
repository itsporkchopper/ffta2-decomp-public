#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 configuredListLayoutMode;
    u32 configuredWidthMode;
    u32 configuredTransitionMode;
    u32 placementCornerMode;
    u32 configuredFrameStyle;
    u16 placementOffsetX;
    u16 placementOffsetY;
    u8 pad18[2];
    u8 configuredVisibleRowCount;
    u8 configuredInitialChoice;
    u8 pad1c[4];
    u32 primaryTitleSelector;
    u32 secondaryTitleSelector;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0x4c - 0x39];
} NodeMenuListCreationConfigView;

typedef struct {
    u8 pad[6];
    u8 heightPixels;
    u8 pad7;
} NodeMenuWindowRectPrefixView;

typedef struct {
    u8 pad[0x15];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 auctionChoiceEnabled : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 scriptActionChoiceEnabled : 1;
} NodeMenuDefinitionFlagsPrefixView;

typedef struct {
    u8 pad[0x9c];
    u8 b0 : 1;
    u8 pad9d[4];
    u8 ba1;
} NodeMenuAuctionStatePrefixView;

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(u32);
} NodeMenuTaskContextPrefixView;

extern u8 *gWorldMap;

extern u32 Auction_GetSavedState(void);
extern void WorldMap_SetMenuButtonVisible(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Msg_GetString(s32, void *, void *);
extern u16 EventScript_GetSavedEventState(void);
extern u8 SaveData_GetByteVariable(u32);
extern u8 *Auction_GetAssignmentGroupData(s32);
extern s32 WorldMap_IsAreaEntryEnabled(u32);
extern s32 Obj_CreateListWindow(NodeMenuListCreationConfigView *, u8 *);
extern void Obj_DisableChoiceById(s32, u32);
extern s32 Language_GetLeadingByteOne(void);
extern void Obj_GetRectById(s32, NodeMenuWindowRectPrefixView *);
extern void Obj_TranslateById(s32, s32, s32);
extern void Obj_RequestOpenById(s32);
extern s32 Obj_GetStateById(s32);
extern void Obj_SetCurrentById(s32);
extern void Obj_ClearCurrentById(s32);
extern u32 Obj_GetChoiceIndexById(s32);
extern void Obj_CloseAndDestroy(NodeMenuTaskContextPrefixView *, s32 *, s32);
extern void WorldMap_RunScreenFade(NodeMenuTaskContextPrefixView *, u32);
extern void Scene_SetTableEntryThirdWord(u32, u32);
extern s32 EventScript_QueueSceneEntry(s32);
extern void WorldMap_ExitAndRequestScene(NodeMenuTaskContextPrefixView *, s32);
extern void WorldMap_ResetAuctions(void);
extern void WorldMap_RefreshAuctionLineup(u32);
extern void EventScript_PopQueuedScript(void);
extern void EventScript_Enqueue(s16);
extern s32 EventScript_LoadResourcesFromSavedSelection(s32);
extern u32 WorldMap_ProcessPendingActions(NodeMenuTaskContextPrefixView *, s32, s32);
extern void WorldMap_UpdateAuctionState(NodeMenuTaskContextPrefixView *);

void WorldMap_RunNodeMenu(NodeMenuTaskContextPrefixView *taskContext, u32 unused, NodeMenuDefinitionFlagsPrefixView *nodeDefinition)
{
    NodeMenuListCreationConfigView listConfiguration;
    s32 menuWindowId;
    NodeMenuWindowRectPrefixView menuRectangle;
    u32 savedEventState;
    s8 a;
    s8 b;
    s8 c;
    s8 scriptActionChoiceIndex;
    s8 auctionChoiceIndex;
    u8 *choiceListData;
    s32 r5;
    NodeMenuAuctionStatePrefixView *auctionState;
    u32 assignmentEventThreshold;
    s32 i;
    u8 *assignmentGroupData;
    s32 k;

    auctionState = (NodeMenuAuctionStatePrefixView *)Auction_GetSavedState();
    a = -1;
    choiceListData = gWorldMap + 0xb4;
    choiceListData += 0x8800;
    b = a;
    c = a;
    scriptActionChoiceIndex = a;
    auctionChoiceIndex = a;
    WorldMap_SetMenuButtonVisible(0);
    MI_CpuFill8(&listConfiguration, 0, 0x4c);
    listConfiguration.configuredWidthMode = 1;
    listConfiguration.configuredFrameStyle = 1;
    listConfiguration.b38 = 0x48;
    listConfiguration.configuredTransitionMode = 3;
    listConfiguration.placementOffsetX = 4;
    listConfiguration.secondaryTitleSelector = 0;
    listConfiguration.configuredListLayoutMode = 0;
    listConfiguration.placementOffsetY = 0;
    listConfiguration.configuredVisibleRowCount = 0;
    listConfiguration.placementCornerMode = 0;
    listConfiguration.primaryTitleSelector = 0;
    MI_CpuFill8(choiceListData, 0, 0x510);
    if (nodeDefinition->f1) {
        Msg_GetString(0x233e, choiceListData + 4 + listConfiguration.configuredVisibleRowCount * 4, choiceListData + 4 + 0x400);
        a = (s8)listConfiguration.configuredVisibleRowCount;
        listConfiguration.configuredVisibleRowCount++;
    }
    k = -1;
    if (nodeDefinition->f0) {
        Msg_GetString(k + 0x2340, choiceListData + 4 + listConfiguration.configuredVisibleRowCount * 4, choiceListData + 4 + 0x400);
        k = listConfiguration.configuredVisibleRowCount;
        b = (s8)k;
        listConfiguration.configuredVisibleRowCount = k + 1;
    }
    if (nodeDefinition->f3) {
        listConfiguration.primaryTitleSelector = 0;
        Msg_GetString(0x2341, choiceListData + 4 + listConfiguration.configuredVisibleRowCount * 4, choiceListData + 4 + 0x400);
        c = (s8)listConfiguration.configuredVisibleRowCount;
        listConfiguration.configuredVisibleRowCount++;
    }
    if (nodeDefinition->auctionChoiceEnabled) {
        savedEventState = EventScript_GetSavedEventState();
        r5 = SaveData_GetByteVariable(0x16);
        i = 0;
        goto lc;
    lb:
        assignmentGroupData = Auction_GetAssignmentGroupData(i);
        if (assignmentGroupData[0] != r5) goto ln;
        r5 = 0;
        if (assignmentGroupData[1] != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroupData[1]) != 0) r5 = 1;
        }
        assignmentEventThreshold = *(u16 *)(assignmentGroupData + 2);
        if (assignmentEventThreshold != 0) {
            if ((s32)savedEventState >= (s32)assignmentEventThreshold) r5 = 1;
        }
        if (r5 != 0) {
            Msg_GetString(0x2340, choiceListData + 4 + listConfiguration.configuredVisibleRowCount * 4, choiceListData + 4 + 0x400);
            auctionChoiceIndex = (s8)listConfiguration.configuredVisibleRowCount;
            listConfiguration.configuredVisibleRowCount++;
        }
        goto ld;
    ln:
        i++;
    lc:
        if (i < 8) goto lb;
    ld:;
    }
    if (nodeDefinition->scriptActionChoiceEnabled) {
        Msg_GetString(0x2390, choiceListData + 4 + listConfiguration.configuredVisibleRowCount * 4, choiceListData + 4 + 0x400);
        scriptActionChoiceIndex = (s8)listConfiguration.configuredVisibleRowCount;
        listConfiguration.configuredVisibleRowCount++;
    }
    listConfiguration.configuredInitialChoice = 0;
    choiceListData[0] = listConfiguration.configuredVisibleRowCount;
    menuWindowId = Obj_CreateListWindow(&listConfiguration, choiceListData);
    if (EventScript_GetSavedEventState() < 0x5a && k >= 0) Obj_DisableChoiceById(menuWindowId, k & 0xff);
    if (Language_GetLeadingByteOne() != 0 && k >= 0) Obj_DisableChoiceById(menuWindowId, k & 0xff);
    Obj_GetRectById(menuWindowId, &menuRectangle);
    Obj_TranslateById(menuWindowId, 0, (s16)(u16)(0x58 - (menuRectangle.heightPixels / 2)));
    Obj_RequestOpenById(menuWindowId);
    i = 1;
    tl1: if (Obj_GetStateById(menuWindowId) != 2) {
        taskContext->yieldCallback(i);
        goto tl1;
    }
    Obj_SetCurrentById(menuWindowId);
    r5 = 0;
    i = 1;
    for (;;) {
        if (Obj_GetStateById(menuWindowId) == 7) {
            r5 = 1;
            break;
        }
        if (Obj_GetStateById(menuWindowId) == 9) break;
        taskContext->yieldCallback(i);
    }
    Obj_ClearCurrentById(menuWindowId);
    i = Obj_GetChoiceIndexById(menuWindowId);
    Obj_CloseAndDestroy(taskContext, &menuWindowId, 0);
    if (r5 != 0) {
        if (a == i) {
            WorldMap_RunScreenFade(taskContext, 0x21);
            Scene_SetTableEntryThirdWord(4, 1);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(4));
        }
        if (b == i) {
            WorldMap_RunScreenFade(taskContext, 0x21);
            Scene_SetTableEntryThirdWord(4, 2);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(3));
        }
        if (c == i) {
            WorldMap_RunScreenFade(taskContext, 1);
            Scene_SetTableEntryThirdWord(4, 4);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(5));
        }
        if (auctionChoiceIndex == i) {
            WorldMap_RunScreenFade(taskContext, 1);
            if (auctionState->b0 == 0 && EventScript_GetSavedEventState() == 0x172) {
                WorldMap_ResetAuctions();
                auctionState->b0 = 1;
                auctionState->ba1 |= 8;
            }
            WorldMap_RefreshAuctionLineup(SaveData_GetByteVariable(0x16));
            Scene_SetTableEntryThirdWord(4, 3);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(2));
        }
        if (scriptActionChoiceIndex == i) {
            EventScript_QueueSceneEntry(0xd);
            EventScript_PopQueuedScript();
            EventScript_Enqueue(2);
            EventScript_LoadResourcesFromSavedSelection(1);
            WorldMap_ProcessPendingActions(taskContext, 0xd, 1);
            WorldMap_UpdateAuctionState(taskContext);
        }
    }
    WorldMap_SetMenuButtonVisible(1);
}
