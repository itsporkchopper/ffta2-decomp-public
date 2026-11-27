#include "types.h"

extern void *EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void Curve_RelocateColorTables(void *p, s32 a);
extern void Curve_RelocateVectorTables(void *p, s32 a);
extern void Curve_RelocateLinearChannelTables(void *p, s32 a);
extern void *Efx_FindResourceNodeByKeyParts(s32 a, s32 b, s32 c);

void *EfxElementResource_RelocateSpriteCurves(u8 *p, s32 a)
{
    EfxElementResource_RelocateBaseChannels(p, a);
    Curve_RelocateColorTables(p + 0x50, a);
    Curve_RelocateVectorTables(p + 0x94, a);
    Curve_RelocateVectorTables(p + 0xc8, a);
    Curve_RelocateLinearChannelTables(p + 0xfc, a);
    Curve_RelocateLinearChannelTables(p + 0x11c, a);
    *(void **)(p + 0x134) = Efx_FindResourceNodeByKeyParts(0, 0x50, p[0x130]);
    *(void **)(p + 0x138) = Efx_FindResourceNodeByKeyParts(0, 0x51, p[0x131]);
    if (p[0x4e] == 0) {
    } else if (p[0x4e] == 1) {
        Curve_RelocateVectorTables(p + 0x13c, a);
    }
    return p + 0x174;
}
