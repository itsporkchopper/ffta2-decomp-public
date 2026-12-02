#include "efx_timed_event.h"
#include "snd_player.h"

extern const char gEfxAudioBattleCommonArchiveTag[], gEfxAudioMenuCommonArchiveTag[], gEfxAudioEventArchivePlaybackTag[], gEfxAudioSumnArchivePlaybackTag[];
extern s32 strstr(char *, const char *);
extern void Sound_SetBattleEffectVolumePercent(s32);
extern void Sound_PlayBattleEffect(u32 soundId);
extern void Sound_SetMenuEffectVolumePercent(s32);
extern void Sound_PlayMenuEffect(s32);
extern u32 EventAudio_GetPlayer(s32);
extern u32 DualScreen3D_GetAudioPlayer(void);

void EfxAudio_PlaySoundEvent(void *unused, EfxTimedEventRecord *event, s32 unusedSerial,
    s32 unusedPreviousPlaybackTick, s32 unusedPlaybackTimeFx12)
{
    SndPlayer *archivePlayer = event->archivePlayer;
    if (archivePlayer != 0 && SndPlayer_FinishArchiveLoad(archivePlayer) != 0) {
        SndPlayer_FadeVolume(event->archivePlayer, 0, 100 - event->volumeCutPercent);
        SndPlayer_Start(event->archivePlayer, event->sequenceNumber - 1);
        return;
    }
    if (strstr(event->archiveName, gEfxAudioBattleCommonArchiveTag) != 0) {
        Sound_SetBattleEffectVolumePercent(100 - event->volumeCutPercent);
        Sound_PlayBattleEffect(event->sequenceNumber - 1);
        return;
    }
    if (strstr(event->archiveName, gEfxAudioMenuCommonArchiveTag) != 0) {
        Sound_SetMenuEffectVolumePercent(100 - event->volumeCutPercent);
        Sound_PlayMenuEffect(event->sequenceNumber - 1);
        return;
    }
    if (strstr(event->archiveName, gEfxAudioEventArchivePlaybackTag) != 0) {
        SndPlayer *player = (SndPlayer *)EventAudio_GetPlayer(1);
        if (player == 0) return;
        SndPlayer_Start(player, event->sequenceNumber - 1);
        return;
    }
    if (strstr(event->archiveName, gEfxAudioSumnArchivePlaybackTag) == 0) return;
    if (DualScreen3D_GetAudioPlayer() == 0) return;
    Sound_SetBattleEffectVolumePercent(100 - event->volumeCutPercent);
    SndPlayer_Start((SndPlayer *)DualScreen3D_GetAudioPlayer(), event->sequenceNumber - 1);
}
