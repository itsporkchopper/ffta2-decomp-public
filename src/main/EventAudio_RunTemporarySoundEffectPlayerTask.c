#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern G gBattleVisualUnitPresentationTask;
extern const char gEventAudioTemporaryEffectArchivePathStorage[];
extern s32 Sound_HasCommonBank(s32);
extern void Sound_UnloadCommonBanks(s32);
extern void Sound_RequestCommonBanks(s32);
extern s32 Sound_FinishCommonBankLoads(s32);
extern u32 EventAudio_GetSoundEffectArchiveIndex(void);
extern u32 SndPlayer_LoadPackedArchive(u32, const char *, u32, u32);
extern s32 SndPlayer_FinishArchiveLoad(u32);
void EventAudio_RunTemporarySoundEffectPlayerTask(T *t)
{
    s32 r4 = Sound_HasCommonBank(2);
    u32 h;
    if (r4 != 0) Sound_UnloadCommonBanks(2);
    h = SndPlayer_LoadPackedArchive(EventAudio_GetSoundEffectArchiveIndex(), gEventAudioTemporaryEffectArchivePathStorage, 0x29, 1);
    goto c1;
b1:
    t->f0c(1);
c1:
    if (SndPlayer_FinishArchiveLoad(h) == 0) goto b1;
    gBattleVisualUnitPresentationTask.f4 = h;
    goto c2;
b2:
    t->f0c(1);
c2:
    if (gBattleVisualUnitPresentationTask.f4 != 0) goto b2;
    if (r4 != 0) {
        Sound_RequestCommonBanks(2);
        goto c3;
b3:
        t->f0c(1);
c3:
        if (Sound_FinishCommonBankLoads(2) == 0) goto b3;
    }
    gBattleVisualUnitPresentationTask.f8 = 0;
}
