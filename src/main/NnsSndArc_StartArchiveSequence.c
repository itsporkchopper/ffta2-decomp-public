#include "types.h"

typedef struct { u32 w0; u8 pad4[2]; u8 b6; u8 b7; } T;

extern u32 NNSi_SndPlayerAllocSeqPlayer(u32 a, u32 b, u32 c);
extern u32 NNSi_SndPlayerAllocHeap(u32 a, u32 b);
extern u32 NNSi_SndArcLoadBank(u32 a, u32 b, u32 c, u32 d, u32 *e);
extern void NNSi_SndPlayerFreeSeqPlayer(u32 a);
extern void NNSi_SndPlayerStartSeq(u32 a, u8 *b, u32 c, u32 d);
extern void NNS_SndPlayerSetInitialVolume(u32 a, u32 b);
extern void NNS_SndPlayerSetChannelPriority(u32 a, u32 b);
extern void NNS_SndPlayerSetSeqArcNo(u32 a, u32 b, u32 c);

u32 NnsSndArc_StartArchiveSequence(u32 a, u32 b, u32 c, u32 d, T *e, u8 *q, u32 f, u32 g)
{
    u32 r5;
    u32 l4;
    r5 = NNSi_SndPlayerAllocSeqPlayer(a, b, d);
    if (r5 == 0) {
        return 0;
    }
    if (NNSi_SndArcLoadBank(c, 6, NNSi_SndPlayerAllocHeap(b, r5), 0, &l4) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(r5);
        return 0;
    }
    NNSi_SndPlayerStartSeq(r5, q + *(u32 *)(q + 0x18), e->w0, l4);
    NNS_SndPlayerSetInitialVolume(a, e->b6);
    NNS_SndPlayerSetChannelPriority(a, e->b7);
    NNS_SndPlayerSetSeqArcNo(a, f, g);
    return 1;
}
