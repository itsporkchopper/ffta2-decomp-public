#include "types.h"

typedef s32 (*Fn)();
typedef void (*Vf)();
typedef struct {
    u32 f0;
    s32 f4;
    u32 f8;
    u8 fc;
    u8 fd;
    u8 pe[0xe];
    Fn f1c;
} T;
typedef struct { u8 pad[8]; T *f8; } A;
typedef struct { u32 p0 : 10; s32 f10 : 1; } F;

extern u32 gUiWindowSharedStatusLayoutResource;
extern u32 gUiWindowSharedHelpLayoutResource;
extern const char gEventScriptSceneLoadStatusLayoutNameStorage[];
extern const char gEventScriptSceneLoadHelpLayoutNameStorage[];
extern const char gEventScriptCommonLoadStatusLayoutNameStorage[];
extern const char gEventScriptCommonLoadHelpLayoutNameStorage[];

extern s32 EventScript_RunUntilYield(T *);
extern void EventScript_DestroyTask(s32);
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
extern u8 *Battle_GetContext(void);
extern F *SaveData_GetSecondaryBlockThunk(void);
extern void Battle_ReleaseContextCreationGate(s32);
extern void EventScript_RemoveUnitsByMode(u32, u32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern s32 UnitActor_HasNoPendingMovementByUnit(u32);
extern void UnitActor_SyncPlacementAndDetachMovementPathByUnit(u32);
extern void Task_Kill(u32);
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
extern void EventScript_SetWirelessOverlayResult(void);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(u32);

void EventScript_UpdateTask(A *a)
{
    T *t = a->f8;
    s32 r;
    switch (t->fd) {
    case 1:
        t->f0 = 0;
        t->f8 = 0;
        t->fc = 0;
        t->f1c = 0;
        t->fd = 0;
    case 0:
        r = EventScript_RunUntilYield(t);
        if (r == 0x2d || r == 0x2f) {
            if (t->f4 == -1) return;
            EventScript_DestroyTask(t->f4);
            return;
        }
        t->fd = r;
        return;
    case 24:
        if (EventScript_GetOverlayLoadHandshakeState() == 2) t->fd = 1;
        return;
    case 17:
        if (EventScript_IsThreadRunning(t->fc) == 0) t->fd = 1;
        return;
    case 18:
        if (t->f8 != 0) t->f8 = t->f8 - 1;
        if (t->f8 == 0) t->fd = 1;
        return;
    case 37:
        if (EventAudio_GetPlayer(t->f8) != 0) {
            if (SndPlayer_FinishArchiveLoad(EventAudio_GetPlayer(t->f8)) == 0) return;
            if (t->f8 == 1) {
                EventAudio_SetPlayer(2, SndPlayer_CopyArchiveView(0xa, 1));
            }
            t->fd = 1;
        } else {
            t->fd = 1;
        }
        return;
    case 38:
        if (AudioStream_IsDrainComplete() == 0) return;
        AudioStream_Stop();
        t->fd = 1;
        return;
    case 39:
        r = AudioStream_GetVolumePercent();
        if (t->fc == (u8)r) t->fd = 1;
        return;
    case 40:
        if (Sound_FinishCommonBankLoads(t->f8) != 0) t->fd = 1;
        return;
    case 41:
        if (WorldMap_IsMusicChangeCompleteThunk() != 0) t->fd = 1;
        return;
    case 21: {
        Fn fn = t->f1c;
        Vf cb = (Vf)t->f8;
        if (fn != 0) {
            if (fn() == 0) return;
            if (cb != 0) cb();
            t->fd = 1;
        } else {
            if (cb != 0) cb();
            t->fd = 1;
        }
        return;
    }
    case 20: {
        Fn fn = t->f1c;
        Vf cb = (Vf)t->f8;
        if (fn != 0) {
            if (fn() == 0) return;
            if (cb != 0) cb(t->fc);
            t->fd = 1;
        } else {
            if (cb != 0) cb(t->fc);
            t->fd = 1;
        }
        return;
    }
    case 22:
        if (t->f1c != 0) {
            if (t->f1c(t->f8) != 0) t->fd = 1;
        } else {
            t->fd = 1;
        }
        return;
    case 23:
        if (t->f1c != 0) {
            if (t->f1c(t->f8) != 0) t->fd = 1;
        } else {
            t->fd = 1;
        }
        return;
    case 35:
        switch (EventScript_GetSceneMode()) {
        case 0:
            Unit_SaveAllBattleSlotDirections();
            MapCursor_SetSuspended(1);
            t->fd = 1;
            return;
        case 0xe: {
            s16 s6, s4, s2, s0;
            MapCursor_GetTilePosition(&s6, 0, &s4);
            EventScript_SetSavedCursorTilePosition(s6, s4);
            Map_GetViewPosition(&s2, &s0);
            EventScript_SetSavedMapViewPosition(s2, s0);
            BattleMapObject_SnapshotTileAuxPlaybackOverrides();
            Scene_SetSharedUiMessageUnloadGate(0);
            if (t->f4 == -1) return;
            EventScript_DestroyTask(t->f4);
            return;
        }
        }
        return;
    case 36:
        if (EventScript_GetSceneMode() != 0) return;
        EventScript_TryMarkInputFadeOutTaskExitReady();
        t->fd = 1;
        return;
    case 25:
        if (Battle_GetContext() != 0) {
            t->fd = 1;
            return;
        }
        Battle_ReleaseContextCreationGate(SaveData_GetSecondaryBlockThunk()->f10);
        return;
    case 30:
        if (t->f1c != 0) {
            if (t->f1c() == 0) return;
            EventScript_RemoveUnitsByMode(t->f8, t->fc);
            t->fd = 1;
        } else {
            t->fd = 1;
        }
        return;
    case 28:
        if (((volatile T *)t)->f8 == 0) {
            if (Battle_GetContext() == 0) r = 1;
            else r = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
            if (r != 0) t->fd = 1;
        } else {
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, t->f8) == 0) return;
            if (t->fc == 2) UnitActor_CopyDirectionAndPlacementToBattleSlot(t->f8);
            t->fd = 1;
        }
        return;
    case 29: {
        u32 p = t->f8;
        if (p == 0) return;
        if (UnitActor_HasNoPendingMovementByUnit(p) == 0) return;
        UnitActor_SyncPlacementAndDetachMovementPathByUnit(p);
        UnitActor_CopyDirectionAndPlacementToBattleSlot(p);
        t->fd = 1;
        return;
    }
    case 19:
        if (t->fc == 0) return;
        if (t->f8 != 0) Task_Kill(t->f8);
        t->fd = 1;
        return;
    case 26:
        if (EventScript_GetSceneTransitionState() == 0) t->fd = 1;
        return;
    case 27:
        if (Map_IsTextureAnimationDoneOrMissing(t->fc) != 0) t->fd = 1;
        return;
    case 32:
        if (SystemData_PollLoads() == 0) return;
        if (Sound_FinishCommonBankLoads(2) != 0) t->fd = 1;
        return;
    case 31:
        switch (t->fc) {
        case 0:
            if (EventScript_PollSharedSubDisplayPreparation() != 0) t->fc = 1;
            return;
        case 1:
            if (EventScript_PollSceneResourceLoads() == 0) return;
            Scene_EnsureSharedWindowTextures();
            t->fc = 2;
            return;
        case 2:
            if (Scene_FinishSharedWindowTextureRebinding() == 0) return;
            if (gUiWindowSharedStatusLayoutResource == 0) gUiWindowSharedStatusLayoutResource = UiLayout_Load(gEventScriptSceneLoadStatusLayoutNameStorage, 2);
            if (gUiWindowSharedHelpLayoutResource == 0) gUiWindowSharedHelpLayoutResource = UiLayout_Load(gEventScriptSceneLoadHelpLayoutNameStorage, 2);
            t->fc = 3;
            return;
        case 3:
            if (UiResource_AreLoadsComplete() == 0) return;
            UiWindow_CreateSharedWindows(0);
            t->fd = 1;
            return;
        }
        break;
    case 33:
        switch (t->fc) {
        case 0:
            if (EventScript_IsSubDisplaySetupComplete() != 0) t->fc = 1;
            return;
        case 1:
            if (SystemData_PollLoads() == 0) return;
            if (Sound_FinishCommonBankLoads(2) == 0) return;
            Scene_EnsureSharedWindowTextures();
            t->fc = 2;
            return;
        case 2:
            if (Scene_FinishSharedWindowTextureRebinding() == 0) return;
            if (gUiWindowSharedStatusLayoutResource == 0) gUiWindowSharedStatusLayoutResource = UiLayout_Load(gEventScriptCommonLoadStatusLayoutNameStorage, 2);
            if (gUiWindowSharedHelpLayoutResource == 0) gUiWindowSharedHelpLayoutResource = UiLayout_Load(gEventScriptCommonLoadHelpLayoutNameStorage, 2);
            t->fc = 3;
            return;
        case 3:
            if (UiResource_AreLoadsComplete() == 0) return;
            UiWindow_CreateSharedWindows(0);
            t->fd = 1;
            return;
        }
        break;
    case 34:
        if (t->f8 != 0) {
            if (t->f8 == EventScript_GetEffectSignaledUnit()) t->fd = 1;
        } else {
            t->fd = 1;
        }
        return;
    case 42:
        if (t->f1c != 0) {
            if (t->f1c() != 0) t->fd = 1;
        } else {
            t->fd = 1;
        }
        return;
    case 43:
        if (Wireless_GetOverlayResult() == 0) return;
        EventScript_SetWirelessOverlayResult();
        t->fd = 1;
        return;
    case 44:
        if (FileEntry_AreAllDone() == 0) return;
        FileEntry_SetReadChunkSize(t->f8);
        t->fd = 1;
        return;
    }
}
