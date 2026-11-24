#include "types.h"

s32 NNSi_SndFaderGet(s32 *p)
{
    s32 s;
    if (p[2] >= p[3]) {
        return p[1];
    }
    s = p[0];
    return s + p[2] * (p[1] - s) / p[3];
}
