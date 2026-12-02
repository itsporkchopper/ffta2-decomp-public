#include "types.h"

extern void NnsSeqPlayer_ReleaseState(u32 state);

void NNSi_SndPlayerFreeSeqPlayer(u32 seqPlayer)
{
    NnsSeqPlayer_ReleaseState(seqPlayer);
}
