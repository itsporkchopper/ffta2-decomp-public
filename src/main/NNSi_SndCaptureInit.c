#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } data_02124774;
void NNSi_SndCaptureInit(void)
{
    data_02124774.f0 = 0;
    data_02124774.f48 = 0;
}
