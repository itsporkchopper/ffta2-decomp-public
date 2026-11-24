#include "types.h"
extern u32 Rand_NextU32(u32 a);
u16 Rand_NextU16(void)
{
    return Rand_NextU32(0);
}
