#include "types.h"
extern u32 *NNS_SndArcGetSeqArcInfo(u32 a);
extern u32 NNS_SndArcGetFileAddress(u32 a);
extern u32 NNSi_SndSeqArcGetSeqInfo(u32 a, u32 b);
u32 NNS_SndArcGetSeqArcParam(u32 a, u32 b)
{
    u32 *p = NNS_SndArcGetSeqArcInfo(a);
    u32 r;
    if (p == 0) return 0;
    r = NNS_SndArcGetFileAddress(*p);
    if (r == 0) return 0;
    r = NNSi_SndSeqArcGetSeqInfo(r, b);
    if (r == 0) return 0;
    return r + 4;
}
