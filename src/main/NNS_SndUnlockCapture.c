#include "types.h"

extern u32 data_02123dc0[];

void NNS_SndUnlockCapture(u32 m)
{
    data_02123dc0[0] &= ~m;
}
