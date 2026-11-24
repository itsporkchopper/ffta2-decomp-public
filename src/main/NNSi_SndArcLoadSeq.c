#include "types.h"
typedef struct X { u32 fileId; u16 bankNo; } X;
extern X *NNS_SndArcGetSeqInfo(u32 a);
extern s32 NNSi_SndArcLoadBank(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 NnsSndArc_LoadSequenceFile(u32 a, u32 b, u32 c);
extern u32 NNS_SndArcGetFileAddress(u32 a);
u32 NNSi_SndArcLoadSeq(u32 seqNo, u32 loadFlag, u32 heap, u32 setAddress, u32 *seqOut)
{
    X *seqInfo = NNS_SndArcGetSeqInfo(seqNo);
    u32 r;
    if (seqInfo == 0) return 2;
    r = NNSi_SndArcLoadBank(seqInfo->bankNo, loadFlag, heap, setAddress, 0);
    if (r != 0) return r;
    if (loadFlag & 1) {
        r = NnsSndArc_LoadSequenceFile(seqInfo->fileId, heap, setAddress);
        if (r == 0) return 6;
    } else {
        r = NNS_SndArcGetFileAddress(seqInfo->fileId);
    }
    if (seqOut != 0) *seqOut = r;
    return 0;
}
