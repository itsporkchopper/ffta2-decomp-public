#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_propagation off


void Auction_BlendPackedColors(u16 *firstColors, u16 *secondColors, u16 *dst, u32 secondColorWeightQ8, int byteCount)
{
    int i;
    u16 firstColor, secondColor;
    u32 blendedChannel;
    u32 blendedColor;
    u32 firstColorWeightQ8;
    int m;
    firstColorWeightQ8 = 0x100 - secondColorWeightQ8;
    i = 0;
    m = byteCount;
    goto test;
body:
    secondColor = *secondColors++;
    firstColor = *firstColors++;
    i++;
    {
        u32 firstChannel = firstColor & 0x1f;
        u32 secondChannel = secondColor & 0x1f;
        blendedChannel = (firstChannel * firstColorWeightQ8 + secondChannel * secondColorWeightQ8) >> 8;
    }
    blendedColor = secondColor & 0x8000;
    if (blendedChannel > 0x1f) blendedChannel = 0x1f;
    firstColor >>= 5;
    secondColor >>= 5;
    blendedColor |= blendedChannel;
    {
        u32 firstChannel = firstColor & 0x1f;
        u32 secondChannel = secondColor & 0x1f;
        blendedChannel = (firstChannel * firstColorWeightQ8 + secondChannel * secondColorWeightQ8) >> 8;
    }
    if (blendedChannel > 0x1f) blendedChannel = 0x1f;
    blendedColor |= blendedChannel << 5;
    {
        u32 firstChannel = ((u32)firstColor >> 5) & 0x1f;
        u32 secondChannel = ((u32)secondColor >> 5) & 0x1f;
        blendedChannel = (firstChannel * firstColorWeightQ8 + secondChannel * secondColorWeightQ8) >> 8;
    }
    if (blendedChannel > 0x1f) blendedChannel = 0x1f;
    *dst++ = blendedColor | (blendedChannel << 10);
test:
    if (i < m / 2) goto body;
}
