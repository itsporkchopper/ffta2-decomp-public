#include "types.h"
#include "efx_element.h"
extern void Curve_RelocateChannelTables(void *channel, s32 k);
extern void Curve_RelocateLinearChannelTables(void *channel, s32 k);

void *EfxElementResource_RelocateBaseChannels(EfxElementResource *p, s32 a)
{
    Curve_RelocateChannelTables(&p->motionChannel0, a);
    Curve_RelocateChannelTables(&p->motionChannel1, a);
    Curve_RelocateChannelTables(&p->motionChannel2, a);
    Curve_RelocateLinearChannelTables(&p->drawControlValue, a);
    return p + 1;
}
