#include "efx_transform_attachment.h"

extern EfxCurveVector *Curve_RelocateVectorTables(EfxCurveVector *curve, s32 relocationDelta);

u8 *EfxTransformResource_RelocateVectorCurves(EfxTransformResourcePrefix *resource, s32 relocationDelta)
{
    Curve_RelocateVectorTables(&resource->position, relocationDelta);
    Curve_RelocateVectorTables(&resource->rotation, relocationDelta);
    Curve_RelocateVectorTables(&resource->scale, relocationDelta);
    return (u8 *)(resource + 1);
}
