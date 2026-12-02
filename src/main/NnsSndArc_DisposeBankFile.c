#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 mem, u32 ownerArchive, u32 fileId);
extern void SND_InvalidateBankData(u32 a, u32 b);
extern void SND_DestroyBank(u32 bank);

void NnsSndArc_DisposeBankFile(u32 mem, u32 sizeBytes, u32 ownerArchive, u32 fileId)
{
    NnsSndArc_ClearDisposedFileAddress(mem, ownerArchive, fileId);
    SND_InvalidateBankData(mem, mem + sizeBytes);
    SND_DestroyBank(mem);
}
