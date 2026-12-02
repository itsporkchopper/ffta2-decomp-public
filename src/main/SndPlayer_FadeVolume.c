#include "snd_player.h"

void SndPlayer_FadeVolume(SndPlayer *player, s32 fadeStepCount, s32 volumePercent)
{
    s32 volumeLevel = volumePercent * 127 / 100;
    s32 targetVolumeFx12;
    if (volumeLevel > 0x7f) {
        volumeLevel = 0x7f;
    }
    if (volumeLevel < 0) {
        volumeLevel = 0;
    }
    player->fadeStepsRemaining = fadeStepCount;
    targetVolumeFx12 = volumeLevel << 12;
    if (fadeStepCount == 0) {
        player->volumeFx12 = targetVolumeFx12;
        return;
    }
    player->fadeStepCount = fadeStepCount;
    player->fadeStartVolumeFx12 = player->volumeFx12;
    player->fadeTargetVolumeFx12 = targetVolumeFx12;
}
