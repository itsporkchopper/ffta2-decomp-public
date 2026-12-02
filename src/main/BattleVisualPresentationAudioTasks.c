#include "types.h"

typedef struct {
    u8 pad[8];
    u32 argument;
    void (*yieldCallback)(s32);
} BattleVisualTask;

typedef struct {
    BattleVisualTask *unitPresentationTask;
    u32 loadedSoundEffectPlayer;
    BattleVisualTask *temporarySoundEffectPlayerTask;
} BattleVisualTaskState;

// linker-alias: gEventAudioTemporarySoundEffectPlayer gBattleVisualUnitPresentationTask 4 .bss
// linker-alias: gEventAudioTemporarySoundEffectPlayerTask gBattleVisualUnitPresentationTask 8 .bss
BattleVisualTaskState gBattleVisualUnitPresentationTask;

extern const char gEventAudioTemporaryEffectArchivePathStorage[];

extern void BattleVisual_RunUnitPresentationSequence(void *);
extern void *Task_Create(u32, void *, u32, u32);
extern s32 Sound_HasCommonBank(s32);
extern void Sound_UnloadCommonBanks(s32);
extern void Sound_RequestCommonBanks(s32);
extern s32 Sound_FinishCommonBankLoads(s32);
extern u32 EventAudio_GetSoundEffectArchiveIndex(void);
extern u32 SndPlayer_LoadPackedArchive(u32, const char *, u32, u32);
extern s32 SndPlayer_FinishArchiveLoad(u32);
extern void SndPlayer_UnloadArchive(u32);

void BattleVisual_StartUnitPresentationTask(u32 a, u32 b);

void BattleVisual_RunUnitPresentationTask(void *self)
{
    BattleVisual_RunUnitPresentationSequence(self);
    gBattleVisualUnitPresentationTask.unitPresentationTask = 0;
}

void BattleVisual_StartUnitPresentation(u32 a)
{
    BattleVisual_StartUnitPresentationTask(a, 0);
}

void BattleVisual_StartUnitPresentationTask(u32 a, u32 b)
{
    gBattleVisualUnitPresentationTask.unitPresentationTask = Task_Create(5, BattleVisual_RunUnitPresentationTask, 0x2000, 0xa9);
    gBattleVisualUnitPresentationTask.unitPresentationTask->argument = (a != 0 ? 1 : 0) | (b != 0 ? 2 : 0);
}

BOOL BattleVisual_IsPresentationTaskIdle(void)
{
    return gBattleVisualUnitPresentationTask.unitPresentationTask == 0;
}

void EventAudio_RunTemporarySoundEffectPlayerTask(BattleVisualTask *task)
{
    s32 r4 = Sound_HasCommonBank(2);
    u32 h;
    if (r4 != 0) Sound_UnloadCommonBanks(2);
    h = SndPlayer_LoadPackedArchive(EventAudio_GetSoundEffectArchiveIndex(), gEventAudioTemporaryEffectArchivePathStorage, 0x29, 1);
    goto c1;
b1:
    task->yieldCallback(1);
c1:
    if (SndPlayer_FinishArchiveLoad(h) == 0) goto b1;
    gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer = h;
    goto c2;
b2:
    task->yieldCallback(1);
c2:
    if (gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer != 0) goto b2;
    if (r4 != 0) {
        Sound_RequestCommonBanks(2);
        goto c3;
b3:
        task->yieldCallback(1);
c3:
        if (Sound_FinishCommonBankLoads(2) == 0) goto b3;
    }
    gBattleVisualUnitPresentationTask.temporarySoundEffectPlayerTask = 0;
}

void EventAudio_StartTemporarySoundEffectPlayerTask(void)
{
    gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer = 0;
    gBattleVisualUnitPresentationTask.temporarySoundEffectPlayerTask = Task_Create(5, EventAudio_RunTemporarySoundEffectPlayerTask, 0x2000, 0xa9);
}

BOOL EventAudio_IsTemporarySoundEffectPlayerLoaded(void)
{
    return gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer != 0;
}

u32 EventAudio_GetLoadedSoundEffectPlayer(void)
{
    return gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer;
}

void EventAudio_UnloadTemporarySoundEffectArchive(void)
{
    if (gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer != 0) SndPlayer_UnloadArchive(gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer);
    gBattleVisualUnitPresentationTask.loadedSoundEffectPlayer = 0;
}

BOOL EventAudio_IsTemporarySoundEffectPlayerTaskIdle(void)
{
    return gBattleVisualUnitPresentationTask.temporarySoundEffectPlayerTask == 0;
}
