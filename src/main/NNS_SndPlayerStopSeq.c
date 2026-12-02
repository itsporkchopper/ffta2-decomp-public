#include "types.h"

extern u32 NNSi_SndPlayerStopSeq(u32 seqPlayer, u32 flag);

u32 NNS_SndPlayerStopSeq(u32 *handle, u32 stopFlag)
{
    return NNSi_SndPlayerStopSeq(handle[0], stopFlag);
}
