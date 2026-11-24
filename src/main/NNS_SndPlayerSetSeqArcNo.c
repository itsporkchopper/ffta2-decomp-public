#include "types.h"

typedef struct {
    u8 pad[0x34];
    u16 f34;
    u16 pad36;
    u16 f38;
    u16 f3a;
} V;

void NNS_SndPlayerSetSeqArcNo(V **p, u32 a, u32 b)
{
    if (((void *volatile *)p)[0] == 0) {
        return;
    }
    p[0]->f34 = 2;
    p[0]->f38 = a;
    p[0]->f3a = b;
}
