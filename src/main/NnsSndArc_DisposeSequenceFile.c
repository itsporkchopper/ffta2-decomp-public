#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 mem, u32 ownerArchive, u32 fileId);
extern void SND_InvalidateSeqData(u32 a, u32 b);

void NnsSndArc_DisposeSequenceFile(u32 mem, u32 sizeBytes, u32 ownerArchive, u32 fileId)
{
    NnsSndArc_ClearDisposedFileAddress(mem, ownerArchive, fileId);
    SND_InvalidateSeqData(mem, mem + sizeBytes);
}
