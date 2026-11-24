#include "types.h"

typedef struct G { u8 pad[0x8470]; void *musicPlayer; } G;
extern G *gWorldMap;
extern void SndPlayer_FadeVolume(void *a, u32 b, u32 c);
extern void SndPlayer_UnloadArchive(void *a);

void WorldMap_FadeOutAndUnloadMusic(u32 *task, u32 duration)
{
    if (gWorldMap->musicPlayer == 0) return;
    SndPlayer_FadeVolume(gWorldMap->musicPlayer, duration, 0);
    ((void (*)(u32))task[3])(duration);
    SndPlayer_UnloadArchive(gWorldMap->musicPlayer);
    gWorldMap->musicPlayer = 0;
}
