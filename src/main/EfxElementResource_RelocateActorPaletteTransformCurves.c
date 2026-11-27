#include "types.h"
extern void EfxElementResource_RelocateBaseChannels(u8 *);
extern void Curve_RelocateVectorTables(u8 *, u32);
extern void func_ov000_01fff9fc(u8 *, u32);
u8 *EfxElementResource_RelocateActorPaletteTransformCurves(u8 *a, u32 b)
{
    EfxElementResource_RelocateBaseChannels(a);
    Curve_RelocateVectorTables(a + 0x50, b);
    Curve_RelocateVectorTables(a + 0x84, b);
    func_ov000_01fff9fc(a + 0xb8, b);
    return a + 0x100;
}
