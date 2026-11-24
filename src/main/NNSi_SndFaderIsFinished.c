#include "types.h"

BOOL NNSi_SndFaderIsFinished(s32 *p)
{
    return p[2] >= p[3];
}
