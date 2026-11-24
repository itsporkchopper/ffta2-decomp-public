#include "types.h"

extern u32 gEfxAudioArchiveReleaseFinished;

u32 EfxAudio_IsArchiveReleaseFinished(void)
{
    return gEfxAudioArchiveReleaseFinished;
}
