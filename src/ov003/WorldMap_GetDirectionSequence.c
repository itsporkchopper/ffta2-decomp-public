#include "types.h"

s32 gWorldMapDirectionSequences[8] = { 7, 2, 8, 4, 6, 1, 5, 3 };
extern double atan2(double a, double b);

s32 WorldMap_GetDirectionSequence(float targetX, float targetY, float originX, float originY)
{
    float step;
    float angle;
    float sectorLowerBound;
    s32 directionSectorIndex;
    double deltaY = targetY - originY;
    double deltaX = targetX - originX;
    angle = atan2(deltaY, deltaX);
    sectorLowerBound = -2.748893f;
    directionSectorIndex = 0;
    step = 0.785398f;
    goto test;
body:
    {
        float sectorUpperBound = step + sectorLowerBound;
        if (sectorLowerBound <= angle && angle < sectorUpperBound) {
            goto done;
        }
        sectorLowerBound = sectorLowerBound + step;
        directionSectorIndex++;
    }
test:
    if (directionSectorIndex < 7) goto body;
done:
    return gWorldMapDirectionSequences[directionSectorIndex];
}
