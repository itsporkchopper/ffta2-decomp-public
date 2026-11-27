#include "types.h"
typedef struct { u8 pad[4]; u16 h4; } A;
typedef struct { u8 pad[0x20]; u32 lo : 21; u32 f : 1; } B;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } V;
extern A *SystemData_GetAbilityVisualEntry(u32 h);
extern B *AbilityData_GetRecord(u32 h);
extern u32 UnitActor_ResolveActionAnimation(u8 *o, s32 op, u32 id, u8 mode, u16 *a, u16 *b);
extern u8 *UnitActor_GetUnit(u8 *o);
extern u32 Unit_ResolveSpriteResource(u8 *o, s32 x);
extern void UnitActor_PreloadAnimation(u32 a, u8 *o, u32 r, s32 z);
extern s32 UnitActor_RequestCachedAnimationLayerChangeDefault(u32 a, u8 *o, s32 b, u32 r, u32 h1, u32 h2, s32 z);
extern s32 UnitActor_RequestCachedAnimationLayerChange(u32 a, u8 *o, s32 b, u32 r, u32 h1, u32 h2, s32 z, s32 y, s32 x);
extern void UnitActor_SetCachedAnimationLayerItemPaletteOffset(u8 *o, u32 r, u32 id, s32 i, BOOL f);
u32 UnitActor_PrepareWeaponAnimationLayers(u32 a, u8 *o, u32 id, u16 k, u16 h, u8 mode, s32 flag, V *v)
{
    u16 b1;
    u16 b2;
    u16 b3;
    u16 b4;
    u32 r;
    s32 op;
    op = SystemData_GetAbilityVisualEntry(h)->h4;
    if (op == 0xffff) {
        if (AbilityData_GetRecord(h)->f && flag != 0) op = 0xfffd;
    }
    if (flag != 0) {
        r = UnitActor_ResolveActionAnimation(o, op, k, mode, &b1, &b2);
    } else {
        r = UnitActor_ResolveActionAnimation(o, op, id, mode, &b1, &b2);
    }
    if ((u16)(Unit_ResolveSpriteResource(UnitActor_GetUnit(o), 0) + 0xff86) <= 1) {
        if (r == 0x36) r = 7;
    }
    if (r == 0xff) goto end;
    UnitActor_PreloadAnimation(a, o, r, 0);
    if (id == 0 || b1 == 0) goto end;
    if (flag != 0) {
        UnitActor_ResolveActionAnimation(o, op, id, mode, &b3, &b4);
w1:
        if (UnitActor_RequestCachedAnimationLayerChange(a, o, 1, r, b3, b4, 0, 1, 1) == 0) {
            v->cb(1);
            goto w1;
        }
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(o, r, id, 1, (*(u16 *)(o + 0xda) & 4) != 0);
        if (b3 == b1) goto end;
w2:
        if (UnitActor_RequestCachedAnimationLayerChange(a, o, 2, r, b1, b2, 0, 1, 1) == 0) {
            v->cb(1);
            goto w2;
        }
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(o, r, k, 2, (*(u16 *)(o + 0xda) & 4) != 0);
    } else {
w3:
        if (UnitActor_RequestCachedAnimationLayerChangeDefault(a, o, 1, r, b1, b2, 0) == 0) {
            v->cb(1);
            goto w3;
        }
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(o, r, id, 1, (*(u16 *)(o + 0xda) & 4) != 0);
    }
end:
    return r;
}
