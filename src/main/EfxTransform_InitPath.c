#include "types.h"

typedef struct K { u8 pad[0x9e]; u8 kind; } K;
typedef struct O { u8 pad[0xe0]; K *resource; } O;
extern u32 EfxTransform_InitAttachedPath(O *o);
extern u32 EfxTransform_InitLinearPath(O *o);
extern u32 EfxTransform_InitThreePointPath(O *o);
extern u32 EfxTransform_InitFourPointPath(O *o);

u32 EfxTransform_InitPath(O *transform)
{
    switch (transform->resource->kind) {
    case 0:
        return EfxTransform_InitAttachedPath(transform);
    case 1:
        return EfxTransform_InitLinearPath(transform);
    case 2:
        return EfxTransform_InitThreePointPath(transform);
    case 3:
        return EfxTransform_InitFourPointPath(transform);
    default:
        return 0;
    }
}
