#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad[0x1c];
} E;

extern E gNnsPlayerPlayableSequenceCountView[];

void NNS_SndPlayerSetPlayableSeqCount(u32 i, u32 v)
{
    gNnsPlayerPlayableSequenceCountView[i].f0 = (u16)v;
}
