#include "types.h"

extern void EfxNode_ReleaseAll(u8 *p);

u8 *func_0202f8d8(u8 *p)
{
    EfxNode_ReleaseAll(p);
    return p + 2;
}
