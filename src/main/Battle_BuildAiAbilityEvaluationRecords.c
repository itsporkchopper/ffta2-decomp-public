#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct { u16 id; u16 pad; u32 w4; } T;
typedef struct { u8 p0[0xc]; u32 f0c; u32 f10; u32 f14; u8 b18; u8 b19; u8 p1[2]; } E;

extern s32 Ability_IsKindNine(u32);
extern s32 Ability_IsKindTen(u32);
extern s32 Ability_HasEffectOperation9F(u32);
extern s32 Ability_UsesMapObjectPlacementTargeting(u32);
extern s32 Ability_HasEffectOperation2COr3DOr0C(u32);
extern s32 Ability_HasEffectOperation0F(u32);
extern s32 Ability_HasOperation0FWithTargetModeNineteen(u32);
extern s32 Battle_BuildAbilityTileList(s32, s32, s32, u32, s32, s32, s32, s32, s32);
extern s32 Ability_IsKindTwo(u32);
extern s32 Ability_IsKindEight(u32);
extern s32 Ability_PassesRestrictedAiAbilityFilter(u32);
extern s32 Battle_CalculateAiAbilityRangeEstimate(void *, void *, u32, s32);

s32 Battle_BuildAiAbilityEvaluationRecords(E *out, s32 max, void *x, u16 t, T *tab, s32 cnt, u16 *flags, s32 d, s32 h)
{
    s32 n;
    s32 v;
    u16 fl;
    s32 i;
    s32 o;
    fl = 0;
    n = fl;
    i = fl;
    goto cond;
body:
    if (Ability_IsKindNine(tab[i].id) != 0) fl |= 1;
    if (Ability_IsKindTen(tab[i].id) != 0) fl |= 2;
    if (Ability_HasEffectOperation9F(tab[i].id) != 0) fl |= 4;
    if (Ability_UsesMapObjectPlacementTargeting(tab[i].id) != 0) fl |= 0x20;
    if (Ability_HasEffectOperation2COr3DOr0C(tab[i].id) != 0) fl |= 0x100;
    if (Ability_HasEffectOperation0F(tab[i].id) != 0) {
        if (Ability_HasOperation0FWithTargetModeNineteen(tab[i].id) != 0) {
            if (Battle_BuildAbilityTileList(0, 0, 0, tab[i].id, 0, 0, 0, 0, 0) <= 0) goto next;
        }
        fl |= 0x10;
    }
    if (Ability_IsKindTwo(tab[i].id) != 0) fl |= 0x40;
    if (Ability_IsKindEight(tab[i].id) != 0) fl |= 0x80;
    if (Ability_IsKindNine(tab[i].id) != 0) goto next;
    if (Ability_IsKindTwo(tab[i].id) != 0) goto next;
    if (Ability_IsKindEight(tab[i].id) != 0) goto next;
    if (d != 0 && Ability_PassesRestrictedAiAbilityFilter(tab[i].id) == 0) goto next;
    o = n * 0x1c;
    *(T *)((u8 *)out + o + 0x10) = tab[i];
    *(u32 *)((u8 *)out + o + 0xc) = tab[i].id;
    v = Battle_CalculateAiAbilityRangeEstimate(x, t, tab[i].id, h);
    if (v > 0xff) v = 0xff;
    if (v < 0) v = 0;
    *((u8 *)out + o + 0x18) = v;
    if (Ability_HasEffectOperation2COr3DOr0C(tab[i].id) != 0) *((u8 *)out + o + 0x19) = 1;
    n++;
next:
    i++;
cond:
    if (i < cnt && n < max) goto body;
    *flags |= fl;
    return n;
}
