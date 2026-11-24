#include "types.h"

extern void NNSi_SndCaptureEndSleep(void);

void NnsSound_EndSleep(void)
{
    NNSi_SndCaptureEndSleep();
}
