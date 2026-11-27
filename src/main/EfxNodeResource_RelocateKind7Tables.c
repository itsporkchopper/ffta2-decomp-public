#include "types.h"

extern void EfxNodeResource_RelocateCommonTables(u8 *o);
extern void Curve_RelocateVectorTables(u8 *p, s32 t);
extern void Curve_RelocateChannelTables(u8 *p, s32 t);
extern void func_ov000_01ffee54(u8 *p, s32 t);

u8 *EfxNodeResource_RelocateKind7Tables(u8 *o, s32 t)
{
    EfxNodeResource_RelocateCommonTables(o);
    Curve_RelocateChannelTables(o + 0x27c, t);
    func_ov000_01ffee54(o + 0x28c, t);
    Curve_RelocateVectorTables(o + 0x29c, t);
    Curve_RelocateVectorTables(o + 0x2d0, t);
    return o + 0x304;
}
