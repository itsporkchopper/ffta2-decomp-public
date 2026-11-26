#include "types.h"

extern void EfxNodeResource_RelocateCommonTables(u8 *o);

u8 *EfxNodeResource_RelocateKind1Tables(u8 *o)
{
    EfxNodeResource_RelocateCommonTables(o);
    return o + 0x27c;
}
