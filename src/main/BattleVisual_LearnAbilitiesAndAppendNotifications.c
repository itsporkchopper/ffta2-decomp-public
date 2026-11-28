#include "types.h"

typedef struct {
    u8 pad0[0x12];
    u16 pad12a : 3;
    u16 f12b : 5;
    u16 pad12c : 8;
    u8 pad1[0x1c - 0x14];
    u32 f1c;
} N;
typedef struct { u8 pad[0x10]; void *f10; u16 h14; u16 h16; u8 pad2[4]; u8 b1c; } Q;
typedef struct { u8 pad[0x18]; void *f18; } O;

extern N *Battle_GetActionResultList(O *o);
extern N *Battle_GetNextActionResultNode(O *o, N *n);
extern Q *Battle_GetPrimaryActionUnitList(N *n);
extern Q *Battle_GetNextActionUnitEntry(N *n, Q *q);
extern s32 BattleResult_PassesAbilityLearningStepGate(Q *q);
extern u16 Ability_GetLearnedAbilityId(u32 a);
extern u32 Unit_GetProperty(void *a, u32 b);
extern s32 Unit_TestStateFlagOne(void *a);
extern s32 Unit_TestFlag(void *a, u32 b);
extern s32 Unit_HasLearnedAbility(void *a, u32 b);
extern void Unit_LearnAbilityByTypeSearch(void *a, u32 b);
extern Q *Mem_AllocHeap5(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void *List_Append(void *a, void *b);

void BattleVisual_LearnAbilitiesAndAppendNotifications(O *o)
{
    N *n;
    Q *q;
    u16 r9;
    Q *r6;
    n = Battle_GetActionResultList(o);
    goto ncond;
nbody:
    if (n->f12b == 0) {
        r9 = Ability_GetLearnedAbilityId((u16)n->f1c);
        if (r9 != 0) {
            q = Battle_GetPrimaryActionUnitList(n);
            goto qcond;
qbody:
            if (BattleResult_PassesAbilityLearningStepGate(q) != 0
                && (u16)Unit_GetProperty(q->f10, 0x29) == 0x360
                && Unit_TestStateFlagOne(q->f10) == 0
                && Unit_TestFlag(q->f10, 9) == 0
                && Unit_HasLearnedAbility(q->f10, r9) == 0) {
                Unit_LearnAbilityByTypeSearch(q->f10, r9);
                r6 = Mem_AllocHeap5(0x20);
                MI_CpuFill8(r6, 0, 0x20);
                r6->f10 = q->f10;
                r6->h14 = r9;
                r6->h16 = 0xb;
                r6->b1c = 8;
                o->f18 = List_Append(o->f18, r6);
            }
            q = Battle_GetNextActionUnitEntry(n, q);
qcond:
            if (q != 0) goto qbody;
        }
    }
    n = Battle_GetNextActionResultNode(o, n);
ncond:
    if (n != 0) goto nbody;
}
