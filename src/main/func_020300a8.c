#include "types.h"

extern void EfxNodeResource_RelocateCommonTables(u8 *o);

u8 *func_020300a8(u8 *o)
{
    EfxNodeResource_RelocateCommonTables(o);
    return o + 0x27c;
}
