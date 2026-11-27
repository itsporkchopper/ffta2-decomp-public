#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G data_02131b50;
extern void SndPlayer_UnloadArchive(u32);
void EventAudio_UnloadTemporarySoundEffectArchive(void)
{
    if (data_02131b50.f4 != 0) SndPlayer_UnloadArchive(data_02131b50.f4);
    data_02131b50.f4 = 0;
}
