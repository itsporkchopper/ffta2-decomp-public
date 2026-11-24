#include "types.h"

void NNSi_SndFaderUpdate(s32 *p)
{
    if (p[2] < p[3]) {
        p[2] = p[2] + 1;
    }
}
