#include "types.h"

extern const s32 gWorldMapDirectionSequences[];
extern double atan2(double a, double b);

s32 WorldMap_GetDirectionSequence(float targetX, float targetY, float originX, float originY)
{
    float step;
    float angle;
    float sectorLowerBound;
    s32 i;
    double deltaY = targetY - originY;
    double deltaX = targetX - originX;
    angle = atan2(deltaY, deltaX);
    sectorLowerBound = -2.748893f;
    i = 0;
    step = 0.785398f;
    goto test;
body:
    {
        float sectorUpperBound = step + sectorLowerBound;
        if (sectorLowerBound <= angle && angle < sectorUpperBound) {
            goto done;
        }
        sectorLowerBound = sectorLowerBound + step;
        i++;
    }
test:
    if (i < 7) goto body;
done:
    return gWorldMapDirectionSequences[i];
}
