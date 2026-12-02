#include "types.h"
#pragma opt_propagation off
typedef struct { u32 x, y; } WordPair;
void Array_InterpolateWordPairs(WordPair *firstPairs, WordPair *secondPairs, WordPair *out, s32 pairCount, s32 firstWeight) {
    s32 i;
    u32 secondWeight;
    u32 secondX, secondY;
    u32 firstX, firstY;
    s32 blendedX, blendedY;
    i = 0;
    secondWeight = 0x1000 - firstWeight;
    goto cond;
body:
    secondX = secondPairs->x;
    firstX = firstPairs->x;
    blendedX = firstX * firstWeight;
    blendedX = secondX * secondWeight + blendedX;
    firstY = firstPairs->y;
    secondY = secondPairs->y;
    blendedY = firstY * firstWeight;
    blendedY = secondY * secondWeight + blendedY;
    out->x = blendedX >> 12;
    out->y = blendedY >> 12;
    i++;
    firstPairs++;
    secondPairs++;
    out++;
cond:
    if (i < pairCount) goto body;
}

