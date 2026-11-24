#include "types.h"

typedef struct G { u8 pad[0x8470]; void *p8470; } G;
extern G *gWorldMap;
extern void *EventAudio_LoadMidi(u32 a);
extern s32 SndPlayer_FinishArchiveLoad(void *a);
extern void SndPlayer_Start(void *a, u32 b);

void WorldMap_LoadAndStartMusic(u32 *a, u32 b)
{
    if (gWorldMap->p8470 == 0) {
        gWorldMap->p8470 = EventAudio_LoadMidi(b);
        for (;;) {
            if (SndPlayer_FinishArchiveLoad(gWorldMap->p8470) != 0) break;
            ((void (*)(u32))a[3])(1);
        }
    }
    SndPlayer_Start(gWorldMap->p8470, 0);
}
