#include "types.h"
extern u32 gNnsCurrentSoundArchive;
u32 NNS_SndArcSetCurrent(u32 v)
{
    u32 old = gNnsCurrentSoundArchive;
    gNnsCurrentSoundArchive = v;
    return old;
}
