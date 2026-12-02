#include "event_script_task.h"
#include "event_script_context.h"
#include "battle_context.h"

typedef void (*WaitCallbackFunction)();
#include "save_data.h"

extern u32 gUiWindowSharedStatusLayoutResource;
extern u32 gUiWindowSharedHelpLayoutResource;
extern const char gEventScriptSceneLoadStatusLayoutNameStorage[];
extern const char gEventScriptSceneLoadHelpLayoutNameStorage[];
extern const char gEventScriptCommonLoadStatusLayoutNameStorage[];
extern const char gEventScriptCommonLoadHelpLayoutNameStorage[];

extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern s32 EventScript_IsThreadRunning(u32);
extern s32 EventAudio_GetPlayer(u32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
extern s32 SndPlayer_CopyArchiveView(s32, s32);
extern void EventAudio_SetPlayer(s32, s32);
extern s32 AudioStream_IsDrainComplete(void);
extern void AudioStream_Stop(void);
extern s32 AudioStream_GetVolumePercent(void);
extern s32 Sound_FinishCommonBankLoads(s32);
extern s32 WorldMap_IsMusicChangeCompleteThunk(void);
extern s32 EventScript_GetSceneMode(void);
extern void Unit_SaveAllBattleSlotDirections(void);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_GetTilePosition(s16 *, s32, s16 *);
extern void EventScript_SetSavedCursorTilePosition(u8, u8);
extern void Map_GetViewPosition(s16 *, s16 *);
extern void EventScript_SetSavedMapViewPosition(s16, s16);
extern void BattleMapObject_SnapshotTileAuxPlaybackOverrides(void);
extern void Scene_SetSharedUiMessageUnloadGate(s32);
extern void EventScript_TryMarkInputFadeOutTaskExitReady(void);
extern BattleContext *Battle_GetContext(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void Battle_ReleaseContextCreationGate(s32);
extern void EventScript_RemoveUnitsByMode(u32, u32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern s32 UnitActor_HasNoPendingMovementByUnit(u32);
extern void UnitActor_SyncPlacementAndDetachMovementPathByUnit(u32);
extern s32 EventScript_GetSceneTransitionState(void);
extern s32 Map_IsTextureAnimationDoneOrMissing(u32);
extern s32 SystemData_PollLoads(void);
extern s32 EventScript_PollSharedSubDisplayPreparation(void);
extern s32 EventScript_PollSceneResourceLoads(void);
extern void Scene_EnsureSharedWindowTextures(void);
extern s32 Scene_FinishSharedWindowTextureRebinding(void);
extern u32 UiLayout_Load(const char *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiWindow_CreateSharedWindows(s32);
extern s32 EventScript_IsSubDisplaySetupComplete(void);
extern u32 EventScript_GetEffectSignaledUnit(void);
extern s32 Wireless_GetOverlayResult(void);
extern void EventScript_SetWirelessOverlayResult(u32 result);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(u32);

void EventScript_UpdateTask(TaskRecord *task)
{
    EventScriptContext *context = task->context;
    s32 r;
    switch (context->state) {
    case 1:
        context->parentContext = 0;
        context->waitValue = 0;
        context->waitByte = 0;
        context->waitPredicate = 0;
        context->state = 0;
    case 0:
        r = EventScript_RunUntilYield(context);
        if (r == 0x2d || r == 0x2f) {
            if (context->task == (TaskRecord *)-1) return;
            EventScript_DestroyTask(context->task);
            return;
        }
        context->state = r;
        return;
    case 24:
        if (EventScript_GetOverlayLoadHandshakeState() == 2) context->state = 1;
        return;
    case 17:
        if (EventScript_IsThreadRunning(context->waitByte) == 0) context->state = 1;
        return;
    case 18:
        if (context->waitValue != 0) context->waitValue = context->waitValue - 1;
        if (context->waitValue == 0) context->state = 1;
        return;
    case 37:
        if (EventAudio_GetPlayer(context->waitValue) != 0) {
            if (SndPlayer_FinishArchiveLoad(EventAudio_GetPlayer(context->waitValue)) == 0) return;
            if (context->waitValue == 1) {
                EventAudio_SetPlayer(2, SndPlayer_CopyArchiveView(0xa, 1));
            }
            context->state = 1;
        } else {
            context->state = 1;
        }
        return;
    case 38:
        if (AudioStream_IsDrainComplete() == 0) return;
        AudioStream_Stop();
        context->state = 1;
        return;
    case 39:
        r = AudioStream_GetVolumePercent();
        if (context->waitByte == (u8)r) context->state = 1;
        return;
    case 40:
        if (Sound_FinishCommonBankLoads(context->waitValue) != 0) context->state = 1;
        return;
    case 41:
        if (WorldMap_IsMusicChangeCompleteThunk() != 0) context->state = 1;
        return;
    case 21: {
        EventScriptWaitPredicate waitPredicate = context->waitPredicate;
        WaitCallbackFunction completionCallback = (WaitCallbackFunction)context->waitValue;
        if (waitPredicate != 0) {
            if (waitPredicate() == 0) return;
            if (completionCallback != 0) completionCallback();
            context->state = 1;
        } else {
            if (completionCallback != 0) completionCallback();
            context->state = 1;
        }
        return;
    }
    case 20: {
        EventScriptWaitPredicate waitPredicate = context->waitPredicate;
        WaitCallbackFunction completionCallback = (WaitCallbackFunction)context->waitValue;
        if (waitPredicate != 0) {
            if (waitPredicate() == 0) return;
            if (completionCallback != 0) completionCallback(context->waitByte);
            context->state = 1;
        } else {
            if (completionCallback != 0) completionCallback(context->waitByte);
            context->state = 1;
        }
        return;
    }
    case 22:
        if (context->waitPredicate != 0) {
            if (context->waitPredicate(context->waitValue) != 0) context->state = 1;
        } else {
            context->state = 1;
        }
        return;
    case 23:
        if (context->waitPredicate != 0) {
            if (context->waitPredicate(context->waitValue) != 0) context->state = 1;
        } else {
            context->state = 1;
        }
        return;
    case 35:
        switch (EventScript_GetSceneMode()) {
        case 0:
            Unit_SaveAllBattleSlotDirections();
            MapCursor_SetSuspended(1);
            context->state = 1;
            return;
        case 0xe: {
            s16 tileX, tileY, viewX, viewY;
            MapCursor_GetTilePosition(&tileX, 0, &tileY);
            EventScript_SetSavedCursorTilePosition(tileX, tileY);
            Map_GetViewPosition(&viewX, &viewY);
            EventScript_SetSavedMapViewPosition(viewX, viewY);
            BattleMapObject_SnapshotTileAuxPlaybackOverrides();
            Scene_SetSharedUiMessageUnloadGate(0);
            if (context->task == (TaskRecord *)-1) return;
            EventScript_DestroyTask(context->task);
            return;
        }
        }
        return;
    case 36:
        if (EventScript_GetSceneMode() != 0) return;
        EventScript_TryMarkInputFadeOutTaskExitReady();
        context->state = 1;
        return;
    case 25:
        if (Battle_GetContext() != 0) {
            context->state = 1;
            return;
        }
        Battle_ReleaseContextCreationGate(SaveData_GetSecondaryBlockThunk()->controlFlags.bit10);
        return;
    case 30:
        if (context->waitPredicate != 0) {
            if (context->waitPredicate() == 0) return;
            EventScript_RemoveUnitsByMode(context->waitValue, context->waitByte);
            context->state = 1;
        } else {
            context->state = 1;
        }
        return;
    case 28:
        if (((volatile EventScriptContext *)context)->waitValue == 0) {
            if (Battle_GetContext() == 0) r = 1;
            else r = UnitActor_AreAllQueuesEmpty((u8 *)&Battle_GetContext()->actorManager);
            if (r != 0) context->state = 1;
        } else {
            if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, context->waitValue) == 0) return;
            if (context->waitByte == 2) UnitActor_CopyDirectionAndPlacementToBattleSlot(context->waitValue);
            context->state = 1;
        }
        return;
    case 29: {
        u32 unit = context->waitValue;
        if (unit == 0) return;
        if (UnitActor_HasNoPendingMovementByUnit(unit) == 0) return;
        UnitActor_SyncPlacementAndDetachMovementPathByUnit(unit);
        UnitActor_CopyDirectionAndPlacementToBattleSlot(unit);
        context->state = 1;
        return;
    }
    case 19:
        if (context->childFinished == 0) return;
        if (context->childTask != 0) Task_Kill(context->childTask);
        context->state = 1;
        return;
    case 26:
        if (EventScript_GetSceneTransitionState() == 0) context->state = 1;
        return;
    case 27:
        if (Map_IsTextureAnimationDoneOrMissing(context->waitByte) != 0) context->state = 1;
        return;
    case 32:
        if (SystemData_PollLoads() == 0) return;
        if (Sound_FinishCommonBankLoads(2) != 0) context->state = 1;
        return;
    case 31:
        switch (context->waitByte) {
        case 0:
            if (EventScript_PollSharedSubDisplayPreparation() != 0) context->waitByte = 1;
            return;
        case 1:
            if (EventScript_PollSceneResourceLoads() == 0) return;
            Scene_EnsureSharedWindowTextures();
            context->waitByte = 2;
            return;
        case 2:
            if (Scene_FinishSharedWindowTextureRebinding() == 0) return;
            if (gUiWindowSharedStatusLayoutResource == 0) gUiWindowSharedStatusLayoutResource = UiLayout_Load(gEventScriptSceneLoadStatusLayoutNameStorage, 2);
            if (gUiWindowSharedHelpLayoutResource == 0) gUiWindowSharedHelpLayoutResource = UiLayout_Load(gEventScriptSceneLoadHelpLayoutNameStorage, 2);
            context->waitByte = 3;
            return;
        case 3:
            if (UiResource_AreLoadsComplete() == 0) return;
            UiWindow_CreateSharedWindows(0);
            context->state = 1;
            return;
        }
        break;
    case 33:
        switch (context->waitByte) {
        case 0:
            if (EventScript_IsSubDisplaySetupComplete() != 0) context->waitByte = 1;
            return;
        case 1:
            if (SystemData_PollLoads() == 0) return;
            if (Sound_FinishCommonBankLoads(2) == 0) return;
            Scene_EnsureSharedWindowTextures();
            context->waitByte = 2;
            return;
        case 2:
            if (Scene_FinishSharedWindowTextureRebinding() == 0) return;
            if (gUiWindowSharedStatusLayoutResource == 0) gUiWindowSharedStatusLayoutResource = UiLayout_Load(gEventScriptCommonLoadStatusLayoutNameStorage, 2);
            if (gUiWindowSharedHelpLayoutResource == 0) gUiWindowSharedHelpLayoutResource = UiLayout_Load(gEventScriptCommonLoadHelpLayoutNameStorage, 2);
            context->waitByte = 3;
            return;
        case 3:
            if (UiResource_AreLoadsComplete() == 0) return;
            UiWindow_CreateSharedWindows(0);
            context->state = 1;
            return;
        }
        break;
    case 34:
        if (context->waitValue != 0) {
            if (context->waitValue == EventScript_GetEffectSignaledUnit()) context->state = 1;
        } else {
            context->state = 1;
        }
        return;
    case 42:
        if (context->waitPredicate != 0) {
            if (context->waitPredicate() != 0) context->state = 1;
        } else {
            context->state = 1;
        }
        return;
    case 43: {
        s32 wirelessResult = Wireless_GetOverlayResult();
        if (wirelessResult == 0) return;
        EventScript_SetWirelessOverlayResult((u32)wirelessResult);
        context->state = 1;
        return;
    }
    case 44:
        if (FileEntry_AreAllDone() == 0) return;
        FileEntry_SetReadChunkSize(context->waitValue);
        context->state = 1;
        return;
    }
}
