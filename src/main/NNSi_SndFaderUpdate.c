#include "types.h"

void NNSi_SndFaderUpdate(s32 *fader)
{
    if (fader[2] < fader[3]) {
        fader[2] = fader[2] + 1;
    }
}
