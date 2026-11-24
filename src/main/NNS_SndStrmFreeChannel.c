#include "types.h"
typedef struct S { u8 pad[0x44]; u32 f44; u32 f48; } S;
extern void NNS_SndUnlockChannel(u32 a);
void NNS_SndStrmFreeChannel(S *s)
{
    if (s->f44 == 0) return;
    NNS_SndUnlockChannel(s->f44);
    s->f44 = 0;
    s->f48 = 0;
}
