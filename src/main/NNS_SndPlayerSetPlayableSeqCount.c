#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad[0x1c];
} E;

extern E data_0212423c[];

void NNS_SndPlayerSetPlayableSeqCount(u32 i, u32 v)
{
    data_0212423c[i].f0 = (u16)v;
}
