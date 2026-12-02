#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern void SndPlayer_FadeVolume(void *a, u32 b, u32 c);
extern void SndPlayer_UnloadArchive(void *player);

void WorldMap_FadeOutAndUnloadMusic(u32 *task, u32 duration)
{
    if (gWorldMap->backgroundSoundPlayer == 0) return;
    SndPlayer_FadeVolume(gWorldMap->backgroundSoundPlayer, duration, 0);
    ((void (*)(u32))task[3])(duration);
    SndPlayer_UnloadArchive(gWorldMap->backgroundSoundPlayer);
    gWorldMap->backgroundSoundPlayer = 0;
}
