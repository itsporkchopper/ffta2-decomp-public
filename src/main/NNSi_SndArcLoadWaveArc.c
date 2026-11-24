#include "types.h"

typedef struct { u32 fileId : 24; u32 flags : 8; } W;

extern W *NNS_SndArcGetWaveArcInfo(u32 a);
extern u32 NNS_SndArcGetFileAddress(u32 a);
extern u32 NnsSndArc_LoadWaveArchiveTable(u32 a, u32 b, u32 c);
extern u32 NnsSndArc_LoadWaveArchiveFile(u32 a, u32 b, u32 c);

u32 NNSi_SndArcLoadWaveArc(u32 waveArcNo, u32 loadFlag, u32 heap, u32 setAddress, u32 *waveArcOut)
{
    W *waveArcInfo = NNS_SndArcGetWaveArcInfo(waveArcNo);
    u32 waveArcData;
    if (waveArcInfo == 0) {
        return 5;
    }
    if (loadFlag & 4) {
        if (waveArcInfo->flags & 1) {
            waveArcData = NnsSndArc_LoadWaveArchiveTable(waveArcInfo->fileId, heap, setAddress);
        } else {
            waveArcData = NnsSndArc_LoadWaveArchiveFile(waveArcInfo->fileId, heap, setAddress);
        }
        if (waveArcData == 0) {
            return 9;
        }
    } else {
        waveArcData = NNS_SndArcGetFileAddress(waveArcInfo->fileId);
    }
    if (waveArcOut != 0) {
        *waveArcOut = waveArcData;
    }
    return 0;
}
