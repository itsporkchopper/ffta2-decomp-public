#include "types.h"

typedef struct {
    u8 pad0[0x12];
    char archiveName[0x18];
    u8 sequenceNumber;
    u32 player;
    u8 lo : 1;
    u8 vol : 7;
} S;
extern const char gEfxAudioBattleCommonArchiveTag[], gEfxAudioMenuCommonArchiveTag[], gEfxAudioEventArchivePlaybackTag[], gEfxAudioSumnArchivePlaybackTag[];
extern s32 SndPlayer_FinishArchiveLoad(void);
extern void SndPlayer_FadeVolume(u32, s32, s32);
extern void SndPlayer_Start(u32, s32);
extern s32 strstr(char *, const char *);
extern void Sound_SetBattleEffectVolumePercent(s32);
extern void Sound_PlayBattleEffect(s32);
extern void Sound_SetMenuEffectVolumePercent(s32);
extern void Sound_PlayMenuEffect(s32);
extern u32 EventAudio_GetPlayer(s32);
extern u32 DualScreen3D_GetAudioPlayer(void);

void EfxAudio_PlaySoundEvent(void *a, S *descriptor)
{
    if (descriptor->player != 0 && SndPlayer_FinishArchiveLoad() != 0) {
        SndPlayer_FadeVolume(descriptor->player, 0, 100 - descriptor->vol);
        SndPlayer_Start(descriptor->player, descriptor->sequenceNumber - 1);
        return;
    }
    if (strstr(descriptor->archiveName, gEfxAudioBattleCommonArchiveTag) != 0) {
        Sound_SetBattleEffectVolumePercent(100 - descriptor->vol);
        Sound_PlayBattleEffect(descriptor->sequenceNumber - 1);
        return;
    }
    if (strstr(descriptor->archiveName, gEfxAudioMenuCommonArchiveTag) != 0) {
        Sound_SetMenuEffectVolumePercent(100 - descriptor->vol);
        Sound_PlayMenuEffect(descriptor->sequenceNumber - 1);
        return;
    }
    if (strstr(descriptor->archiveName, gEfxAudioEventArchivePlaybackTag) != 0) {
        u32 player = EventAudio_GetPlayer(1);
        if (player == 0) return;
        SndPlayer_Start(player, descriptor->sequenceNumber - 1);
        return;
    }
    if (strstr(descriptor->archiveName, gEfxAudioSumnArchivePlaybackTag) == 0) return;
    if (DualScreen3D_GetAudioPlayer() == 0) return;
    Sound_SetBattleEffectVolumePercent(100 - descriptor->vol);
    SndPlayer_Start(DualScreen3D_GetAudioPlayer(), descriptor->sequenceNumber - 1);
}
