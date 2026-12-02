#include "snd_player.h"

extern u32 NNS_SndPlayerStopSeq(u32 *, u32);

void SndPlayer_Stop(SndPlayer *player)
{
    player->volumeFx12 = 0;
    player->fadeStepsRemaining = 0;
    player->appliedVolumeFx12 = 0;
    NNS_SndPlayerStopSeq((u32 *)&player->sequenceHandle, 0);
}
