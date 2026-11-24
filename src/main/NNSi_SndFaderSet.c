#include "types.h"

extern s32 NNSi_SndFaderGet(s32 *p);

void NNSi_SndFaderSet(s32 *p, s32 a, s32 b)
{
    p[0] = NNSi_SndFaderGet(p);
    p[1] = a;
    p[3] = b;
    p[2] = 0;
}
