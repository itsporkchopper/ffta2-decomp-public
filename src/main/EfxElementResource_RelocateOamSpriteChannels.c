#include "types.h"

typedef struct {
    u8 pad[0x150];
    u8 f150;
    u8 f151;
    u8 pad2[2];
    u32 f154;
    u32 f158;
} S;

extern void EfxElementResource_RelocateBaseChannels(S *s, u32 a);
extern void Curve_RelocateColorTables(u8 *p, u32 a);
extern void Curve_RelocateVectorTables(u8 *p, u32 a);
extern void Curve_RelocateLinearChannelTables(u8 *p, u32 a);
extern u32 Efx_FindResourceNodeByKeyParts(u32 a, u32 b, u32 c);

u8 *EfxElementResource_RelocateOamSpriteChannels(S *s, u32 a)
{
    EfxElementResource_RelocateBaseChannels(s, a);
    Curve_RelocateColorTables((u8 *)s + 0x50, a);
    Curve_RelocateVectorTables((u8 *)s + 0x94, a);
    Curve_RelocateVectorTables((u8 *)s + 0xc8, a);
    Curve_RelocateVectorTables((u8 *)s + 0xfc, a);
    Curve_RelocateLinearChannelTables((u8 *)s + 0x130, a);
    Curve_RelocateLinearChannelTables((u8 *)s + 0x140, a);
    s->f154 = Efx_FindResourceNodeByKeyParts(0, 0x5b, s->f150);
    s->f158 = Efx_FindResourceNodeByKeyParts(0, 0x5c, s->f151);
    return (u8 *)s + 0x15c;
}
