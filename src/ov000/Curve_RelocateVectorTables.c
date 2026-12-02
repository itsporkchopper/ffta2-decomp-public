#include "types.h"
#include "efx_node.h"
extern EfxCurve *Curve_RelocateChannelTables(EfxCurve *, s32);

EfxCurveVector *Curve_RelocateVectorTables(EfxCurveVector *vectorCurveGroup, s32 relocationDelta)
{
    Curve_RelocateChannelTables(&vectorCurveGroup->components[0], relocationDelta);
    Curve_RelocateChannelTables(&vectorCurveGroup->components[1], relocationDelta);
    Curve_RelocateChannelTables(&vectorCurveGroup->components[2], relocationDelta);
    return vectorCurveGroup + 1;
}
