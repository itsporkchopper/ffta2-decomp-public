#include "auction_data.h"
#include "world_map_state.h"
#pragma opt_propagation off
#include "save_data.h"
#include "obj_window.h"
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
    u8 pad[0xc];
    void (*yieldCallback)(u32);
} NodeMenuTaskContextPrefixView;

extern WorldMapState *gWorldMap;

extern SaveAuctionState *Auction_GetSavedState(void);
extern void WorldMap_SetMenuButtonVisible(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Msg_GetString(s32, void *, void *);
extern u16 EventScript_GetSavedEventState(void);
extern u8 SaveData_GetByteVariable(u32);
extern s32 WorldMap_IsAreaEntryEnabled(u32);
extern s32 Obj_CreateListWindow(ObjListWindowCreateInfo *, ObjListWindowRowData *);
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
    ObjListWindowCreateInfo listConfiguration;
    s32 menuWindowId;
    NodeMenuWindowRectPrefixView menuRectangle;
    u32 savedEventState;
    s8 bit1ChoiceIndex;
    s8 bit0ChoiceIndex;
    s8 bit3ChoiceIndex;
    s8 scriptActionChoiceIndex;
    s8 auctionChoiceIndex;
    ObjListWindowRowData *choiceListData;
    s32 r5;
    SaveAuctionState *auctionState;
    u32 assignmentEventThreshold;
    s32 i;
    AuctionAssignmentGroupData *assignmentGroupData;
    s32 gatedChoiceIndex;

    auctionState = Auction_GetSavedState();
    bit1ChoiceIndex = -1;
    choiceListData = (ObjListWindowRowData *)gWorldMap->choiceListData;
    bit0ChoiceIndex = bit1ChoiceIndex;
    bit3ChoiceIndex = bit1ChoiceIndex;
    scriptActionChoiceIndex = bit1ChoiceIndex;
    auctionChoiceIndex = bit1ChoiceIndex;
    WorldMap_SetMenuButtonVisible(0);
    MI_CpuFill8(&listConfiguration, 0, 0x4c);
    listConfiguration.widthMode = 1;
    listConfiguration.frameStyle = 1;
    listConfiguration.minimumWidthPixels = 0x48;
    listConfiguration.transitionMode = 3;
    listConfiguration.xOffsetPixels = 4;
    listConfiguration.secondaryTitleSelector = 0;
    listConfiguration.listLayoutMode = 0;
    listConfiguration.yOffsetPixels = 0;
    listConfiguration.visibleRowCount = 0;
    listConfiguration.placementCornerMode = 0;
    listConfiguration.primaryTitleSelector = 0;
    MI_CpuFill8(choiceListData, 0, 0x510);
    if (nodeDefinition->f1) {
        Msg_GetString(0x233e, &choiceListData->primaryTexts[listConfiguration.visibleRowCount], &choiceListData->unk_404);
        bit1ChoiceIndex = (s8)listConfiguration.visibleRowCount;
        listConfiguration.visibleRowCount++;
    }
    gatedChoiceIndex = -1;
    if (nodeDefinition->f0) {
        Msg_GetString(gatedChoiceIndex + 0x2340, &choiceListData->primaryTexts[listConfiguration.visibleRowCount], &choiceListData->unk_404);
        gatedChoiceIndex = listConfiguration.visibleRowCount;
        bit0ChoiceIndex = (s8)gatedChoiceIndex;
        listConfiguration.visibleRowCount = gatedChoiceIndex + 1;
    }
    if (nodeDefinition->f3) {
        listConfiguration.primaryTitleSelector = 0;
        Msg_GetString(0x2341, &choiceListData->primaryTexts[listConfiguration.visibleRowCount], &choiceListData->unk_404);
        bit3ChoiceIndex = (s8)listConfiguration.visibleRowCount;
        listConfiguration.visibleRowCount++;
    }
    if (nodeDefinition->auctionChoiceEnabled) {
        savedEventState = EventScript_GetSavedEventState();
        r5 = SaveData_GetByteVariable(0x16);
        i = 0;
        goto lc;
    lb:
        assignmentGroupData = Auction_GetAssignmentGroupData(i);
        if (assignmentGroupData->areaId != r5) goto ln;
        r5 = 0;
        if (assignmentGroupData->requiredAreaId != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroupData->requiredAreaId) != 0) r5 = 1;
        }
        assignmentEventThreshold = assignmentGroupData->minEventState;
        if (assignmentEventThreshold != 0) {
            if ((s32)savedEventState >= (s32)assignmentEventThreshold) r5 = 1;
        }
        if (r5 != 0) {
            Msg_GetString(0x2340, &choiceListData->primaryTexts[listConfiguration.visibleRowCount], &choiceListData->unk_404);
            auctionChoiceIndex = (s8)listConfiguration.visibleRowCount;
            listConfiguration.visibleRowCount++;
        }
        goto ld;
    ln:
        i++;
    lc:
        if (i < 8) goto lb;
    ld:;
    }
    if (nodeDefinition->scriptActionChoiceEnabled) {
        Msg_GetString(0x2390, &choiceListData->primaryTexts[listConfiguration.visibleRowCount], &choiceListData->unk_404);
        scriptActionChoiceIndex = (s8)listConfiguration.visibleRowCount;
        listConfiguration.visibleRowCount++;
    }
    listConfiguration.initialChoice = 0;
    choiceListData->rowCount = listConfiguration.visibleRowCount;
    menuWindowId = Obj_CreateListWindow(&listConfiguration, choiceListData);
    if (EventScript_GetSavedEventState() < 0x5a && gatedChoiceIndex >= 0) Obj_DisableChoiceById(menuWindowId, gatedChoiceIndex & 0xff);
    if (Language_GetLeadingByteOne() != 0 && gatedChoiceIndex >= 0) Obj_DisableChoiceById(menuWindowId, gatedChoiceIndex & 0xff);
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
        if (bit1ChoiceIndex == i) {
            WorldMap_RunScreenFade(taskContext, 0x21);
            Scene_SetTableEntryThirdWord(4, 1);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(4));
        }
        if (bit0ChoiceIndex == i) {
            WorldMap_RunScreenFade(taskContext, 0x21);
            Scene_SetTableEntryThirdWord(4, 2);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(3));
        }
        if (bit3ChoiceIndex == i) {
            WorldMap_RunScreenFade(taskContext, 1);
            Scene_SetTableEntryThirdWord(4, 4);
            WorldMap_ExitAndRequestScene(taskContext, EventScript_QueueSceneEntry(5));
        }
        if (auctionChoiceIndex == i) {
            WorldMap_RunScreenFade(taskContext, 1);
            if (((u32)(auctionState->flagBytes[0] << 31) >> 31) == 0 && EventScript_GetSavedEventState() == 0x172) {
                WorldMap_ResetAuctions();
                auctionState->flagBytes[0] = (auctionState->flagBytes[0] & ~1) | 1;
                auctionState->flagBytes[5] |= 8;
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
