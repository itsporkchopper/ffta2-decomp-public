#pragma opt_strength_reduction off
#include "types.h"

typedef struct E { u8 pad[0x48]; } E;
extern E gEfxAudioArchiveCache[4];
extern void EfxAudio_ClearArchiveRecord(E *e);

void EfxAudio_ResetArchiveCache(void)
{
    s32 i = 0;
    goto test;
body:
    EfxAudio_ClearArchiveRecord(&gEfxAudioArchiveCache[i]);
    i++;
test:
    if (i < 4) goto body;
}
