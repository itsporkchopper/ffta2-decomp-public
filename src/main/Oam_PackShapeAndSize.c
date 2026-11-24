#include "types.h"

u32 Oam_PackShapeAndSize(u32 a, u32 b)
{
    return (a << 14) | (b << 30);
}
