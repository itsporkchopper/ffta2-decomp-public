#include "types.h"

extern void func_ov000_01ffee54(void *, s32);
extern void Curve_RelocateChannelTables(void *, s32);
extern void Curve_RelocateVectorTables(void *, s32);
extern void func_ov000_01fff9fc(void *, s32);

void *func_0202dc34(u8 *o, s32 t)
{
    func_ov000_01ffee54(o, t);
    func_ov000_01ffee54(o + 0x10, t);
    func_ov000_01ffee54(o + 0x20, t);
    Curve_RelocateChannelTables(o + 0x30, t);
    Curve_RelocateChannelTables(o + 0x40, t);
    Curve_RelocateChannelTables(o + 0x50, t);
    Curve_RelocateChannelTables(o + 0x60, t);
    Curve_RelocateVectorTables(o + 0x70, t);
    Curve_RelocateVectorTables(o + 0xa4, t);
    Curve_RelocateVectorTables(o + 0xd8, t);
    Curve_RelocateVectorTables(o + 0x10c, t);
    Curve_RelocateVectorTables(o + 0x140, t);
    Curve_RelocateVectorTables(o + 0x174, t);
    Curve_RelocateVectorTables(o + 0x1a8, t);
    func_ov000_01fff9fc(o + 0x1dc, t);
    return o + 0x27c;
}
