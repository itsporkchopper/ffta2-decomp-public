#include "types.h"

typedef struct { u8 pad0[6]; u8 b6; u8 b7; } T;

extern u32 NNSi_SndPlayerAllocSeqPlayer(u32 a, u32 b, u32 c);
extern u32 NNSi_SndPlayerAllocHeap(u32 a, u32 b);
extern u32 NNSi_SndArcLoadBank(u32 a, u32 b, u32 c, u32 d, u32 *e);
extern u32 NNSi_SndArcLoadSeq(u32 a, u32 b, u32 c, u32 d, u8 **e);
extern void NNSi_SndPlayerFreeSeqPlayer(u32 a);
extern void NNSi_SndPlayerStartSeq(u32 a, u8 *b, u32 c, u32 d);
extern void NNS_SndPlayerSetInitialVolume(u32 a, u32 b);
extern void NNS_SndPlayerSetChannelPriority(u32 a, u32 b);
extern void NNS_SndPlayerSetSeqNo(u32 a, u32 b);

u32 NnsSndArc_StartSequence(u32 a, u32 b, u32 c, u32 d, T *e, u32 f)
{
    u32 r4;
    u32 r7;
    u8 *l8;
    u32 l4;
    r4 = NNSi_SndPlayerAllocSeqPlayer(a, b, d);
    if (r4 == 0) {
        return 0;
    }
    r7 = NNSi_SndPlayerAllocHeap(b, r4);
    if (NNSi_SndArcLoadBank(c, 6, r7, 0, &l4) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(r4);
        return 0;
    }
    if (NNSi_SndArcLoadSeq(f, 1, r7, 0, &l8) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(r4);
        return 0;
    }
    NNSi_SndPlayerStartSeq(r4, l8 + *(u32 *)(l8 + 0x18), 0, l4);
    NNS_SndPlayerSetInitialVolume(a, e->b6);
    NNS_SndPlayerSetChannelPriority(a, e->b7);
    NNS_SndPlayerSetSeqNo(a, f);
    return 1;
}
