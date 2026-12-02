#include "types.h"

typedef struct { u32 w0; u8 pad4[2]; u8 initialVolume; u8 channelPriority; } T;

extern u32 NNSi_SndPlayerAllocSeqPlayer(u32 handle, u32 playerIndex, u32 prio);
extern u32 NNSi_SndPlayerAllocHeap(u32 playerIndex, u32 dst);
extern u32 NNSi_SndArcLoadBank(u32 bankNo, u32 loadFlag, u32 heap, u32 setAddress, u32 *bankOut);
extern void NNSi_SndPlayerFreeSeqPlayer(u32 seqPlayer);
extern void NNSi_SndPlayerStartSeq(u32 a, u8 *b, u32 c, u32 d);
extern void NNS_SndPlayerSetInitialVolume(u32 handle, u32 initialVolume);
extern void NNS_SndPlayerSetChannelPriority(u32 handle, u32 channelPriority);
extern void NNS_SndPlayerSetSeqArcNo(u32 handle, u32 b, u32 c);

u32 NnsSndArc_StartArchiveSequence(u32 handle, u32 playerIndex, u32 bankNo, u32 priority, T *e, u8 *q, u32 f, u32 g)
{
    u32 seqPlayer;
    u32 bank;
    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerIndex, priority);
    if (seqPlayer == 0) {
        return 0;
    }
    if (NNSi_SndArcLoadBank(bankNo, 6, NNSi_SndPlayerAllocHeap(playerIndex, seqPlayer), 0, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return 0;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, q + *(u32 *)(q + 0x18), e->w0, bank);
    NNS_SndPlayerSetInitialVolume(handle, e->initialVolume);
    NNS_SndPlayerSetChannelPriority(handle, e->channelPriority);
    NNS_SndPlayerSetSeqArcNo(handle, f, g);
    return 1;
}
