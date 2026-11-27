#include "types.h"
typedef struct { u8 pad[2]; u16 h2; } K;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } V;
extern K *AbilityEntry_GetData(s32 k);
extern u32 UnitActor_ResolveActionAnimation(u8 *o, s32 op, u32 id, s32 mode, u16 *a, u16 *b);
extern u8 *UnitActor_GetUnit(u8 *o);
extern u32 Unit_ResolveSpriteResource(u8 *o, s32 x);
extern void UnitActor_PreloadAnimation(u32 a, u8 *o, u32 r, s32 z);
extern void UnitActor_RequestCachedAnimationLayerChangeDefault(u32 a, u8 *o, s32 b, u32 r, u32 h1, u32 h2, s32 z);
extern void UnitActor_SetCachedAnimationLayerItemPaletteOffset(u8 *o, u32 r, u32 id, s32 i, BOOL f);
u32 UnitActor_PrepareAbilityAnimation(u32 a, u8 *o, u32 id, s32 k, s32 unused, s32 *out, V *v)
{
    u16 he;
    u16 hc;
    u32 r = 0;
    K *kk;
    *out = 0;
    if (k == 0) return 0xff;
    kk = AbilityEntry_GetData(k);
    if (kk == 0) return 0xff;
    r = UnitActor_ResolveActionAnimation(o, kk->h2, id, 1, &he, &hc);
    if (r == 0xff) return 0xff;
    if ((u16)(Unit_ResolveSpriteResource(UnitActor_GetUnit(o), 0) + 0xff86) <= 1) {
        if (r == 0x36) r = 7;
    }
    UnitActor_PreloadAnimation(a, o, r, 0);
    if (he != 0) {
        UnitActor_RequestCachedAnimationLayerChangeDefault(a, o, 1, r, (u32)he, (u32)hc, 0);
        *out = 1;
        v->cb(1);
    }
    if (id != 0 && he != 0) {
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(o, r, id, 1, (*(u16 *)(o + 0xda) & 4) != 0);
    }
    return r;
}
