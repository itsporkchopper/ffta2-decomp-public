#include "types.h"

s32 NNSi_SndFaderGet(s32 *fader)
{
    s32 startValue;
    if (fader[2] >= fader[3]) {
        return fader[1];
    }
    startValue = fader[0];
    return startValue + fader[2] * (fader[1] - startValue) / fader[3];
}
