#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 a, u32 b, u32 c);
extern void SND_InvalidateSeqData(u32 a, u32 b);

void NnsSndArc_DisposeSequenceFile(u32 a, u32 b, u32 c, u32 d)
{
    NnsSndArc_ClearDisposedFileAddress(a, c, d);
    SND_InvalidateSeqData(a, a + b);
}
