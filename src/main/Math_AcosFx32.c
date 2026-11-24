#include "types.h"
extern double acos(double x);
s32 Math_AcosFx32(s32 cosineFx32) {
    float angleRadians = (float)acos((double)((float)cosineFx32 / 4096.0f));
    float roundedAngleScaled;
    if (angleRadians > 0.0f) roundedAngleScaled = 4096.0f * angleRadians + 0.5f;
    else roundedAngleScaled = angleRadians * 4096.0f - 0.5f;
    return (s32)roundedAngleScaled;
}
