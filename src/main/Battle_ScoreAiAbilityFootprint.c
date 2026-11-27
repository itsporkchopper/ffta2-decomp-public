#include "types.h"
typedef struct { u32 pad[8]; u32 f20; } O;
typedef struct { u32 pad[8]; u32 b0 : 1; u32 b1 : 1; } P;
extern P *AbilityData_GetRecord(u32 a);
extern u32 Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u32 a, u32 b);
extern u32 Battle_FindFilteredUnitAtFootprintTile(u32 self, u32 a, u32 b, u32 c, u32 e);
extern O *Battle_FindAiAbilityUnitRecord(u32 *s, u32 a, u32 b);
extern s32 Battle_IsAiAbilityTargetRecordAllowed(u32 *s, u32 a, u32 b, O *o);
extern s32 func_020c0b90(u32 *s, u32 a, u8 *p, u32 n);
extern s32 func_02062228(u32 a, u32 b);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 a, u32 b);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern void Dir_GetDelta(s32 t, s8 *x, s8 *y);
extern s32 abs(s32 v);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_ScoreAiAbilityFootprint(u32 *s, u8 *a, s32 n, u16 d3, u8 e0, u8 f0, u32 g0)
{
    u32 g;
    u32 w;
    s32 total;
    P *r;
    u32 e, f;
    u32 t;
    O *o;
    s32 i;
    s32 k, fl;
    s8 dx, dy, vx, vy;
    r = AbilityData_GetRecord(d3);
    w = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, *s);
    i = total = 0;
    e = e0;
    f = f0;
    g = g0;
    goto cond;
body:
    {
        t = Battle_FindFilteredUnitAtFootprintTile(g, a[i * 2], a[i * 2 + 1], e, f);
        if (t == 0) goto next;
        o = Battle_FindAiAbilityUnitRecord(s, d3, t);
        if (o == 0) goto next;
        if (o->f20 & 0x200) goto next;
        if (o->f20 & 8) return 0;
        if (r->b1 == 0 && t == *s) return 0;
        fl = Battle_IsAiAbilityTargetRecordAllowed(s, d3, t, o) == 0 ? 1 : 0;
        if (t == *s && fl) {
            if (func_020c0b90(s, w, a, n) == 0) return 0;
        }
        if (o->f20 & 2) return 0;
        k = 0;
        if (fl != 0) {
            if ((o->f20 & 1) == 0 && (o->f20 & 0x100) == 0) return 0;
            if (func_02062228(t, *s) != 0) {
                if (Unit_PassesObserverHiddenStateFilter(*s, t) == 0) goto next;
            }
            {
                u8 m = Unit_GetBattleSlotProperty(t, 0x30);
                s32 tt;
                dx = a[i * 2] - e;
                dy = a[i * 2 + 1] - f;
                tt = Dir_FromDelta(dx, dy);
                if (tt == m) {
                    k = 3;
                } else {
                    Dir_GetDelta(tt, &dx, &dy);
                    Dir_GetDelta(m, &vx, &vy);
                    if (!(dx == vx && dy == vy)) k = 2;
                }
            }
        } else {
            if (o->f20 & 1) return 0;
            if (func_02062228(t, *s) != 0) {
                if (Unit_PassesObserverHiddenStateFilter(*s, t) != 0) return 0;
            }
            k = 1;
        }
        if (o != 0 && (o->f20 & 0x10)) {
            s32 ax = abs(Unit_GetBattleSlotProperty(t, 0x2e) - e);
            s32 ay = abs(Unit_GetBattleSlotProperty(t, 0x2f) - f);
            if (ax + ay <= 2 && !(ax != 0 && ay != 0)) {
                if (d3 != 0x31f) return 0;
                k = 0;
            }
        }
        total = total + k + 1;
    }
next:
    i++;
cond:
    if (i < n) goto body;
    return total;
}
