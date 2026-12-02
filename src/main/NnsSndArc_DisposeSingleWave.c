#include "types.h"

extern u32 SND_GetWaveDataAddress(u32 waveArc, u32 i);
extern void SND_SetWaveDataAddress(u32 waveArc, u32 i, u32 address);
extern void SND_InvalidateWaveData(u32 a, u32 b);

void NnsSndArc_DisposeSingleWave(u32 a, u32 b, u32 c, u32 d)
{
    if (a == SND_GetWaveDataAddress(c, d)) {
        SND_SetWaveDataAddress(c, d, 0);
    }
    SND_InvalidateWaveData(a, a + b);
}
