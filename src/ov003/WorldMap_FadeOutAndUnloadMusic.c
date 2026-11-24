#include "types.h"

typedef struct G { u8 pad[0x8470]; void *p8470; } G;
extern G *gWorldMap;
extern void SndPlayer_FadeVolume(void *a, u32 b, u32 c);
extern void SndPlayer_UnloadArchive(void *a);

void WorldMap_FadeOutAndUnloadMusic(u32 *a, u32 b)
{
    if (gWorldMap->p8470 == 0) return;
    SndPlayer_FadeVolume(gWorldMap->p8470, b, 0);
    ((void (*)(u32))a[3])(b);
    SndPlayer_UnloadArchive(gWorldMap->p8470);
    gWorldMap->p8470 = 0;
}
