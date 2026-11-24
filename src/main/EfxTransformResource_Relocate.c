#include "types.h"

typedef struct O { u8 pad[0x9e]; u8 kind; } O;
extern void EfxTransformResource_RelocateAttachedPath(O *o, u32 b);
extern void EfxTransformResource_RelocateLinearPath(O *o, u32 b);
extern void EfxTransformResource_RelocateThreePointPath(O *o, u32 b);
extern void EfxTransformResource_RelocateFourPointPath(O *o, u32 b);

void EfxTransformResource_Relocate(O *resource, u32 relocationBase)
{
    switch (resource->kind) {
    case 0:
        EfxTransformResource_RelocateAttachedPath(resource, relocationBase);
        break;
    case 1:
        EfxTransformResource_RelocateLinearPath(resource, relocationBase);
        break;
    case 2:
        EfxTransformResource_RelocateThreePointPath(resource, relocationBase);
        break;
    case 3:
        EfxTransformResource_RelocateFourPointPath(resource, relocationBase);
        break;
    }
}
