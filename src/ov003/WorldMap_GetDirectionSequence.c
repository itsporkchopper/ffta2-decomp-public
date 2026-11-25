#include "types.h"

extern const s32 gWorldMapDirectionSequences[];
extern double atan2(double a, double b);

s32 WorldMap_GetDirectionSequence(float a, float b, float c, float d)
{
    float step;
    float ang;
    float lo;
    s32 i;
    double t1 = b - d;
    double t2 = a - c;
    ang = atan2(t1, t2);
    lo = -2.748893f;
    i = 0;
    step = 0.785398f;
    goto test;
body:
    {
        float hi = step + lo;
        if (lo <= ang && ang < hi) {
            goto done;
        }
        lo = lo + step;
        i++;
    }
test:
    if (i < 7) goto body;
done:
    return gWorldMapDirectionSequences[i];
}
