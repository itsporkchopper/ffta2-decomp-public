#include "types.h"
extern void EfxElementResource_RelocateBaseChannels(u8 *o, s32 t);
extern void func_ov000_01fff9fc(u8 *p, s32 t);
extern void Curve_RelocateChannelTables(u8 *p, s32 t);
u8 *EfxElementResource_RelocateFogCurves(u8 *o, s32 t)
{
    EfxElementResource_RelocateBaseChannels(o, t);
    func_ov000_01fff9fc(o + 0x50, t);
    Curve_RelocateChannelTables(o + 0x94, t);
    return o + 0xa8;
}
