#include "efx_transform_attachment.h"

void EfxTransformResource_Relocate(EfxTransformResourcePrefix *resource, s32 relocationDelta)
{
    switch (resource->pathKind) {
    case 0:
        EfxTransformResource_RelocateAttachedPath((EfxAttachedPathResource *)resource, relocationDelta);
        break;
    case 1:
        EfxTransformResource_RelocateLinearPath((EfxLinearPathResourcePrefix *)resource, relocationDelta);
        break;
    case 2:
        EfxTransformResource_RelocateThreePointPath((EfxThreePointPathResourcePrefix *)resource, relocationDelta);
        break;
    case 3:
        EfxTransformResource_RelocateFourPointPath((EfxFourPointPathResourcePrefix *)resource, relocationDelta);
        break;
    }
}
