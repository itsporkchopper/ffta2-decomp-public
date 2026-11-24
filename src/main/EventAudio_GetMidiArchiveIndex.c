#include "types.h"
typedef struct { s32 f[8]; } G;
extern G gEventArchiveIndices;
s32 EventAudio_GetMidiArchiveIndex(void)
{
    return gEventArchiveIndices.f[3];
}
