#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
BOOL Unit_UsesThreeByTwoFootprint(u32 unit)
{
    return Unit_GetProperty(unit, 6) == 0x84;
}
