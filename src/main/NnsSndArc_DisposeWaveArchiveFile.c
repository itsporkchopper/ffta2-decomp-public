#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 a, u32 b, u32 c);
extern void SND_InvalidateWaveData(u32 a, u32 b);
extern void SND_DestroyWaveArc(u32 a);

void NnsSndArc_DisposeWaveArchiveFile(u32 a, u32 b, u32 c, u32 d)
{
    NnsSndArc_ClearDisposedFileAddress(a, c, d);
    SND_InvalidateWaveData(a, a + b);
    SND_DestroyWaveArc(a);
}
