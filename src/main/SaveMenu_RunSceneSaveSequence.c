#include "scene_runtime_tasks.h"
#include "battle_context.h"
#include "save_data.h"
typedef struct SaveSceneTaskView { u8 pad[0xc]; void (*yieldCallback)(u32); } SaveSceneTaskView;

extern u16 EventScript_GetSavedEventFileIndexThunk(void);
extern s32 Obj_RunMessageChoicePrompt(SaveSceneTaskView *task, u32 messageId);
extern s32 SaveMenu_GetExtraSceneSaveConfirmationFlag(void);
extern s32 FileEntry_AreAllDone(void);
extern s32 Battle_IsRuntimeIdleOrSpriteRequestsPending(void);
extern void EventScript_SetSavedEventFileIndexThunk(u16 eventFileIndex);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern BattleContext *Battle_GetContext(void);
extern void SaveData_UpdateSavedBattleSlotIndexForUnit(u32 unit);
extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern void EventScript_SetSavedMapViewPosition(s32 viewX, s32 viewY);
extern void BattleMapObject_SnapshotTileAuxPlaybackOverrides(void);
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_FadeVolumePercent(u32 stepCount, u32 targetPercent);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_RequestDrain(void);
extern s32 AudioStream_IsDrainComplete(void);
extern void AudioStream_Stop(void);
extern s32 SaveMenu_WriteSlotTwoWithResultMessage(SaveSceneTaskView *task);
extern void EventScript_ReleaseResourcesAndResetSelection(u32 clearSavedSelection);
extern void EventScript_LoadResourcesFromSavedSelection(u32 selectionMode);
extern void EventScript_Enqueue(u32 scriptId);
extern u8 *SaveData_GetSceneLoadParameters(void);
extern void EventAudio_PlayStream(u32 a, u32 targetPercent);

s32 SaveMenu_RunSceneSaveSequence(SaveSceneTaskView *task)
{
    s16 mapViewPosition[2];
    u16 savedEventFileIndex;
    s32 result;
    SaveSecondaryBlock *secondaryBlock;

    Scene_GetRuntimeTaskTable();
    savedEventFileIndex = EventScript_GetSavedEventFileIndexThunk();
    result = Obj_RunMessageChoicePrompt(task, 0x90bd);
    if (result != 0) return result;
    if (SaveMenu_GetExtraSceneSaveConfirmationFlag() != 0) {
        result = Obj_RunMessageChoicePrompt(task, 0x90c1);
        if (result != 0) return result;
    }
    for (;;) {
        if (FileEntry_AreAllDone() != 0 && Battle_IsRuntimeIdleOrSpriteRequestsPending() != 0) break;
        task->yieldCallback(1);
    }
    EventScript_SetSavedEventFileIndexThunk(0x28);
    secondaryBlock = SaveData_GetSecondaryBlockThunk();
    secondaryBlock->controlFlags.preserveSavedState = 1;
    SaveData_UpdateSavedBattleSlotIndexForUnit(Battle_GetContext()->currentUnit);
    Map_GetViewPosition(&mapViewPosition[1], &mapViewPosition[0]);
    EventScript_SetSavedMapViewPosition(mapViewPosition[1], mapViewPosition[0]);
    BattleMapObject_SnapshotTileAuxPlaybackOverrides();
    if (EventAudio_IsStreamActive() != 0) {
        AudioStream_FadeVolumePercent(0x20, 0);
        for (;;) {
            if (AudioStream_GetVolumePercent() == 0) break;
            task->yieldCallback(1);
        }
        AudioStream_RequestDrain();
        for (;;) {
            if (AudioStream_IsDrainComplete() != 0) break;
            task->yieldCallback(1);
        }
        AudioStream_Stop();
    }
    task->yieldCallback(1);
    result = SaveMenu_WriteSlotTwoWithResultMessage(task);
    task->yieldCallback(1);
    secondaryBlock = SaveData_GetSecondaryBlockThunk();
    secondaryBlock->controlFlags.preserveSavedState = 0;
    if (result == 0) {
        EventScript_ReleaseResourcesAndResetSelection(0);
        EventScript_SetSavedEventFileIndexThunk(0x28);
        EventScript_LoadResourcesFromSavedSelection(0);
        EventScript_Enqueue(2);
    } else {
        EventScript_SetSavedEventFileIndexThunk(savedEventFileIndex);
        task->yieldCallback(1);
        EventAudio_PlayStream(((SaveSceneLoadParameters *)SaveData_GetSceneLoadParameters())->streamId, 0x64);
    }
    return result;
}
