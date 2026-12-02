#include "types.h"

BOOL NNSi_SndFaderIsFinished(s32 *fader)
{
    return fader[2] >= fader[3];
}
