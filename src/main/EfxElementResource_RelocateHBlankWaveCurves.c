#include "types.h"
#include "efx_element.h"
extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *p, s32 a);
extern void Curve_RelocateChannelTables(void *channel, s32 k);
void *EfxElementResource_RelocateHBlankWaveCurves(EfxHBlankElementResource *p, s32 a)
{
    EfxElementResource_RelocateBaseChannels(&p->base, a);
    Curve_RelocateChannelTables(&p->waveAmplitude, a);
    Curve_RelocateChannelTables(&p->scanlineFrequency, a);
    Curve_RelocateChannelTables(&p->phaseStep, a);
    return p + 1;
}
