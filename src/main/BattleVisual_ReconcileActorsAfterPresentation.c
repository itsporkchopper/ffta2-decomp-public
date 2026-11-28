#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct N { struct N *next; u8 pad[0xf0]; u8 f4; } N;
typedef struct { u8 pad[0x25a0]; N *head; } S;
extern void MI_CpuFill8(void *, s32, s32);
extern void *UnitActor_GetUnit(N *);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_TestStateFlagOne(void *);
extern void Unit_ClearBattlePlacementState(void *);
extern void UnitActor_Release(S *, N *);
extern void Unit_SetFlag(void *, s32, s32);
extern void UnitActor_SetVisibleByUnit(void *, s32);
extern void UnitActor_SetAlphaByUnit(void *, s32);
extern s32 Unit_IsEligibleForCurrentOrderSelection(void *);
extern s32 MenuGraphics_IsUnitStripExitMarkedOrAbsent(void *);
extern s32 Unit_IsTypeRange9DToA2(void *);
extern void Unit_ResetTypeAndBaseProperties(void *);
extern void MenuGraphics_RefreshUnitResourceAndStatusIcons(void *);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_ClearUnitStripExitMarksForUnits(void *, s32);
extern s32 MenuGraphics_PollUnitResourceReadsComplete(void);
extern void UnitSelection_WaitUntilIdle(T *);
extern void Battle_BuildUnitOrder(void *, s32, s32, s32, void *, s32, s32);
extern void MenuGraphics_StartUnitStripUnitListTransition(void *, s32, s32);
extern void Unit_FinalizeBattleRemoval(void *);
extern void Unit_RemoveFromBattle(void *);
extern void MenuGraphics_ClearEligibleUnitStripExitMarks(void);
static inline BOOL m(void *o, s32 k) { return (Unit_GetProperty(o, 8) & k) != 0; }
void BattleVisual_ReconcileActorsAfterPresentation(S *s, s32 flag, T *t)
{
    void *p[18];
    u8 c[0x12];
    u8 b[0x12];
    u8 a[0x12];
/*D0*/
    N *n;
    N *next;
    void *o;
    s32 i;
    s32 j;
/*D1*/
    MI_CpuFill8(c, 0, 0x12);
    MI_CpuFill8(b, 0, 0x12);
    MI_CpuFill8(a, 0, 0x12);
    n = s->head;
    i = 0;
    goto cond;
loop:
    next = n->next;
    o = UnitActor_GetUnit(n);
    if (m(o, 0x20)) goto adv;
    if (Unit_TestStateFlagOne(o) != 0 || (n->f4 & 1)) {
        Unit_ClearBattlePlacementState(o);
        if (m(o, 0x400) && flag == 0) goto c7c;
        if (n->f4 & 1) {
            if (!m(o, 1)) a[i] = 1;
        }
        UnitActor_Release(s, n);
        c[i] = Unit_TestStateFlagOne(o);
        b[i] = 1;
        p[i] = o;
        i++;
        Unit_SetFlag(o, 1, 1);
        goto adv;
c7c:
        UnitActor_SetVisibleByUnit(o, 1);
        UnitActor_SetAlphaByUnit(o, 0x1f);
        goto adv;
    }
    if (Unit_IsEligibleForCurrentOrderSelection(o) != 0) goto adv;
    if (MenuGraphics_IsUnitStripExitMarkedOrAbsent(o) != 0) goto adv;
    b[i] = c[i] = 0;
    p[i++] = o;
adv:
    n = next;
cond:
    if (n != 0) goto loop;
    {
    j = flag = 0;
    goto jc1;
jb1:
    if (Unit_IsTypeRange9DToA2(p[j]) != 0) {
        Unit_ResetTypeAndBaseProperties(p[j]);
        MenuGraphics_RefreshUnitResourceAndStatusIcons(p[j]);
        flag = 1;
    }
    j++;
jc1:
    if (j < i) goto jb1;
    }
    if (flag != 0 && MenuGraphics_GetUnitStripState() != 0) {
        MenuGraphics_ClearUnitStripExitMarksForUnits((u8 *)s + 0x2400 + 0x1c8, 0x18);
        do {
            t->f0c(1);
        } while (MenuGraphics_PollUnitResourceReadsComplete() == 0);
    }
    UnitSelection_WaitUntilIdle(t);
    Battle_BuildUnitOrder((u8 *)s + 0x2400 + 0x1c8, 0, 0x18, 0, p, i, *(u16 *)((u8 *)s + 0x2600 + 0xae));
    if (MenuGraphics_GetUnitStripState() != 0 && i != 0) {
        MenuGraphics_StartUnitStripUnitListTransition(p, i & 0xff, 1);
        do {
            t->f0c(1);
        } while (MenuGraphics_GetUnitStripState() != 1);
    }
    {
    j = 0;
    goto jc2;
jb2:
    if (b[j] != 0) {
        if (c[j] == 0) {
            Unit_SetFlag(p[j], 1, 0);
        }
        Unit_FinalizeBattleRemoval(p[j]);
    }
    if (a[j] != 0) {
        Unit_RemoveFromBattle(p[j]);
    }
    j++;
jc2:
    if (j < i) goto jb2;
    }
    MenuGraphics_ClearEligibleUnitStripExitMarks();
}
