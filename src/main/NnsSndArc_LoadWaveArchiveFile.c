#include "types.h"

extern u32 NNS_SndArcGetFileAddress(u32 idx);
extern u32 NNS_SndArcGetCurrent(void);
extern u32 NNSi_SndArcLoadFile(u32 fileId, u32 callback, u32 data1, u32 data2, u32 heap);
extern void NNS_SndArcSetFileAddress(u32 idx, u32 fileAddress);
extern void NnsSndArc_DisposeWaveArchiveFile(void);

u32 NnsSndArc_LoadWaveArchiveFile(u32 fileId, u32 heap, u32 setAddress)
{
    u32 buffer = NNS_SndArcGetFileAddress(fileId);
    if (buffer == 0) {
        u32 ownerArchive;
        if (setAddress == 0) {
            ownerArchive = 0;
        } else {
            ownerArchive = NNS_SndArcGetCurrent();
        }
        buffer = NNSi_SndArcLoadFile(fileId, (u32)NnsSndArc_DisposeWaveArchiveFile, ownerArchive, fileId, heap);
        if (setAddress != 0 && buffer != 0) {
            NNS_SndArcSetFileAddress(fileId, buffer);
        }
    }
    return buffer;
}
