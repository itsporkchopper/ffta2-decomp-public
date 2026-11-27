#include "types.h"
extern void EfxElementResource_RelocateBaseChannels(void);
extern void Curve_RelocateChannelTables(u8 *p, u32 a);
u8 *EfxElementResource_RelocateHBlankWaveCurves(u8 *p, u32 a)
{
    EfxElementResource_RelocateBaseChannels();
    Curve_RelocateChannelTables(p + 0x50, a);
    Curve_RelocateChannelTables(p + 0x60, a);
    Curve_RelocateChannelTables(p + 0x70, a);
    return p + 0x90;
}
