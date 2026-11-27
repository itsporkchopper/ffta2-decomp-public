#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern s32 Unit_HasRecordedReactionAbilityActivation(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern s32 Ability_UsesCurrentUnitFlagsForReactionCheck(u32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(u32 a, u32 b, u32 c, u32 d, s32 e, s32 f, u32 g, void *h);
extern s32 Battle_CheckReactionAbilityWithFlagSet(u32 a, u32 b, u32 c, u32 d, s32 e, s32 f, u32 g, void *h, void *i);
extern void MI_CpuCopy8(u32 a, void *b, u32 n);
extern u32 Unit_CalculateAbilityCost(u32 a, u32 b);
typedef struct { u8 p[0x10]; u32 b[3]; u8 pad[0x10]; } E;
typedef struct { u8 p0[0x10]; u32 f10; u32 pad; u32 f18; u32 f1c; u32 f20; u16 f24; } S;
#pragma opt_strength_reduction off

void Battle_ApplyAiReactionAbilityFlags(u32 *a, S *s, s32 c, E *d, s32 n)
{
    u32 buf[3];
    u16 v;
    s32 i;
    u32 j;
    u32 t;
    if (c != 0) {
        if (Unit_HasRecordedReactionAbilityActivation(s->f10) == 0) return;
    }
    if (s->f20 & 8) return;
    v = Unit_GetProperty(s->f10, 0x28);
    t = v;
    if (t == 0) return;
    switch (t) {
    case 0x336: case 0x337: case 0x338: case 0x339:
    case 0x341: case 0x343: case 0x344: case 0x346:
    case 0x348: case 0x34a: case 0x34b: case 0x34c:
        return;
    default:
        break;
    }
    if (Ability_UsesCurrentUnitFlagsForReactionCheck(t) != 0) {
        if (Battle_CheckReactionAbilityFromUnitFlags(a[0], s->f10, 0xff, 0xff, -1, -1, s->f24, &v) == 0) return;
    } else {
        MI_CpuCopy8(Unit_GetProperty(s->f10, 0x27), buf, 0xc);
        i = 0;
        goto c0;
    b0:
        j = 0;
        goto c1;
    b1:
        buf[j] &= ~d[i].b[j];
        j++;
    c1:
        if (j < 3) goto b1;
        i++;
    c0:
        if (i < n) goto b0;
        if (Battle_CheckReactionAbilityWithFlagSet(a[0], s->f10, 0xff, 0xff, -1, -1, s->f24, &v, buf) == 0) return;
    }
    switch (v) {
    case 0x33c: case 0x33d: case 0x33f: case 0x349:
        s->f20 |= 0x10;
        return;
    case 0x340: {
        u32 r = Unit_CalculateAbilityCost(s->f10, s->f24);
        if (r <= Unit_GetProperty(s->f10, 0x1f)) s->f20 |= 0x20;
        return;
    }
    default:
        s->f20 |= 8;
        s->f18 = 0;
        return;
    }
}
