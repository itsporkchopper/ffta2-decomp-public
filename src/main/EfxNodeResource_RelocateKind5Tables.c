#include "types.h"

extern void *EfxNodeResource_RelocateCommonTables(void *p, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);
extern void Curve_RelocateVectorTables(void *p, s32 a);

void *EfxNodeResource_RelocateKind5Tables(u8 *p, s32 a)
{
    EfxNodeResource_RelocateCommonTables(p, a);
    Curve_RelocateChannelTables(p + 0x27c, a);
    Curve_RelocateChannelTables(p + 0x28c, a);
    Curve_RelocateChannelTables(p + 0x29c, a);
    Curve_RelocateChannelTables(p + 0x2ac, a);
    Curve_RelocateVectorTables(p + 0x2bc, a);
    Curve_RelocateVectorTables(p + 0x2f0, a);
    return p + 0x324;
}
