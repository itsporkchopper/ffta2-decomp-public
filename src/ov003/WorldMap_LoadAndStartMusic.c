#include "types.h"

typedef struct G { u8 pad[0x8470]; void *musicPlayer; } G;
extern G *gWorldMap;
extern void *EventAudio_LoadMidi(u32 a);
extern s32 SndPlayer_FinishArchiveLoad(void *a);
extern void SndPlayer_Start(void *a, u32 b);

void WorldMap_LoadAndStartMusic(u32 *task, u32 midiId)
{
    if (gWorldMap->musicPlayer == 0) {
        gWorldMap->musicPlayer = EventAudio_LoadMidi(midiId);
        for (;;) {
            if (SndPlayer_FinishArchiveLoad(gWorldMap->musicPlayer) != 0) break;
            ((void (*)(u32))task[3])(1);
        }
    }
    SndPlayer_Start(gWorldMap->musicPlayer, 0);
}
