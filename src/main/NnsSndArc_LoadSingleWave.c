#include "types.h"

extern u32 SND_GetWaveDataAddress(u32 *waveArc, u32 i);
extern u32 SND_GetWaveDataCount(u32 *waveArc);
extern void SND_SetWaveDataAddress(u32 *waveArc, u32 i, u32 address);
extern u32 NNS_SndHeapAlloc(u32 heap, u32 sizeBytes, void *callback, u32 *data1, u32 data2);
extern u32 NNS_SndArcReadFile(u32 idx, u32 buf, u32 count, u32 off);
extern void DC_StoreRange(u32 a, u32 b);
extern void NnsSndArc_DisposeSingleWave(void);


u32 NnsSndArc_LoadSingleWave(u32 *a, u32 b, u32 c, u32 d)
{
    u32 *p;
    u32 e;
    u32 s;
    u32 r;
    if (SND_GetWaveDataAddress(a, b) != 0) {
        return 1;
    }
    r = SND_GetWaveDataCount(a);
    p = a + (a[0x38 / 4] + b);
    s = p[0x3c / 4];
    e = (b < r - 1 ? p[0x40 / 4] : a[8 / 4]) - s;
    if (d == 0) {
        return 0;
    }
    r = NNS_SndHeapAlloc(d, e + 0x20, (void *)NnsSndArc_DisposeSingleWave, a, b);
    if (r == 0) {
        return 0;
    }
    if (e != NNS_SndArcReadFile(c, r, e, s)) {
        return 0;
    }
    DC_StoreRange(r, e);
    SND_SetWaveDataAddress(a, b, r);
    return 1;
}
