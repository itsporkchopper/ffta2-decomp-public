#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } gNnsSoundCaptureThreadCreatedFlag;
void NNSi_SndCaptureInit(void)
{
    gNnsSoundCaptureThreadCreatedFlag.f0 = 0;
    gNnsSoundCaptureThreadCreatedFlag.f48 = 0;
}
