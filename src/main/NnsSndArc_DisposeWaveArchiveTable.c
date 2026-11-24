#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 a, u32 b, u32 c);
extern void SND_DestroyWaveArc(u32 a);

void NnsSndArc_DisposeWaveArchiveTable(u32 a, u32 b, u32 c, u32 d)
{
    NnsSndArc_ClearDisposedFileAddress(a, c, d);
    SND_DestroyWaveArc(a);
}
