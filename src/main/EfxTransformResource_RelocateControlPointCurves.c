#include "efx_transform_attachment.h"

extern EfxCurve *Curve_RelocateChannelTables(EfxCurve *curve, s32 relocationDelta);

u8 *EfxTransformResource_RelocateControlPointCurves(EfxPathControlPointResource *controlPoint, s32 relocationDelta)
{
    Curve_RelocateChannelTables(&controlPoint->positionAlongPath, relocationDelta);
    Curve_RelocateChannelTables(&controlPoint->radius, relocationDelta);
    Curve_RelocateChannelTables(&controlPoint->angle, relocationDelta);
    return (u8 *)(controlPoint + 1);
}
