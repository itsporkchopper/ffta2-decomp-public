#include "types.h"
typedef struct { u32 f0; u16 *f4; u16 *f8; u32 fc; u32 f10; } C;
extern void BattleEffect_QueuePaletteTransferAndSetActorAlpha(u32, u32, u32, u32, u32, u32);
extern void UnitActor_SetRotation(u32, u32);
extern void UnitActor_SetScale(u32, u32, u32);
void BattleEffect_ApplyPaletteOffsetsAndActorTransforms(u32 a, u8 *o, C *c, u32 dr, u32 dg, u32 db)
{
    u32 i = 0;
    goto cond;
body:
    {
        u16 px = c->f4[i];
        u8 g0 = (px & 0x3e0) >> 5;
        u8 r0 = px & 0x1f;
        u8 b0 = (px & 0x7c00) >> 10;
        u32 r = (u8)(dr + r0);
        u32 g = (u8)(dg + g0);
        u32 b = (u8)(db + b0);
        if (r > 0x1f) r = 0x1f;
        if (g > 0x1f) g = 0x1f;
        if (b > 0x1f) b = 0x1f;
        c->f8[i] = r | (g << 5) | (b << 10);
    }
    i++;
cond:
    if (i < c->fc / 2) goto body;
    BattleEffect_QueuePaletteTransferAndSetActorAlpha(a, c->f0, c->f10, (u32)c->f8, c->fc, o[0x21b]);
    UnitActor_SetRotation(c->f0, (u16)*(u32 *)(o + 0x200));
    UnitActor_SetScale(c->f0, *(u32 *)(o + 0x208), *(u32 *)(o + 0x20c));
}
