#include "snd_player.h"

void SndPlayer_ReleaseArchiveView(SndPlayer *player)
{
    SndPlayer_UnloadArchive(player);
}
