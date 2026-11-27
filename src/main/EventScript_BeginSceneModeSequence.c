#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 pad : 8;
    u32 f8 : 1;
    s32 f9 : 1;
    u32 f10 : 1;
    s32 f11 : 1;
    s32 f12 : 1;
    s32 f13 : 1;
} B;
typedef struct { s32 a; s32 b; } L;

extern u8 gEventScriptScenePresentationState;
extern void MI_CpuFill8(void *d, s32 v, u32 n);
extern void Battle_ReleaseCurrentActionList();
extern void UiWindow_CreateGameOverSequenceIfAbsent();
extern void UiWindow_IsGameOverSequenceAbsent();
extern s32 EventScript_GetSceneResourceEntryId();
extern void Battle_AssignEntryAndInitializeSlotValues();
extern void Battle_RenumberUnits();
extern B *SaveData_GetSecondaryBlockThunk(void);
extern void SaveData_SetByteVariable(u32 a, s32 b);
extern void UiWindow_CreateTimedBattleStartSequenceIfAbsent(L *l);
extern void UiWindow_IsTimedBattleStartSequenceAbsent();
extern void UiWindow_CreateEntryTitleSequenceIfAbsent(L *l);
extern void UiWindow_IsEntryTitleSequenceAbsent();
extern void UiWindow_CreateBattleStartBannerSequenceIfAbsent(L *l);
extern void UiWindow_IsBattleStartBannerSequenceAbsent();
extern s32 EventScript_GetEntryDataHeaderValue(s32 a);
extern void UiWindow_CreateBattleStartTextSequenceIfAbsent(L *l);
extern void UiWindow_IsBattleStartTextSequenceAbsentForSceneMode();
extern void UiWindow_CreateMessageIndexSelectionWindowIfAbsent(L *l);
extern void UiWindow_IsMessageIndexSelectionWindowAbsent();
extern s32 EventScript_GetSceneCheckResult();
extern void Battle_ResetMarkedRosterUnitState();
extern void UiWindow_CreateBattleClearSequence(L *l);
extern void UiWindow_IsBattleClearSequenceAbsent();
extern void UiWindow_SetEntryUnitGrowthResultsFlowMode(s32 a, s32 b);
extern void UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent(s32 a, u8 *b);
extern void UiWindow_IsEntryUnitGrowthResultsFlowAbsent();
extern void EventScript_PollLowerSubDisplayMessagePresentation();
extern void EventScript_NoopUnitPreloadStart();
extern void EventScript_PollUnitPreloadAndPresentation();

void *EventScript_BeginSceneModeSequence(u32 c)
{
    L l;
    B *b;
    s32 q;
    u32 id;
    

    MI_CpuFill8(&l, 0, 8);
    switch (c) {
    case 15:
        Battle_ReleaseCurrentActionList();
        UiWindow_CreateGameOverSequenceIfAbsent();
        return (void *)UiWindow_IsGameOverSequenceAbsent;
    case 1:
        EventScript_GetSceneResourceEntryId();
        Battle_AssignEntryAndInitializeSlotValues();
        Battle_RenumberUnits();
        if (SaveData_GetSecondaryBlockThunk()->f9 == 0) {
            u16 k;
            k = 0x195;
            goto cond;
        body:
            SaveData_SetByteVariable(k, 0);
            k++;
        cond:
            if (k <= 0x1a6) goto body;
        }
        return 0;
    case 8:
        UiWindow_CreateTimedBattleStartSequenceIfAbsent(&l);
        return (void *)UiWindow_IsTimedBattleStartSequenceAbsent;
    case 3:
        l.b = EventScript_GetSceneResourceEntryId();
        UiWindow_CreateEntryTitleSequenceIfAbsent(&l);
        return (void *)UiWindow_IsEntryTitleSequenceAbsent;
    case 4:
        if (SaveData_GetSecondaryBlockThunk()->f9 != 0) {
            if (SaveData_GetSecondaryBlockThunk()->f11 == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->f11 = 1;
        UiWindow_CreateBattleStartBannerSequenceIfAbsent(&l);
        return (void *)UiWindow_IsBattleStartBannerSequenceAbsent;
    case 5:
        if (SaveData_GetSecondaryBlockThunk()->f9 != 0) {
            if (SaveData_GetSecondaryBlockThunk()->f12 == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->f12 = 1;
        l.a = EventScript_GetEntryDataHeaderValue(3);
        UiWindow_CreateBattleStartTextSequenceIfAbsent(&l);
        return (void *)UiWindow_IsBattleStartTextSequenceAbsentForSceneMode;
    case 6:
        if (SaveData_GetSecondaryBlockThunk()->f9 != 0) {
            if (SaveData_GetSecondaryBlockThunk()->f13 == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->f13 = 1;
        UiWindow_CreateMessageIndexSelectionWindowIfAbsent(&l);
        return (void *)UiWindow_IsMessageIndexSelectionWindowAbsent;
    case 7:
        Battle_ReleaseCurrentActionList();
        if (EventScript_GetSceneCheckResult() == 2) {
            Battle_ResetMarkedRosterUnitState();
        }
        q = EventScript_GetSceneCheckResult() == 1 ? 0 : (q = 0, 1);
        l.a = q;
        UiWindow_CreateBattleClearSequence(&l);
        return (void *)UiWindow_IsBattleClearSequenceAbsent;
    case 10:
        b = SaveData_GetSecondaryBlockThunk();
        id = 0;
        q = EventScript_GetSceneResourceEntryId();
        Battle_ReleaseCurrentActionList();
        UiWindow_SetEntryUnitGrowthResultsFlowMode(q, EventScript_GetSceneCheckResult() == 1 ? 1 : 0);
        UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent(q, (u8 *)b + 0x13a0);
        return (void *)UiWindow_IsEntryUnitGrowthResultsFlowAbsent;
    case 11:
        if (SaveData_GetSecondaryBlockThunk()->f9 != 0) {
            if (SaveData_GetSecondaryBlockThunk()->f13 == 0) return 0;
        }
        SaveData_GetSecondaryBlockThunk()->f13 = 1;
        gEventScriptScenePresentationState = 0;
        return (void *)EventScript_PollLowerSubDisplayMessagePresentation;
    case 13:
        if (SaveData_GetSecondaryBlockThunk()->f9 != 0) {
            if (SaveData_GetSecondaryBlockThunk()->f8 == 0) return 0;
        }
        gEventScriptScenePresentationState = 0;
        EventScript_NoopUnitPreloadStart();
        return (void *)EventScript_PollUnitPreloadAndPresentation;
    default:
        return 0;
    }
}
