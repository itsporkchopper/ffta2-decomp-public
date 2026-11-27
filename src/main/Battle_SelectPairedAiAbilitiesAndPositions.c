#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_propagation off
typedef struct N { struct N *next; u8 p0[0xc]; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u16 f24; } N;
typedef struct { u32 f0; u16 h4; u16 pad; } E;
typedef struct { u8 a, b; } Pr;
typedef struct { u32 f0; u8 f4, f5, f6, f7, f8, f9, pa, pb; } R;
typedef struct { u8 p0[4]; u8 b4, b5; u8 p1[0x74]; u16 h7a; u8 p2[0x2008 - 0x7c + 0x80]; } S;
extern N **Battle_GetCurrentAiActionList(u32 s);
extern s32 Ability_IsKindTen(u32 a);
extern u8 *Unit_GetProperty(u32 a, s32 b);
extern void Battle_ToggleAiWorkingListBank(u8 *s);
extern u8 *Battle_GetCurrentAiAbilityList(u8 *s);
extern void List_RemoveAllAndUpdateHead(u8 *s);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Battle_BuildUnitAiAbilityEvaluationRecords(u32 a, u8 *b, s32 c, s32 d, s32 e, u16 *f);
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern s32 Battle_BuildFilteredAiAbilityList(u8 *s, s32 a);
extern s32 Unit_TestFlag(u32 a, s32 b);
extern s32 Battle_BuildAiActionCandidatesForUnits(u8 *s, s32 a, s32 b, s32 c, u32 d);
extern void Battle_ScoreAndSortAiActionCandidates(u8 *s, s32 a);
extern s32 Battle_SelectAiActionAbilityAndPosition(u8 *s, s32 a, s32 b, s32 c, u16 *o, u8 *p, u8 *q);
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(u8 *s, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h);
s32 Battle_SelectPairedAiAbilitiesAndPositions(u8 *self, s32 a, s32 b, s32 c, u16 *oa, u16 *ob, u8 *r9, u8 *r11, u8 *s4, u8 *s5)
{
    E *tab;
    s32 s28;
    u8 *q;
    R *r8;
    u8 pr[2];
    s32 r;
    u16 hh;
    s32 i;
    u32 fl;
    E *r6;
    u32 so;
    N *n;
    E *t1;
    R rec[12];
    *oa = *ob = 0;
    *(u16 *)(self + 0x7a) = 0;
    n = *Battle_GetCurrentAiActionList((u32)self);
    goto c1;
b1:
    if (Ability_IsKindTen(n->f24) != 0) {
        i = (*(u16 *)(self + 0x7a))++;
        t1 = (E *)(self + 0x2088) + i;
        t1->f0 = n->f10;
        t1->h4 = n->f24;
    }
    n = n->next;
c1:
    if (n != 0) goto b1;
    pr[0] = self[4];
    i = 0;
    s28 = 0;

    pr[1] = self[5];
    goto c2;
b2:
    r8 = &rec[i];
    r8->f8 = r8->f9 = 0xff;
    r6 = &((E *)(self + 0x2088))[i];
    r8->f0 = Battle_SelectAiAbilityTargetPositionAndMarkFailure(self, r6->h4, r6->f0, b, c, r9 ? &r8->f4 : 0, r9 ? &r8->f6 : 0, pr, &r8->f8);
    i++;
c2:
    if (i < *(u16 *)(self + 0x7a)) goto b2;
    fl = *(u32 *)(self + 0x11008);
    if ((fl & 1) == 0) {
        if (r11 == 0) goto r0;
        if ((fl & 2) == 0) goto r0;
        i = 0;
        goto c3;
    b3:
        r8 = &rec[i];
        if (r8->f0 == 1 || r8->f0 == 3) {
            if (r8->f8 != 0xff) {
                *(Pr *)r11 = *(Pr *)&r8->f8;
                return 3;
            }
        }
        i++;
    c3:
        if (i < *(u16 *)(self + 0x7a)) goto b3;
    r0:
        return 0;
    }
    *(u32 *)(self + 0x11008) = 1;
    so = *(u32 *)self;
    q = Unit_GetProperty(so, 1);
    Battle_ToggleAiWorkingListBank(self);
    tab = (E *)(self + 0x2088);
    i = 0;
    goto c4;
b4:
    r6 = &tab[i];
    r8 = &rec[i];
    List_RemoveAllAndUpdateHead(Battle_GetCurrentAiAbilityList(self));
    MI_CpuFill8(Battle_GetCurrentAiActionList((u32)self), 0, 0x6c08);
    *(u16 *)(Battle_GetCurrentAiAbilityList(self) + 6) = Battle_BuildUnitAiAbilityEvaluationRecords(tab[i].f0, Battle_GetCurrentAiAbilityList(self) + 8, 0x20, 1, 0, &hh);
    *(u32 *)self = tab[i].f0;
    self[4] = Unit_GetBattleSlotProperty(tab[i].f0, 0x2e);
    self[5] = Unit_GetBattleSlotProperty(tab[i].f0, 0x2f);
    r = 0;
    switch (rec[i].f0) {
    case 1:
        q[8] = r8->f6;
        q[9] = r8->f7;
    case 2:
        if (Battle_BuildFilteredAiAbilityList(self, 0) <= 0) goto nx;
        if (Battle_BuildAiActionCandidatesForUnits(self, 3, Unit_TestFlag(so, 0x1e), Unit_TestFlag(so, 0x1d), so) <= 0) goto nx;
        Battle_ScoreAndSortAiActionCandidates(self, 0);
        Battle_ScoreAndSortAiActionCandidates(self, a);
        r = Battle_SelectAiActionAbilityAndPosition(self, b, c, (s32)s5, ob, s4, 0);
    }
    if (r != 2) goto nx;
    s28 = r8->f0;
    if (s28 == 2) {
        *(Pr *)r9 = *(Pr *)&r8->f4;
        *oa = r6->h4;
    }
    if (s28 == 1) {
        *(Pr *)r9 = *(Pr *)&r8->f4;
        *(Pr *)r11 = *(Pr *)&r8->f6;
        *oa = r6->h4;
    }
    if (s28 > 0) goto done;
nx:
    i++;
c4:
    if (i < *(u16 *)(self + 0x7a)) goto b4;
done:
    Battle_ToggleAiWorkingListBank(self);
    q[8] = pr[0];
    q[9] = pr[1];
    *(u32 *)self = so;
    self[4] = pr[0];
    self[5] = pr[1];
    *(u32 *)(self + 0x11008) = fl;
    if (s28 == 0 && r11 != 0 && (*(u32 *)(self + 0x11008) & 2)) {
        i = 0;
        goto c5;
    b5:
        r8 = &rec[i];
        if (r8->f0 == 1 || r8->f0 == 3) {
            if (r8->f8 != 0xff) {
                *(Pr *)r11 = *(Pr *)&r8->f8;
                return 3;
            }
        }
        i++;
    c5:
        if (i < *(u16 *)(self + 0x7a)) goto b5;
    }
    return s28;
}
