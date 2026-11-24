#include "types.h"

typedef struct K { u8 pad[0x9e]; u8 kind; } K;
typedef struct O { u8 pad[0xe0]; K *resource; } O;
extern u32 EfxTransform_UpdateAttachedPath(O *o, u32 b);
extern u32 EfxTransform_UpdateLinearPath(O *o, u32 b);
extern u32 EfxTransform_UpdateThreePointPath(O *o, u32 b);
extern u32 EfxTransform_UpdateFourPointPath(O *o, u32 b);

u32 EfxTransform_Update(O *transform, u32 delta)
{
    switch (transform->resource->kind) {
    case 0:
        return EfxTransform_UpdateAttachedPath(transform, delta);
    case 1:
        return EfxTransform_UpdateLinearPath(transform, delta);
    case 2:
        return EfxTransform_UpdateThreePointPath(transform, delta);
    case 3:
        return EfxTransform_UpdateFourPointPath(transform, delta);
    default:
        return 0;
    }
}
