#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u8 f1c[0x10];
    u8 f2c;
} Ch;

extern void NnsSeqPlayer_ForceStopSequence(Ch *c);
extern void NNSi_SndFaderSet(void *p, u32 a, u32 b);
extern void NnsSeqPlayer_SetPriority(Ch *c, u32 a);

void NNSi_SndPlayerStopSeq(Ch *c, u32 flag)
{
    if (c == 0 || c->f2c == 0) {
        return;
    }
    if (flag == 0) {
        NnsSeqPlayer_ForceStopSequence(c);
        return;
    }
    NNSi_SndFaderSet(c->f1c, 0, flag);
    NnsSeqPlayer_SetPriority(c, 0);
    c->f2c = 2;
}
