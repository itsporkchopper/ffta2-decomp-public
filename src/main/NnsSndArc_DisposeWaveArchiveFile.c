#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 mem, u32 ownerArchive, u32 fileId);
extern void SND_InvalidateWaveData(u32 a, u32 b);
extern void SND_DestroyWaveArc(u32 waveArc);

void NnsSndArc_DisposeWaveArchiveFile(u32 mem, u32 sizeBytes, u32 ownerArchive, u32 fileId)
{
    NnsSndArc_ClearDisposedFileAddress(mem, ownerArchive, fileId);
    SND_InvalidateWaveData(mem, mem + sizeBytes);
    SND_DestroyWaveArc(mem);
}
