#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern void *EventAudio_LoadMidi(u32 midiEntryId);
extern s32 SndPlayer_FinishArchiveLoad(void *player);
extern void SndPlayer_Start(void *player, u32 sequenceId);

void WorldMap_LoadAndStartMusic(u32 *task, u32 midiId)
{
    if (gWorldMap->backgroundSoundPlayer == 0) {
        gWorldMap->backgroundSoundPlayer = EventAudio_LoadMidi(midiId);
        for (;;) {
            if (SndPlayer_FinishArchiveLoad(gWorldMap->backgroundSoundPlayer) != 0) break;
            ((void (*)(u32))task[3])(1);
        }
    }
    SndPlayer_Start(gWorldMap->backgroundSoundPlayer, 0);
}
