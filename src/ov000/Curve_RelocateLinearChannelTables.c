#include "types.h"
#include "efx_node.h"

EfxCurve *Curve_RelocateLinearChannelTables(EfxCurve *channel, s32 relocationDelta)
{
    channel->tables[0] = (EfxCurveKey *)((s32)channel->tables[0] + relocationDelta);
    channel->tables[1] = (EfxCurveKey *)((s32)channel->tables[1] + relocationDelta);
    return channel + 1;
}
