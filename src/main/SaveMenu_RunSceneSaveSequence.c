#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct P { u8 pad[0xf]; u8 f0f; } P;

extern void Scene_GetRuntimeTaskTable(void);
extern u32 EventScript_GetSavedEventFileIndexThunk(void);
extern s32 Obj_RunMessageChoicePrompt(T *t, u32 a);
extern s32 SaveMenu_GetExtraSceneSaveConfirmationFlag(void);
extern s32 FileEntry_AreAllDone(void);
extern s32 Battle_IsRuntimeIdleOrSpriteRequestsPending(void);
extern void EventScript_SetSavedEventFileIndexThunk(u32 a);
extern u32 *SaveData_GetSecondaryBlockThunk(void);
extern u8 *Battle_GetContext(void);
extern void SaveData_UpdateSavedBattleSlotIndexForUnit(u32 a);
extern void Map_GetViewPosition(s16 *a, s16 *b);
extern void EventScript_SetSavedMapViewPosition(s32 a, s32 b);
extern void BattleMapObject_SnapshotTileAuxPlaybackOverrides(void);
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_FadeVolumePercent(u32 a, u32 b);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_RequestDrain(void);
extern s32 AudioStream_IsDrainComplete(void);
extern void AudioStream_Stop(void);
extern s32 SaveMenu_WriteSlotTwoWithResultMessage(T *t);
extern void EventScript_ReleaseResourcesAndResetSelection(u32 a);
extern void EventScript_LoadResourcesFromSavedSelection(u32 a);
extern void EventScript_Enqueue(u32 a);
extern P *SaveData_GetSceneLoadParameters(void);
extern void EventAudio_PlayStream(u32 a, u32 b);

s32 SaveMenu_RunSceneSaveSequence(T *t)
{
    s16 pr[2];
    u32 r4;
    s32 r;
    u32 *p;

    Scene_GetRuntimeTaskTable();
    r4 = EventScript_GetSavedEventFileIndexThunk();
    r = Obj_RunMessageChoicePrompt(t, 0x90bd);
    if (r != 0) return r;
    if (SaveMenu_GetExtraSceneSaveConfirmationFlag() != 0) {
        r = Obj_RunMessageChoicePrompt(t, 0x90c1);
        if (r != 0) return r;
    }
    for (;;) {
        if (FileEntry_AreAllDone() != 0 && Battle_IsRuntimeIdleOrSpriteRequestsPending() != 0) break;
        t->f0c(1);
    }
    EventScript_SetSavedEventFileIndexThunk(0x28);
    p = SaveData_GetSecondaryBlockThunk();
    *p |= 0x200;
    SaveData_UpdateSavedBattleSlotIndexForUnit(*(u32 *)(Battle_GetContext() + 0xc918));
    Map_GetViewPosition(&pr[1], &pr[0]);
    EventScript_SetSavedMapViewPosition(pr[1], pr[0]);
    BattleMapObject_SnapshotTileAuxPlaybackOverrides();
    if (EventAudio_IsStreamActive() != 0) {
        AudioStream_FadeVolumePercent(0x20, 0);
        for (;;) {
            if (AudioStream_GetVolumePercent() == 0) break;
            t->f0c(1);
        }
        AudioStream_RequestDrain();
        for (;;) {
            if (AudioStream_IsDrainComplete() != 0) break;
            t->f0c(1);
        }
        AudioStream_Stop();
    }
    t->f0c(1);
    r = SaveMenu_WriteSlotTwoWithResultMessage(t);
    t->f0c(1);
    p = SaveData_GetSecondaryBlockThunk();
    *p &= ~0x200;
    if (r == 0) {
        EventScript_ReleaseResourcesAndResetSelection(0);
        EventScript_SetSavedEventFileIndexThunk(0x28);
        EventScript_LoadResourcesFromSavedSelection(0);
        EventScript_Enqueue(2);
    } else {
        EventScript_SetSavedEventFileIndexThunk(r4);
        t->f0c(1);
        EventAudio_PlayStream(SaveData_GetSceneLoadParameters()->f0f, 0x64);
    }
    return r;
}
