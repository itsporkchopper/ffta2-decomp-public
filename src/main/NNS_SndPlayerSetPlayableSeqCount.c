#include "types.h"

typedef struct {
    u32 playableSeqCount;
    u32 f4;
    u8 pad[0x1c];
} PlayerEntry;

extern PlayerEntry gNnsPlayerPlayableSequenceCountView[];

void NNS_SndPlayerSetPlayableSeqCount(u32 playerIndex, u32 playableSeqCount)
{
    gNnsPlayerPlayableSequenceCountView[playerIndex].playableSeqCount = (u16)playableSeqCount;
}
