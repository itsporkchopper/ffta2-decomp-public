#include "types.h"
extern u32 *NNS_SndArcGetSeqArcInfo(u32 idx);
extern u32 NNS_SndArcGetFileAddress(u32 idx);
extern u32 NNSi_SndSeqArcGetSeqInfo(u32 seqArc, u32 seqNo);
u32 NNS_SndArcGetSeqArcParam(u32 seqArcIndex, u32 seqIndex)
{
    u32 *seqArcInfo = NNS_SndArcGetSeqArcInfo(seqArcIndex);
    u32 r;
    if (seqArcInfo == 0) return 0;
    r = NNS_SndArcGetFileAddress(*seqArcInfo);
    if (r == 0) return 0;
    r = NNSi_SndSeqArcGetSeqInfo(r, seqIndex);
    if (r == 0) return 0;
    return r + 4;
}
