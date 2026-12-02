#include "snd_player.h"

extern u32 EventAudio_GetPlayer(u32 playerIndex);

s32 EventAudio_StopPlayer(s32 playerIndex)
{
    SndPlayer *player = (SndPlayer *)EventAudio_GetPlayer(playerIndex);
    if (player == 0) return 0;
    SndPlayer_Stop(player);
    return 1;
}
