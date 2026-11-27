#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern u8 *AbilityData_GetRecord(s32 a);
extern void Unit_GetTilePosition(s32 a, u8 *b, u8 *c);
extern s32 Unit_GetNthWeapon(s32 a, s32 b);
extern s32 Battle_CollectUnitFootprintTargetTiles(void *buf, s32 o, s32 x, s32 y, s32 fl);
extern s32 Battle_BuildAbilityTileList(void *buf, s32 o, s32 v, s32 w, s32 one, u8 x, u8 y, s8 h, s8 k);
extern void *Mem_AllocHeap5(s32 n);
extern void *UnitActorManager_FindActorCoveringTile(void *a, u32 b, u32 c);
extern s32 UnitActor_GetUnit(void *a);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 o, u32 w, s32 v);
extern s32 Array_ContainsS32(s32 *a, s32 n, s32 v);
extern s32 Battle_GetAbilityTargetResultClass(void *g, u32 w, s32 o, s32 t);
extern void Mem_Free(void *p);
typedef struct { u32 pad : 1; u32 b1 : 1; } Fl;
typedef struct { u8 pad[0x20]; Fl f20; } Inf;
static inline s32 chk(s32 v)
{
    return (Unit_GetProperty(v, 8) & 0x20) != 0;
}
s32 Battle_CollectAbilityTargetUnits(s32 *out, u8 *g, s32 obj, void *cmp, u32 *wp, s8 h, s8 k, s32 fl)
{
    s32 i;
    s32 n;
    s32 v24;
    u8 x, y;
    s32 *buf;
    void *p;
    s32 cnt;
    s32 t;
    Inf *info;
    info = (Inf *)AbilityData_GetRecord(*wp);
    Unit_GetTilePosition(obj, &x, &y);
    v24 = Unit_GetNthWeapon(obj, 0);
    if (fl != 0) {
        n = Battle_CollectUnitFootprintTargetTiles(0, obj, x, y, fl);
    } else {
        n = Battle_BuildAbilityTileList(0, obj, v24, (u16)*wp, 1, x, y, h, k);
    }
    if (n == 0) return 0;
    buf = Mem_AllocHeap5(n * 2);
    if (fl != 0) {
        Battle_CollectUnitFootprintTargetTiles(buf, obj, x, y, fl);
    } else {
        Battle_BuildAbilityTileList(buf, obj, v24, (u16)*wp, 1, x, y, h, k);
    }
    cnt = 0;
    i = 0;
    goto cond;
body:
    p = UnitActorManager_FindActorCoveringTile(g + 0x1b8 + 0x9c00, ((u8 *)buf)[i * 2], ((u8 *)buf)[i * 2 + 1]);
    if (p == 0) goto next;
    if (chk(UnitActor_GetUnit(p))) goto next;
    if (p == cmp) {
        if (Battle_HasWeaponAttackAreaExpansion(obj, (u16)*wp, v24) == 0 && info->f20.b1 == 0) goto next;
    }
    t = UnitActor_GetUnit(p);
    if (Array_ContainsS32(out, cnt, t) != 0) goto next;
    if (Battle_GetAbilityTargetResultClass(g, (u16)*wp, obj, t) == 0) goto next;
    out[cnt] = UnitActor_GetUnit(p);
    cnt++;
next:
    i++;
cond:
    if (i < n) goto body;
    Mem_Free(buf);
    return cnt;
}
