#include "types.h"

typedef struct {
    u8 pad0[0xa8];
    s32 volumeFx12;
    s32 appliedVolumeFx12;
    s32 fadeStepsRemaining;
    u8 padb4[0x10];
} S;

extern S gSndPlayers[];

S *SndPlayer_ResetVolume(s32 slotIndex)
{
    S *player = &gSndPlayers[slotIndex];
    player->volumeFx12 = 0x7f000;
    player->fadeStepsRemaining = 0;
    player->appliedVolumeFx12 = 0;
    return player;
}
