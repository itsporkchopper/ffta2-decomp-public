#include "types.h"
extern u32 Unit_GetDataProperty(u32, u32);
u8 Unit_GetFootprintAndRenderVariant(u32 a)
{
    return Unit_GetDataProperty(a, 0x7e);
}
