#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u8 f1c[0x10];
    u8 pad2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 pad30[4];
    u16 f34;
    u8 pad36[8];
    u16 f3e;
    u8 f40;
    u8 f41;
} Ch;

extern void NNSi_SndFaderInit(void *p);
extern void NNSi_SndFaderSet(void *p, u32 a, u32 b);

void NnsSeqPlayer_InitState(Ch *c)
{
    c->f2e = 0;
    c->f2d = 0;
    c->f2f = 0;
    c->f34 = 0;
    c->f3e = 0;
    c->f40 = 0x7f;
    c->f41 = 0x7f;
    NNSi_SndFaderInit(c->f1c);
    NNSi_SndFaderSet(c->f1c, 0x7f00, 1);
}
