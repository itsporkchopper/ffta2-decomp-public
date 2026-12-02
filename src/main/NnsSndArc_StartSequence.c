#include "types.h"

typedef struct { u8 pad0[6]; u8 initialVolume; u8 channelPriority; } T;

extern u32 NNSi_SndPlayerAllocSeqPlayer(u32 handle, u32 playerIndex, u32 prio);
extern u32 NNSi_SndPlayerAllocHeap(u32 playerIndex, u32 dst);
extern u32 NNSi_SndArcLoadBank(u32 bankNo, u32 loadFlag, u32 heap, u32 setAddress, u32 *bankOut);
extern u32 NNSi_SndArcLoadSeq(u32 seqNo, u32 loadFlag, u32 heap, u32 setAddress, u8 **seqOut);
extern void NNSi_SndPlayerFreeSeqPlayer(u32 seqPlayer);
extern void NNSi_SndPlayerStartSeq(u32 a, u8 *b, u32 c, u32 d);
extern void NNS_SndPlayerSetInitialVolume(u32 handle, u32 initialVolume);
extern void NNS_SndPlayerSetChannelPriority(u32 handle, u32 channelPriority);
extern void NNS_SndPlayerSetSeqNo(u32 handle, u32 seqNo);

u32 NnsSndArc_StartSequence(u32 handle, u32 playerIndex, u32 bankNo, u32 priority, T *e, u32 seqNo)
{
    u32 seqPlayer;
    u32 heap;
    u8 *seqData;
    u32 bank;
    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerIndex, priority);
    if (seqPlayer == 0) {
        return 0;
    }
    heap = NNSi_SndPlayerAllocHeap(playerIndex, seqPlayer);
    if (NNSi_SndArcLoadBank(bankNo, 6, heap, 0, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return 0;
    }
    if (NNSi_SndArcLoadSeq(seqNo, 1, heap, 0, &seqData) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return 0;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, seqData + *(u32 *)(seqData + 0x18), 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, e->initialVolume);
    NNS_SndPlayerSetChannelPriority(handle, e->channelPriority);
    NNS_SndPlayerSetSeqNo(handle, seqNo);
    return 1;
}
