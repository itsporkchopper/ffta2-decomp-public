#include "types.h"
extern u32 data_02124d70;
u32 NNS_SndArcSetCurrent(u32 v)
{
    u32 old = data_02124d70;
    data_02124d70 = v;
    return old;
}
