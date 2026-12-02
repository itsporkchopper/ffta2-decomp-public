#include "types.h"

typedef struct { u8 pad0[4]; u16 bankNo; u8 pad6[2]; u8 b8; u8 playerIndex; } SeqInfoRecord;

extern SeqInfoRecord *NNS_SndArcGetSeqInfo(u32 idx);
extern u32 NnsSndArc_StartSequence(u32 handle, u32 playerIndex, u32 bankNo, u32 priority, SeqInfoRecord *e, u32 seqNo);

u32 NNS_SndArcPlayerStartSeq(u32 a, u32 seqIndex)
{
    SeqInfoRecord *seqInfo = NNS_SndArcGetSeqInfo(seqIndex);
    if (seqInfo == 0) {
        return 0;
    }
    return NnsSndArc_StartSequence(a, seqInfo->playerIndex, seqInfo->bankNo, seqInfo->b8, seqInfo, seqIndex);
}
