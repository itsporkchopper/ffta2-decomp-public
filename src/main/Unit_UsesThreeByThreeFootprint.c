#include "types.h"
extern u32 Unit_GetFootprintAndRenderVariant(u32);
BOOL Unit_UsesThreeByThreeFootprint(u32 unit)
{
    return Unit_GetFootprintAndRenderVariant(unit) == 2;
}
