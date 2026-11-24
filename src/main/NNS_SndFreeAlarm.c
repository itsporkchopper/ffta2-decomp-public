#include "types.h"

extern u32 data_02123dc0[];

void NNS_SndFreeAlarm(u32 n)
{
    data_02123dc0[1] &= ~(1 << n);
}
