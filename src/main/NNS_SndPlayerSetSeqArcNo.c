#include "types.h"

typedef struct {
    u8 pad[0x34];
    u16 f34;
    u16 pad36;
    u16 f38;
    u16 f3a;
} V;

void NNS_SndPlayerSetSeqArcNo(V **handle, u32 a, u32 b)
{
    if (((void *volatile *)handle)[0] == 0) {
        return;
    }
    handle[0]->f34 = 2;
    handle[0]->f38 = a;
    handle[0]->f3a = b;
}
