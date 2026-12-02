#include "types.h"

typedef struct { u8 pad0[4]; u16 bankNo; u8 pad6[2]; u8 b8; u8 playerIndex; } SeqInfoRecord;

extern u32 *NNS_SndArcGetSeqArcInfo(u32 idx);
extern u32 NNS_SndArcGetFileAddress(u32 idx);
extern SeqInfoRecord *NNSi_SndSeqArcGetSeqInfo(u32 seqArc, u32 seqNo);
extern u32 NnsSndArc_StartArchiveSequence(u32 handle, s32 playerIndex, s32 bankNo, s32 priority, SeqInfoRecord *e, u32 f, u32 g, u32 h);

u32 NNS_SndArcPlayerStartSeqArcEx(u32 a, s32 playerIndex, s32 bankNo, s32 d, u32 seqArcIndex, u32 seqIndex)
{
    u32 *seqArcInfo = NNS_SndArcGetSeqArcInfo(seqArcIndex);
    u32 seqArcFileAddress;
    SeqInfoRecord *seqInfo;
    if (seqArcInfo == 0) {
        return 0;
    }
    seqArcFileAddress = NNS_SndArcGetFileAddress(*seqArcInfo);
    if (seqArcFileAddress == 0) {
        return 0;
    }
    seqInfo = NNSi_SndSeqArcGetSeqInfo(seqArcFileAddress, seqIndex);
    if (seqInfo == 0) {
        return 0;
    }
    if (d < 0) {
        d = seqInfo->b8;
    }
    if (bankNo < 0) {
        bankNo = seqInfo->bankNo;
    }
    if (playerIndex < 0) {
        playerIndex = seqInfo->playerIndex;
    }
    return NnsSndArc_StartArchiveSequence(a, playerIndex, bankNo, d, seqInfo, seqArcFileAddress, seqArcIndex, seqIndex);
}
