#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 f0; u8 pad4[4]; u8 w; } S;
typedef struct { u16 arr[0x400]; u16 cnt; } W;

extern W *Battle_GetAiTargetTileIndexList(S *s);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *p, u32 a);
extern u16 Unit_GetNthWeapon(u32 a, u32 b);
extern s32 Battle_BuildAbilityTileList(u8 *buf, u32 a, u16 b, u16 c, u32 d, u32 e, u32 f, s32 g, s32 h);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 BattleSlot_GetProperty(u32 a, u32 b);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *q, u32 x, u32 y, u32 n);
extern s32 Array_ContainsBytePair(u8 *b, s32 m, u32 x, u32 y);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL Battle_BuildAiAbilityOriginTileList(S *s, u16 a, u8 x, u8 y, u32 flag)
{
    u8 *base2;
    u32 lim;
    s32 n;
    u8 *q;
    s32 sy;
    u16 id;
    s32 i;
    u8 *base;
    W *w;
    s32 sx;
    w = Battle_GetAiTargetTileIndexList(s);
    q = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, s->f0);
    id = Unit_GetNthWeapon(s->f0, 0);
    sy = (s8)y;
    sx = (s8)x;
    base = (u8 *)s + 0x10008;
    base2 = (u8 *)s + 0x10808;
    n = Battle_BuildAbilityTileList(base, s->f0, id, a, 0x10, x, y, sx, sy);
    w->cnt = 0;
    lim = Unit_GetProperty(s->f0, 1);
    if (flag == 0) {
        lim = 0xff;
    } else {
        lim = BattleSlot_GetProperty(lim, 0x34);
    }
    lim &= 0xffff;
    i = 0;
    goto cond;
body:
    if (Battle_IsActorTileAllowedBySearchAndObjects(q, ((Pr *)base)[i].x, ((Pr *)base)[i].y, lim) != 0) {
        s32 m = Battle_BuildAbilityTileList(base2, s->f0, id, a, 1, ((Pr *)base)[i].x, ((Pr *)base)[i].y, sx, sy);
        if (m != 0 && Array_ContainsBytePair(base2, m, ((Pr *)base)[i].x, ((Pr *)base)[i].y) == 0) {
            w->arr[w->cnt++] = s->w * ((Pr *)base)[i].y + ((Pr *)base)[i].x;
        }
    }
    i++;
cond:
    if (i < n) goto body;
    return w->cnt != 0;
}
