#include "types.h"

extern void Curve_RelocateLinearChannelTables(void *, s32);
extern void Curve_RelocateChannelTables(void *, s32);
extern void Curve_RelocateVectorTables(void *, s32);
extern void Curve_RelocateColorTables(void *, s32);

void *EfxNodeResource_RelocateCommonTables(u8 *nodeResource, s32 relocationDelta)
{
    Curve_RelocateLinearChannelTables(nodeResource, relocationDelta);
    Curve_RelocateLinearChannelTables(nodeResource + 0x10, relocationDelta);
    Curve_RelocateLinearChannelTables(nodeResource + 0x20, relocationDelta);
    Curve_RelocateChannelTables(nodeResource + 0x30, relocationDelta);
    Curve_RelocateChannelTables(nodeResource + 0x40, relocationDelta);
    Curve_RelocateChannelTables(nodeResource + 0x50, relocationDelta);
    Curve_RelocateChannelTables(nodeResource + 0x60, relocationDelta);
    Curve_RelocateVectorTables(nodeResource + 0x70, relocationDelta);
    Curve_RelocateVectorTables(nodeResource + 0xa4, relocationDelta);
    Curve_RelocateVectorTables(nodeResource + 0xd8, relocationDelta);
    Curve_RelocateVectorTables(nodeResource + 0x10c, relocationDelta);
    Curve_RelocateVectorTables(nodeResource + 0x140, relocationDelta);
    Curve_RelocateVectorTables(nodeResource + 0x174, relocationDelta);
    Curve_RelocateVectorTables(nodeResource + 0x1a8, relocationDelta);
    Curve_RelocateColorTables(nodeResource + 0x1dc, relocationDelta);
    return nodeResource + 0x27c;
}
