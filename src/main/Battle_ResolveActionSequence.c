#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; void (*wait)(u32 n); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } G;
typedef struct Nd { struct Nd *next; } Nd;
typedef struct { u8 pad[0x14]; Nd *f14; u8 pad2[4]; u16 h1c; } O;
typedef struct { u16 a : 3; u16 f : 5; u16 c : 8; } H2;
typedef struct {
    u8 pad0[2];
    u16 h2;
    u8 pad4[8];
    s32 fc;
    u8 pad10[4];
    u8 b14;
    u8 pad15[0x1c - 0x15];
} L;
typedef struct { u8 pad[0x14]; u32 f14; } Q;
typedef struct { u32 w[14]; } Ent;
typedef struct {
    u8 pad0[0x1a];
    u8 cnt : 4;
    u8 pad1 : 4;
    u8 pad2[0x2e - 0x1b];
    u16 h2e;
    u8 pad3[0x35 - 0x30];
    u8 b35;
    u8 pad4[0x60 - 0x36];
    Ent ent[5];
} P;
typedef struct { u8 pad[0x10]; u16 h10; } D;

extern u8 *Mem_AllocHeap5(u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern Q *Unit_GetProperty(u32 a, u32 k);
extern u32 Battle_ResolveActionWithWeaponOverride(O *a, G *g, L *l, u32 p5, u8 p6, u8 p7, u16 z1, u32 p8, void *buf, u32 f, u32 z2, u32 z3, u32 sz, u32 z4);
extern s32 Ability_UsesContiguousTargetDisplacement(u32 id);
extern void Battle_DisplaceContiguousActionTargets(G *g, O *a, void *buf, u32 p8);
extern void Battle_ReleaseActionResultNode(O *a, void *p);
extern P *Battle_GetActionResultList(O *a);
extern P *Battle_GetNextActionResultNode(O *a, P *p);
extern P *Battle_GetPrimaryActionUnitList(P *p);
extern P *Battle_GetNextActionUnitEntry(P *p, P *q);
extern void MATH_QSort(void *a, u32 b, u32 c, void *cb, u32 d);
extern void Battle_MoveDisplacementMarksToFinalUnitResults(P *p);
extern void Battle_ResolveQueuedFollowupActions(O *a, G *g, u8 p6, u8 p7, s32 p8, void *buf);
extern void Battle_ResolveQueuedStateChangeResultsAndDrops(G *g, O *a, void *buf);
extern void Battle_ResolveQueuedUnitSelfEffects(O *a, G *g, void *buf);
extern void BattleVisual_LearnAbilitiesAndAppendNotifications(O *a);
extern void Mem_Free(void *p);
extern s32 Battle_CompareResultStepsByPreferredItem(void *a, void *b);
extern D gBattleControl;

u32 Battle_ResolveActionSequence(O *a, G *g, L *l, s32 n, u32 p5, u8 p6, u8 p7, u32 p8)
{
    u8 *buf;
    u32 found;
    s32 i;
    s32 j;
    Q *q;
    u32 r4;
    P *s30;
    P *s2c;
    P *x;
    P *y;
    u32 off;
    u8 *lp;
    Nd *nd;
    Nd *nx;

    buf = Mem_AllocHeap5(0x3d8);
    i = found = 0;
    goto c1;
b1:
    if (l[i].b14 == 9) {
        found = 1;
        goto x1;
    }
    i++;
c1:
    if (i < n) goto b1;
x1:
    MI_CpuFill8(buf, 0, 0x3d8);
    MI_CpuFill8(a, 0, 0x20);
    q = Unit_GetProperty(p5, 1);
    a->h1c = l->fc;
    i = r4 = 0;
    goto c2;
b2:
    if (r4 & 1) l[i].h2 |= 0x200;
    off = i * 0x1c;
    lp = (u8 *)l + 0xc;
    if (*(s32 *)(lp + off) >= 0x289 && *(s32 *)(lp + off) <= 0x289 + 0xc) q->f14 |= 1 << (*(s32 *)(lp + off) - 0x289);
    r4 = Battle_ResolveActionWithWeaponOverride(a, g, (L *)((u8 *)l + off), p5, p6, p7, 0, p8, buf, ((H2 *)((u8 *)l + off + 2))->f != 0, 0, 0, 0x1000, 0);
    if (Ability_UsesContiguousTargetDisplacement((u16)*(s32 *)(lp + off)) != 0) Battle_DisplaceContiguousActionTargets(g, a, buf, p8);
    if (found != 0 && (r4 & 2) && a->f14 != 0) {
        nd = a->f14;
        goto cn;
bn:
        nd = nx;
cn:
        nx = nd->next;
        if (nx != 0) goto bn;
        Battle_ReleaseActionResultNode(a, nd);
    }
    g->vt->wait(1);
    i++;
c2:
    if (i < n) goto b2;
    if (((H2 *)&l->h2)->f == 4) {
        s30 = Battle_GetActionResultList(a);
        s2c = Battle_GetNextActionResultNode(a, s30);
        x = Battle_GetPrimaryActionUnitList(s30);
        y = Battle_GetPrimaryActionUnitList(s2c);
        goto c3;
b3:
        j = 0;
        goto c4;
b4:
        x->ent[x->cnt++] = y->ent[j];
        j++;
c4:
        if (j < y->cnt) goto b4;
        x->ent[4] = y->ent[4];
        x = Battle_GetNextActionUnitEntry(s30, x);
        y = Battle_GetNextActionUnitEntry(s2c, y);
c3:
        if (x != 0 && y != 0) goto b3;
        Battle_ReleaseActionResultNode(a, s2c);
        if (s30->b35 != 1) s30->b35 = 9;
        gBattleControl.h10 = s30->h2e;
        x = Battle_GetPrimaryActionUnitList(s30);
        goto c5;
b5:
        MATH_QSort((u8 *)x + 0x98, x->cnt - 1, 0x38, Battle_CompareResultStepsByPreferredItem, 0);
        x = Battle_GetNextActionUnitEntry(s30, x);
c5:
        if (x != 0) goto b5;
        Battle_MoveDisplacementMarksToFinalUnitResults(s30);
    }
    i = 0;
    goto c6;
b6:
    if (l[i].b14 == 2) Battle_ResolveActionWithWeaponOverride(a, g, &l[i], p5, p6, p7, 0, p8, buf, 0, 0, 0, 0x1000, 1);
    i++;
c6:
    if (i < n) goto b6;
    Battle_ResolveQueuedFollowupActions(a, g, p6, p7, p8, buf);
    ((u32 *)g)[0xc930 / 4] &= ~0x40000000;
    if (p8 == 0) {
        Battle_ResolveQueuedStateChangeResultsAndDrops(g, a, buf);
        Battle_ResolveQueuedUnitSelfEffects(a, g, buf);
    }
    BattleVisual_LearnAbilitiesAndAppendNotifications(a);
    Mem_Free(buf);
    return 1;
}
