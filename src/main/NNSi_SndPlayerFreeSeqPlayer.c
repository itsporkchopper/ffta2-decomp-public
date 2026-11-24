#include "types.h"

extern void NnsSeqPlayer_ReleaseState(u32 a);

void NNSi_SndPlayerFreeSeqPlayer(u32 a)
{
    NnsSeqPlayer_ReleaseState(a);
}
