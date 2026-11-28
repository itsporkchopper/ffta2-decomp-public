#include "types.h"
extern u32 Unit_GetDataProperty(u32, u32);
u8 Unit_GetFootprintAndRenderVariant(u32 unit)
{
    return Unit_GetDataProperty(unit, 0x7e);
}
