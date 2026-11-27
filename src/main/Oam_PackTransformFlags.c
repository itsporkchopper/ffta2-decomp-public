#include "types.h"

u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d)
{
    return (a << 8) | (b << 28) | (c << 29) | (d << 9);
}
