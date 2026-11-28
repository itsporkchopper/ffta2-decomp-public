#include "event_script_scene_state.h"

extern s32 EventScript_GetSceneTransitionState(void);
extern void EventScript_SetSceneTransitionState(s32);
extern s32 Map_IsInitialized(void);
extern void EventScript_RequestSelectedMapAndEfxLoad(void);
extern s32 Scene_IsMapAndRequiredEfxReady(void);
extern void EventScript_InitializeLoadedMapAndEfx(void);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32);
extern void EventScript_BeginMapUnload(void);
extern s32 Map_IsUnloadedOrUninitialized(void);
extern s32 EventScript_GetTransitionResourceEntryId(void);
extern s32 SystemData_GetTable(s32);
extern void SystemData_LoadTable(s32, s32);
extern s32 SystemData_PollLoads(void);
extern void MenuWidget_StartEntryGroupDayCountdownThunk(s32, s32);
extern s32 SystemData_GetEntryResourceRecord(s32);
extern s32 SystemData_GetMenuEntryDefinition(s32);
extern void EventScript_ResetAndSelectSceneResources(s32, s32, s32);
extern void EventScript_GetTransitionQueuedScriptId(void);
extern void EventScript_Enqueue(void);
extern void SystemData_FreeTable(s32);
extern s32 Battle_IsRuntimeIdleOrSpriteRequestsPending(void);
extern void Scene_PauseBattleRuntimeTasks(void);
extern void Battle_DestroyContext(void);
extern void MapCursor_DisableGlobal(void);
extern void Map_ReleaseContext(void);
extern void Sound_UnloadCommonBanks(s32);
extern void Sound_RequestCommonBanks(s32);
extern s32 Map_IsContextMissing(void);
extern s32 Sound_FinishCommonBankLoads(s32);

s32 EventScript_ProcessSceneTransition(void)
{
    s32 a, b, h;
    switch (EventScript_GetSceneTransitionState()) {
    case 1:
        if (Map_IsInitialized() != 0) {
            EventScript_RequestSelectedMapAndEfxLoad();
            EventScript_SetSceneTransitionState(2);
        }
        break;
    case 2:
        if (Scene_IsMapAndRequiredEfxReady() != 0) {
            EventScript_InitializeLoadedMapAndEfx();
            EventScript_SetSceneTransitionState(3);
        }
        break;
    case 3:
        if (FileEntry_AreAllDone() != 0) {
            FileEntry_SetReadChunkSize(0x800);
            EventScript_SetSceneTransitionState(0);
        }
        break;
    case 4:
        EventScript_BeginMapUnload();
        EventScript_SetSceneTransitionState(5);
        break;
    case 5:
        if (Map_IsUnloadedOrUninitialized() != 0) {
            EventScript_SetSceneTransitionState(0);
        }
        break;
    case 7:
        if (EventScript_GetTransitionResourceEntryId() != 0) {
            if (SystemData_GetTable(10) == 0) {
                SystemData_LoadTable(10, 10 - 0xb);
                gEventScriptSceneTransitionAndResourceStateStorage.table10LoadedForTransition = 1;
            }
            if (SystemData_GetTable(11) == 0) {
                SystemData_LoadTable(11, 11 - 0xc);
                gEventScriptSceneTransitionAndResourceStateStorage.table11LoadedForTransition = 1;
            }
            EventScript_SetSceneTransitionState(8);
        } else {
            EventScript_SetSceneTransitionState(6);
        }
        break;
    case 8:
        if (SystemData_PollLoads() != 0) {
            h = EventScript_GetTransitionResourceEntryId();
            MenuWidget_StartEntryGroupDayCountdownThunk(h, 1);
            a = SystemData_GetEntryResourceRecord(h);
            b = SystemData_GetMenuEntryDefinition(h);
            EventScript_ResetAndSelectSceneResources(h, a, b);
            EventScript_GetTransitionQueuedScriptId();
            EventScript_Enqueue();
            if (gEventScriptSceneTransitionAndResourceStateStorage.table10LoadedForTransition != 0) {
                SystemData_FreeTable(10);
                gEventScriptSceneTransitionAndResourceStateStorage.table10LoadedForTransition = 0;
            }
            if (gEventScriptSceneTransitionAndResourceStateStorage.table11LoadedForTransition != 0) {
                SystemData_FreeTable(11);
                gEventScriptSceneTransitionAndResourceStateStorage.table11LoadedForTransition = 0;
            }
            EventScript_SetSceneTransitionState(6);
        }
        break;
    case 6:
        if (FileEntry_AreAllDone() != 0) {
            if (Battle_IsRuntimeIdleOrSpriteRequestsPending() != 0) {
                FileEntry_SetReadChunkSize(0x800);
                Scene_PauseBattleRuntimeTasks();
                Battle_DestroyContext();
                MapCursor_DisableGlobal();
                Map_ReleaseContext();
                Sound_UnloadCommonBanks(10);
                Sound_RequestCommonBanks(4);
                EventScript_SetSceneTransitionState(0xb);
            }
        }
        break;
    case 11:
        if (Map_IsContextMissing() != 0) {
            if (Sound_FinishCommonBankLoads(4) != 0) {
                EventScript_SetSceneTransitionState(0xc);
                return 3;
            }
        }
        break;
    }
    return 2;
}
