#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 mem, u32 ownerArchive, u32 fileId);
extern void SND_DestroyWaveArc(u32 waveArc);

void NnsSndArc_DisposeWaveArchiveTable(u32 a, u32 b, u32 ownerArchive, u32 fileId)
{
    NnsSndArc_ClearDisposedFileAddress(a, ownerArchive, fileId);
    SND_DestroyWaveArc(a);
}
