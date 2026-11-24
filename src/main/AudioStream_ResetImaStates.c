#include "types.h"

extern u32 data_02127780[2];
extern u32 data_02127778[2];

void AudioStream_ResetImaStates(void)
{
    data_02127780[0] = 0;
    data_02127780[1] = 0;
    data_02127778[0] = 0;
    data_02127778[1] = 0;
}
