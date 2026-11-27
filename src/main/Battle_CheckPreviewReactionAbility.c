#include "types.h"
extern s32 Battle_CheckReactionAbilityFromUnitFlags(s32 a, s32 b, u8 c, u8 d, s8 e, s8 f, u16 g, u16 *h);
extern u32 BattleResult_GetOutcomeFlags(void *arr, s32 n);
extern s32 Ability_UsesCurrentUnitFlagsForReactionCheck(u32 a);
extern s32 Ability_RequiresFirstValueChannelReactionPreviewGate(u32 a);
extern s32 Ability_UsesDualPositiveValueReaction(u32 a);
extern u32 Unit_GetProperty(s32 a, s32 b);
extern void MI_CpuCopy8(u32 src, void *dst, s32 n);
extern s32 Battle_CheckReactionAbilityWithFlagSet(s32 a, s32 b, u8 c, u8 d, s8 e, s8 f, u16 g, u16 *h, u32 *buf);
typedef struct { u32 pad : 10; u32 b10 : 1; } F28;
typedef struct { u32 w[4]; u32 f10[3]; u32 f1c[3]; F28 f28; } E;
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off


s32 Battle_CheckPreviewReactionAbility(E *arr, s32 n, s32 p2, s32 p3, u8 a, u8 b, s8 pc, s8 pd, u16 e, u16 *p)
{
    u32 fl;
    s32 x3;
    E *ep;
    u32 m;
    u32 buf[3];
    s32 a3;
    s32 i;
    u32 t;
    u32 j;
    s32 r;
    s32 a2;
    s32 x2;
    s8 d;
    s8 c;
    s32 v;
    c = pc;
    d = pd;
    a2 = p2;
    a3 = p3;
    x2 = a2;
    x3 = a3;
    r = Battle_CheckReactionAbilityFromUnitFlags(x2, x3, a, b, c, d, e, p);
    fl = BattleResult_GetOutcomeFlags(arr, n);
    if (Ability_UsesCurrentUnitFlagsForReactionCheck(*p) == 0) {
        MI_CpuCopy8(Unit_GetProperty(a3, 0x27), buf, 12);
        i = 0;
        goto c1;
b1:     ep = &arr[i];
        j = 0;
        goto c2;
b2:     t = buf[j];
        buf[j] = t & ~arr[i].f10[j];
        j++;
c2:     if (j < 3) goto b2;
        i++;
c1:     if (i < n) goto b1;
        x2 = a2;
        x3 = a3;
        r = Battle_CheckReactionAbilityWithFlagSet(x2, x3, a, b, c, d, e, p, buf);
    }
    if (r != 0) {
        v = *p;
        m = fl & 7;
        v -= 0x36;
        v -= 0x300;
        switch (v) {
        case 12:
            if (!((fl & 0x100) && m == 1)) {
                r = 0;
                break;
            }
            r = 0;
            i = 0;
            goto c3;
b3:         if (arr[i].f28.b10) { r = 1; break; }
            i++;
c3:         if (i < n) goto b3;
            fl = fl;
            break;
        case 0: case 1: case 2: case 11: case 13: case 16: case 18: case 20: case 21: case 22:
            if (fl & 0x1000) r = 0;
            break;
        default:
            break;
        }
    }
    if (r != 0) {
        if (Ability_RequiresFirstValueChannelReactionPreviewGate(*p) != 0 || Ability_UsesDualPositiveValueReaction(*p) != 0) {
            if ((fl & 7) != 1 || (fl & 0x100) == 0) r = 0;
            if (Ability_UsesDualPositiveValueReaction(*p) != 0 && (fl & 0x40)) r = 1;
        }
    }
    return r;
}
