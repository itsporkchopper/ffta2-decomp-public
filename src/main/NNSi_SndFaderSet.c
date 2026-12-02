#include "types.h"

extern s32 NNSi_SndFaderGet(s32 *fader);

void NNSi_SndFaderSet(s32 *fader, s32 targetValue, s32 durationFrames)
{
    fader[0] = NNSi_SndFaderGet(fader);
    fader[1] = targetValue;
    fader[3] = durationFrames;
    fader[2] = 0;
}
