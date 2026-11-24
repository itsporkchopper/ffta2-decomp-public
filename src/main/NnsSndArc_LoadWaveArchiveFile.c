#include "types.h"

extern u32 NNS_SndArcGetFileAddress(u32 a);
extern u32 NNS_SndArcGetCurrent(void);
extern u32 NNSi_SndArcLoadFile(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void NNS_SndArcSetFileAddress(u32 a, u32 b);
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
