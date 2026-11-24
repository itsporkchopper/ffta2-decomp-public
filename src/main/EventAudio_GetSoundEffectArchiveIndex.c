#include "types.h"
typedef struct { s32 f[8]; } G;
extern G gEventArchiveIndices;
s32 EventAudio_GetSoundEffectArchiveIndex(void)
{
    return gEventArchiveIndices.f[4];
}
