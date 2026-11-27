#include "types.h"
extern u32 Graphics_CalculateDisplayTreeStorageSize(u32 a, u32 b, u32 c, u32 d);
u32 Graphics_CalculateDisplayPaletteBufferSize(u32 a, u32 b)
{
    return Graphics_CalculateDisplayTreeStorageSize(a, b, 0, 1);
}
