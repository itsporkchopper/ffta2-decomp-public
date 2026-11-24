#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_propagation off


void WorldMap_BlendPalette(u16 *firstPalette, u16 *secondPalette, u16 *outputPalette, u32 blendWeight, int sizeBytes)
{
    int colorIndex;
    u16 firstColor, secondColor;
    u32 blendedChannel;
    u32 packedColor;
    u32 inverseWeight;
    int byteCount;
    inverseWeight = 0x100 - blendWeight;
    colorIndex = 0;
    byteCount = sizeBytes;
    goto test;
body:
    secondColor = *secondPalette++;
    firstColor = *firstPalette++;
    colorIndex++;
    {
        u32 firstChannel = firstColor & 0x1f;
        u32 secondChannel = secondColor & 0x1f;
        blendedChannel = (firstChannel * inverseWeight + secondChannel * blendWeight) >> 8;
    }
    packedColor = secondColor & 0x8000;
    if (blendedChannel > 0x1f) blendedChannel = 0x1f;
    firstColor >>= 5;
    secondColor >>= 5;
    packedColor |= blendedChannel;
    {
        u32 firstChannel = firstColor & 0x1f;
        u32 secondChannel = secondColor & 0x1f;
        blendedChannel = (firstChannel * inverseWeight + secondChannel * blendWeight) >> 8;
    }
    if (blendedChannel > 0x1f) blendedChannel = 0x1f;
    packedColor |= blendedChannel << 5;
    {
        u32 firstChannel = ((u32)firstColor >> 5) & 0x1f;
        u32 secondChannel = ((u32)secondColor >> 5) & 0x1f;
        blendedChannel = (firstChannel * inverseWeight + secondChannel * blendWeight) >> 8;
    }
    if (blendedChannel > 0x1f) blendedChannel = 0x1f;
    *outputPalette++ = packedColor | (blendedChannel << 10);
test:
    if (colorIndex < byteCount / 2) goto body;
}
