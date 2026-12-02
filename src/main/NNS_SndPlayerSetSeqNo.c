#include "types.h"

typedef struct {
    u8 pad[0x34];
    u16 f34;
    u16 pad36;
    u16 f38;
    u16 f3a;
} V;

void NNS_SndPlayerSetSeqNo(V **handle, u32 seqNo)
{
    if (((void *volatile *)handle)[0] == 0) {
        return;
    }
    handle[0]->f34 = 1;
    handle[0]->f38 = seqNo;
}
