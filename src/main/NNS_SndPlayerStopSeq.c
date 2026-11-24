#include "types.h"

extern u32 NNSi_SndPlayerStopSeq(u32 a, u32 b);

u32 NNS_SndPlayerStopSeq(u32 *p, u32 b)
{
    return NNSi_SndPlayerStopSeq(p[0], b);
}
