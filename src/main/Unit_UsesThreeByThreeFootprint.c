#include "types.h"
extern u32 Unit_GetFootprintAndRenderVariant(u32);
BOOL Unit_UsesThreeByThreeFootprint(u32 a)
{
    return Unit_GetFootprintAndRenderVariant(a) == 2;
}
