#include "types.h"
typedef struct Ch { u8 pad[0x2c]; u8 f2c; u8 pad2[0xf]; u8 f3c; } Ch;
extern void SND_SetPlayerVolume(u32 a, s32 b);
extern void SND_StopSeq(u32 a);
extern void NnsSeqPlayer_ReleaseState(Ch *c);
void NnsSeqPlayer_ForceStopSequence(Ch *c)
{
    if (c->f2c == 2) {
        SND_SetPlayerVolume(c->f3c, -0x2d3);
    }
    SND_StopSeq(c->f3c);
    NnsSeqPlayer_ReleaseState(c);
}
