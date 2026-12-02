#include "types.h"

extern s32 abs(s32);

s32 Battle_CompareDestinationOffsetsByDistanceBand(s8 *leftOffset, s8 *rightOffset)
{
    s16 leftBandDistance = abs(leftOffset[0]) + abs(leftOffset[1]) - 3;
    s16 rightBandDistance = abs(rightOffset[0]) + abs(rightOffset[1]) - 3;
    if (leftBandDistance == rightBandDistance) {
        return 0;
    }
    if (leftBandDistance < 0) {
        if (rightBandDistance < 0) {
            if (abs(leftBandDistance) > abs(rightBandDistance)) {
                return 1;
            }
            return -1;
        }
        return 1;
    }
    if (rightBandDistance < 0) {
        return -1;
    }
    if (leftBandDistance < rightBandDistance) {
        return -1;
    }
    return 1;
}
