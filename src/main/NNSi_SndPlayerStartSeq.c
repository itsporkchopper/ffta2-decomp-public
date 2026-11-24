#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
} Snd;

typedef struct {
    u8 pad0[4];
    Snd *f4;
    u8 pad8[0x24];
    u8 f2c;
    u8 pad2d[2];
    u8 f2f;
    u32 f30;
    u8 pad34[8];
    u8 f3c;
} Ch;

extern void SND_PrepareSeq(u32 a);
extern void SND_SetTrackAllocatableChannel(u32 a, u32 b, u32 c);
extern void NnsSeqPlayer_InitState(Ch *c);
extern u32 SND_GetCurrentCommandTag(void);

void NNSi_SndPlayerStartSeq(Ch *c)
{
    Snd *s = c->f4;
    SND_PrepareSeq(c->f3c);
    if (s->f1c != 0) {
        SND_SetTrackAllocatableChannel(c->f3c, 0xffff, s->f1c);
    }
    NnsSeqPlayer_InitState(c);
    c->f30 = SND_GetCurrentCommandTag();
    c->f2f = 1;
    c->f2c = 1;
}
