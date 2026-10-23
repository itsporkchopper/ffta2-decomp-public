#include "types.h"
extern double func_02016ffc(double x);
s32 func_02043c08(s32 x) {
    float f = (float)func_02016ffc((double)((float)x / 4096.0f));
    float r;
    if (f > 0.0f) r = 4096.0f * f + 0.5f;
    else r = f * 4096.0f - 0.5f;
    return (s32)r;
}
