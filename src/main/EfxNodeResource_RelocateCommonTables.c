#include "types.h"

extern void func_ov000_01ffee54(void *, s32);
extern void Curve_RelocateChannelTables(void *, s32);
extern void Curve_RelocateVectorTables(void *, s32);
extern void func_ov000_01fff9fc(void *, s32);

void *EfxNodeResource_RelocateCommonTables(u8 *nodeResource, s32 relocationDelta)
{
    func_ov000_01ffee54(nodeResource, relocationDelta);
    func_ov000_01ffee54(nodeResource + 0x10, relocationDelta);
    func_ov000_01ffee54(nodeResource + 0x20, relocationDelta);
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
    func_ov000_01fff9fc(nodeResource + 0x1dc, relocationDelta);
    return nodeResource + 0x27c;
}
