#include "types.h"

extern void EfxSequenceResource_Release(s32);

u8 *func_02038bd0(u8 *p)
{
    EfxSequenceResource_Release(p[1]);
    return p + 2;
}
