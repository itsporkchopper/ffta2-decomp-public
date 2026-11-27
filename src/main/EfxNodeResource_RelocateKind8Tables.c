#include "types.h"
#pragma opt_strength_reduction off

extern void EfxNodeResource_RelocateCommonTables(u8 *o, s32 t);
extern void Curve_RelocateVectorTables(u8 *p, s32 t);
extern void Curve_RelocateChannelTables(u8 *p, s32 t);
extern s32 Efx_FindResourceNodeByKeyParts(s32 a, s32 b, s32 c);

u8 *EfxNodeResource_RelocateKind8Tables(u8 *o, s32 t)
{
    u8 *p;
    s32 i;
    EfxNodeResource_RelocateCommonTables(o, t);
    Curve_RelocateVectorTables(o + 0x27c, t);
    Curve_RelocateVectorTables(o + 0x2b0, t);
    Curve_RelocateChannelTables(o + 0x2e4, t);
    i = 0;
    p = o + 0x2f4;
    goto c;
bl:
    if (p[i] != 0) {
        *(s32 *)(o + 0x324 + i * 4) = Efx_FindResourceNodeByKeyParts(0, 0x54, p[i]);
    } else {
        *(s32 *)(o + 0x324 + i * 4) = 0;
    }
    i++;
c:
    if (i < 0x20) goto bl;
    return o + 0x3a4;
}
