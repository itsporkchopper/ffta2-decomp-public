#include "save_data.h"

typedef struct {
    s32 a;
    s32 b;
} EventScriptSequenceRequest;

typedef struct {
    u8 marker;
    u8 secondaryByte;
    u16 recordHalfword;
} EventScriptTaskIndexRecord;

typedef struct {
    u8 presentationState;
    EventScriptTaskIndexRecord taskIndices[20];
} EventScriptPresentationAndTaskIndexStorage;

typedef char EventScriptPresentationStorageSizeCheck[
    (sizeof(EventScriptPresentationAndTaskIndexStorage) == 0x52) ? 1 : -1
];

EventScriptPresentationAndTaskIndexStorage gEventScriptScenePresentationState;

extern s32 MsgGroup_GetLoadState(s32 groupNumber);
extern void Msg_LoadGroup(s32 heapId, s32 groupNumber, s32 fromFront);
extern s32 MsgGroup_PollAllPendingLoads(void);
extern s32 SaveData_GetSelectedMessageIndex(void);
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u16 messageId);
extern s32 MenuGraphics_PollLowerSubDisplayTextTransition(void);
extern void MsgGroup_Unload(s32 groupNumber);
extern s32 MenuGraphics_PollUnitResourcePreload(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void BattleVisual_StartUnitPresentationTask(s32 a, s32 b);
extern s32 BattleVisual_IsPresentationTaskIdle(void);
extern void MI_CpuFill8(void *d, s32 v, u32 n);
extern void Battle_ReleaseCurrentActionList();
extern void UiWindow_CreateGameOverSequenceIfAbsent();
extern void UiWindow_IsGameOverSequenceAbsent();
extern u16 EventScript_GetSceneResourceEntryId(void);
extern void Battle_AssignEntryAndInitializeSlotValues(u16 entryId);
extern void Battle_RenumberUnits();
extern void SaveData_SetByteVariable(u32 variableIndex, s32 value);
extern void UiWindow_CreateTimedBattleStartSequenceIfAbsent(EventScriptSequenceRequest *l);
extern void UiWindow_IsTimedBattleStartSequenceAbsent();
extern void UiWindow_CreateEntryTitleSequenceIfAbsent(EventScriptSequenceRequest *sequenceArguments);
extern void UiWindow_IsEntryTitleSequenceAbsent();
extern void UiWindow_CreateBattleStartBannerSequenceIfAbsent(EventScriptSequenceRequest *sequenceArguments);
extern void UiWindow_IsBattleStartBannerSequenceAbsent();
extern s32 EventScript_GetEntryDataHeaderValue(s32 headerValueSelector);
extern void UiWindow_CreateBattleStartTextSequenceIfAbsent(EventScriptSequenceRequest *sequenceArguments);
extern void UiWindow_IsBattleStartTextSequenceAbsentForSceneMode();
extern void UiWindow_CreateMessageIndexSelectionWindowIfAbsent(EventScriptSequenceRequest *sequenceArguments);
extern void UiWindow_IsMessageIndexSelectionWindowAbsent();
extern s32 EventScript_GetSceneCheckResult();
extern void Battle_ResetMarkedRosterUnitState();
extern void UiWindow_CreateBattleClearSequence(EventScriptSequenceRequest *sequenceArguments);
extern void UiWindow_IsBattleClearSequenceAbsent();
extern void UiWindow_SetEntryUnitGrowthResultsFlowMode(s32 a, s32 b);
extern void UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent(s32 entryId, SaveSceneEntryParameters *sceneEntryParameters);
extern void UiWindow_IsEntryUnitGrowthResultsFlowAbsent();
extern void EventScript_NoopUnitPreloadStart();

s32 EventScript_PollLowerSubDisplayMessagePresentation(void)
{
    switch (gEventScriptScenePresentationState.presentationState) {
    case 0:
        if (MsgGroup_GetLoadState(0xf) == 0) {
            Msg_LoadGroup(5, 0xf, 1);
            gEventScriptScenePresentationState.presentationState = 1;
        } else {
            gEventScriptScenePresentationState.presentationState = 2;
        }
        break;
    case 1:
        if (MsgGroup_PollAllPendingLoads() != 0) {
            gEventScriptScenePresentationState.presentationState = 2;
        }
        break;
    case 2:
        MenuGraphics_StartLowerSubDisplayTextTransition(SaveData_GetSelectedMessageIndex() + 0x298 + 0x3800);
        gEventScriptScenePresentationState.presentationState = 3;
        break;
    case 3:
        if (MenuGraphics_PollLowerSubDisplayTextTransition() == 2) {
            MsgGroup_Unload(0xf);
            gEventScriptScenePresentationState.presentationState = 4;
            return 1;
        }
        break;
    }
    return 0;
}

s32 EventScript_PollUnitPreloadAndPresentation(void)
{
    SaveSecondaryBlock *r;

    switch (gEventScriptScenePresentationState.presentationState) {
    case 0:
        if (MenuGraphics_PollUnitResourcePreload() != 0) {
            r = SaveData_GetSecondaryBlockThunk();
            r->controlFlags.unitPresentationRecorded = 0;
            BattleVisual_StartUnitPresentationTask(1, 0);
            gEventScriptScenePresentationState.presentationState = 1;
        }
        break;
    case 1:
        if (BattleVisual_IsPresentationTaskIdle() != 0) {
            gEventScriptScenePresentationState.presentationState = 2;
            return 1;
        }
        break;
    }
    return 0;
}

#pragma opt_propagation off
void *EventScript_BeginSceneModeSequence(u32 sceneMode)
{
    EventScriptSequenceRequest sequenceRequest;
    SaveSecondaryBlock *secondaryBlock;
    s32 q;
    u32 id;

    MI_CpuFill8(&sequenceRequest, 0, 8);
    switch (sceneMode) {
    case 15:
        Battle_ReleaseCurrentActionList();
        UiWindow_CreateGameOverSequenceIfAbsent();
        return (void *)UiWindow_IsGameOverSequenceAbsent;
    case 1:
        Battle_AssignEntryAndInitializeSlotValues(
            EventScript_GetSceneResourceEntryId());
        Battle_RenumberUnits();
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState == 0) {
            u16 byteVariableId;
            byteVariableId = 0x195;
            goto cond;
        body:
            SaveData_SetByteVariable(byteVariableId, 0);
            byteVariableId++;
        cond:
            if (byteVariableId <= 0x1a6) goto body;
        }
        return 0;
    case 8:
        UiWindow_CreateTimedBattleStartSequenceIfAbsent(&sequenceRequest);
        return (void *)UiWindow_IsTimedBattleStartSequenceAbsent;
    case 3:
        sequenceRequest.b = EventScript_GetSceneResourceEntryId();
        UiWindow_CreateEntryTitleSequenceIfAbsent(&sequenceRequest);
        return (void *)UiWindow_IsEntryTitleSequenceAbsent;
    case 4:
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState != 0) {
            if (SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartBannerRequested == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartBannerRequested = 1;
        UiWindow_CreateBattleStartBannerSequenceIfAbsent(&sequenceRequest);
        return (void *)UiWindow_IsBattleStartBannerSequenceAbsent;
    case 5:
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState != 0) {
            if (SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartTextRequested == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartTextRequested = 1;
        sequenceRequest.a = EventScript_GetEntryDataHeaderValue(3);
        UiWindow_CreateBattleStartTextSequenceIfAbsent(&sequenceRequest);
        return (void *)UiWindow_IsBattleStartTextSequenceAbsentForSceneMode;
    case 6:
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState != 0) {
            if (SaveData_GetSecondaryBlockThunk()->controlFlags.bit13 == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->controlFlags.bit13 = 1;
        UiWindow_CreateMessageIndexSelectionWindowIfAbsent(&sequenceRequest);
        return (void *)UiWindow_IsMessageIndexSelectionWindowAbsent;
    case 7:
        Battle_ReleaseCurrentActionList();
        if (EventScript_GetSceneCheckResult() == 2) {
            Battle_ResetMarkedRosterUnitState();
        }
        q = EventScript_GetSceneCheckResult() == 1 ? 0 : (q = 0, 1);
        sequenceRequest.a = q;
        UiWindow_CreateBattleClearSequence(&sequenceRequest);
        return (void *)UiWindow_IsBattleClearSequenceAbsent;
    case 10:
        secondaryBlock = SaveData_GetSecondaryBlockThunk();
        id = 0;
        q = EventScript_GetSceneResourceEntryId();
        Battle_ReleaseCurrentActionList();
        UiWindow_SetEntryUnitGrowthResultsFlowMode(q, EventScript_GetSceneCheckResult() == 1 ? 1 : 0);
        UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent(q, &secondaryBlock->sceneEntryParameters);
        return (void *)UiWindow_IsEntryUnitGrowthResultsFlowAbsent;
    case 11:
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState != 0) {
            if (SaveData_GetSecondaryBlockThunk()->controlFlags.bit13 == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->controlFlags.bit13 = 1;
        gEventScriptScenePresentationState.presentationState = 0;
        return (void *)EventScript_PollLowerSubDisplayMessagePresentation;
    case 13:
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState != 0) {
            if (SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded == 0) return 0;
        }
        gEventScriptScenePresentationState.presentationState = 0;
        EventScript_NoopUnitPreloadStart();
        return (void *)EventScript_PollUnitPreloadAndPresentation;
    default:
        return 0;
    }
}
#pragma opt_propagation reset

// linker-alias: gEventScriptScenePresentationStateUnreferencedStorage gEventScriptScenePresentationState 1 .bss
// linker-alias: gEventScriptFirstTaskRecordMarker gEventScriptScenePresentationState 2 .bss
// linker-alias: gEventScriptTaskIndexRecordByteOne gEventScriptScenePresentationState 3 .bss
// linker-alias: gEventScriptTaskIndexRecordTailStorage gEventScriptScenePresentationState 4 .bss
