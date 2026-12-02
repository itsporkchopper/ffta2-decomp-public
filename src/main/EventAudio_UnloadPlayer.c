#include "snd_player.h"

extern u32 EventAudio_GetPlayer(u32 playerIndex);
extern void EventAudio_SetPlayer(u32 playerIndex, u32 playerAddress);
extern void SndPlayer_ReleaseArchiveView(SndPlayer *player);

void EventAudio_UnloadPlayer(s32 playerIndex)
{
    SndPlayer *player = (SndPlayer *)EventAudio_GetPlayer(playerIndex);
    if (player != 0) {
        SndPlayer_UnloadArchive(player);
        EventAudio_SetPlayer(playerIndex, 0);
    }
    if (playerIndex == 1) {
        player = (SndPlayer *)EventAudio_GetPlayer(2);
        if (player != 0) {
            SndPlayer_ReleaseArchiveView(player);
            EventAudio_SetPlayer(2, 0);
        }
    }
}
