#include "types.h"
#include "efx_node.h"
extern EfxCurve *Curve_RelocateLinearChannelTables(EfxCurve *, s32);

EfxCurveColor *Curve_RelocateColorTables(EfxCurveColor *colorCurveGroup, s32 relocationDelta) {
    Curve_RelocateLinearChannelTables(&colorCurveGroup->channels[0], relocationDelta);
    Curve_RelocateLinearChannelTables(&colorCurveGroup->channels[1], relocationDelta);
    Curve_RelocateLinearChannelTables(&colorCurveGroup->channels[2], relocationDelta);
    Curve_RelocateLinearChannelTables(&colorCurveGroup->channels[3], relocationDelta);
    return colorCurveGroup + 1;
}
