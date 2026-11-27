#include "types.h"

extern void Curve_RelocateChannelTables(void *p, s32 a);
extern void Curve_RelocateLinearChannelTables(void *p, s32 a);

void *EfxElementResource_RelocateBaseChannels(u8 *p, s32 a)
{
    Curve_RelocateChannelTables(p, a);
    Curve_RelocateChannelTables(p + 0x10, a);
    Curve_RelocateChannelTables(p + 0x20, a);
    Curve_RelocateLinearChannelTables(p + 0x30, a);
    return p + 0x50;
}
