#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
typedef struct { u8 p[0x10]; u32 f10; u16 h14; u16 h16; u8 b18; u8 b19; u8 b1a; u8 b1b; u32 f1c; u8 b20; } T;
typedef struct { u8 p[0x20]; u32 f20; u16 h24; } E;
typedef struct { u8 p[0x20]; u32 bits; } R;
typedef struct { u32 u; u8 b4; u8 b5; u8 b6[4]; u16 ha; u8 pc[0x70]; u16 h7c; } O;
typedef struct { u32 w; u8 pad[0xc]; u32 f10; u8 p14[4]; u8 b18; u8 b19; } LN;
typedef struct { u32 pad : 12; u32 b12 : 1; } BF;
extern s32 Battle_GetListedAiAbilityValue(O *o, u32 id);
extern s32 Unit_CalculateAbilityCost(u32 u, u32 id);
extern u8 *Battle_GetContext(void);
extern T *Battle_FindFreeActionCommand(u8 *g);
extern void Battle_AppendActionCommand(u8 *g, T *t);
extern s32 Ability_HasOperation0FWithTargetModeNineteen(u32 id);
extern s32 Battle_BuildAbilityTileList(u8 *p, u32 u, s32 r, u32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void Dir_ShufflePositions(u8 *p, s32 v);
extern R *AbilityData_GetRecord(u32 id);
extern u32 Unit_GetRandomStockItem(u32 u);
extern u32 Battle_GetAiAbilityEvaluationFlags(O *o);
extern s32 func_02046e88(u32 id);
extern s32 Unit_GetNthWeapon(u32 u, s32 v);
extern u8 *Unit_GetProperty(u32 u, s32 v);
extern s32 Unit_GetBattleSlotProperty(u32 u, s32 v);
extern s32 Unit_FindAtTile(u32 a, u32 b);
extern s32 Battle_FindAiActionCandidateIndexByKey(O *o, s32 n);
extern E *Battle_GetAiActionCandidateByIndex(O *o, s32 k);
extern s32 Battle_FindNextAiActionCandidateForUnit(O *o, s32 k, s32 n);
s32 Battle_QueueAiAbilityAction(O *o, u32 id, u32 x, u32 y)
{
    s32 lo, v;
    T *t;
    u8 *p;
    lo = Battle_GetListedAiAbilityValue(o, id);
    v = Unit_CalculateAbilityCost(o->u, id);
    if (v != 0) {
        s32 s = o->h7c - v;
        if (s < 0) s = 0;
        o->h7c = s;
    }
    t = Battle_FindFreeActionCommand(Battle_GetContext());
    t->b1b |= 1;
    Battle_AppendActionCommand(Battle_GetContext(), t);
    t->f10 = 0x80000000;
    t->h16 = id;
    t->h14 = lo;
    t->b18 = x;
    t->b19 = y;
    t->f1c = 0;
    t->b20 = 0;
    if (Ability_HasOperation0FWithTargetModeNineteen(id) != 0) {
        u32 w = o->b5;
        u32 hx = o->b4;
        s32 rr;
        p = (u8 *)o + 8 + 0x10000;
        rr = Battle_BuildAbilityTileList(p, o->u, 0, id, 0, hx, w, (s8)hx, (s8)w);
        if (rr != 0) {
            Dir_ShufflePositions(p, rr);
            t->b18 = p[0];
            t->b19 = p[1];
        }
    }
    t->b20 = AbilityData_GetRecord(t->h16)->p[0xf];
    if (t->b20 == 6) *(u16 *)&t->f1c = Unit_GetRandomStockItem(o->u);
    if (o->ha & 4) {
        t->b20 = 9;
        goto end;
    }
    if ((Battle_GetAiAbilityEvaluationFlags(o) & 0x40) == 0) goto end;
    if ((o->ha & 8) == 0) goto end;
    if (func_02046e88(id) == 0) goto end;
    {
        s32 cnt;
        u32 sx;
        u32 sy;
        u8 *pp;
        s32 i;
        s32 fl;
        s32 k;
        u8 *q;
        s32 nb;
        s32 r;
        LN *n;
        E *e;
        pp = (u8 *)o + 8 + 0x10000;
        r = Unit_GetNthWeapon(o->u, 0);
        cnt = Battle_BuildAbilityTileList(pp, o->u, r, id, 1, x, y, (s8)x, (s8)y);
        fl = 1;
        q = Unit_GetProperty(o->u, 1);
        sx = Unit_GetBattleSlotProperty(o->u, 0x2e) & 0xff;
        sy = Unit_GetBattleSlotProperty(o->u, 0x2f) & 0xff;
        n = *(LN **)(Battle_GetContext() + 0xc000 + 0x92c);
        goto c0;
    b0:
        if (n->f10 == 0x40000000) {
            q[8] = n->b18;
            q[9] = n->b19;
        }
        n = *(LN **)n;
    c0:
        if (n != 0) goto b0;
        i = 0;
        goto c1;
    b1:
        nb = Unit_FindAtTile(pp[i * 2], pp[i * 2 + 1]);
        if (nb == 0) goto n1;
        k = Battle_FindAiActionCandidateIndexByKey(o, nb);
        goto c2;
    b2:
        e = Battle_GetAiActionCandidateByIndex(o, k);
        if (e->h24 == id) {
            if ((e->f20 & 4) == 0) { fl = 0; goto n1; }
        }
        k = Battle_FindNextAiActionCandidateForUnit(o, k, nb);
    c2:
        if (k >= 0) goto b2;
    n1:
        i++;
    c1:
        if (i < cnt && fl != 0) goto b1;
        q[8] = sx;
        q[9] = sy;
        if (fl != 0) t->b20 = 2;
    }
    end:
    return 1;
}
