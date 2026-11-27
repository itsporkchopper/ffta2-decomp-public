#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct Ent {
    struct Ent *next; u8 pad4[0xc]; u32 targetUnit; u32 pad14; u32 evaluatedOutcomeFlags; u32 baselineOutcomeFlags; u32 f20;
    u16 abilityId; s16 averageHitChance; s16 f28; s16 f2a; s16 f2c; s16 f2e; u8 pad30[0x18];
} Ent;
typedef struct { Ent *head; s16 linkedCandidateCount; s16 candidateRecordCount; Ent candidateRecords[1]; } L;
typedef struct Nd { struct Nd *next; u8 pad[0xc]; u16 abilityId; } Nd;
typedef struct { Nd *head; } H;
typedef struct { u32 actingUnit; u8 sourceTileX; u8 sourceTileY; u8 p6[4]; u16 fa; } A;
typedef struct {
    u32 battleContext; u32 sourceUnit; u32 f8; u16 fc; u16 fe; u8 f10; u8 f11; u8 f12; u8 f13; u32 f14;
    u32 a : 1; u32 b : 1; u32 c : 1; u32 d : 1; u32 e : 1; u32 pad : 4; u32 f : 1;
} T;

extern L *Battle_GetCurrentAiActionList(A *a);
extern H *Battle_GetCurrentAiAbilityList(A *a);
extern s32 Unit_GetMaximumListedAbilityCost(u32 a, H *h);
extern Ent *List_Remove(Ent *h, Ent *e);
extern s32 Unit_TestFlag(u32 o, u32 n);
extern s32 func_020670c8(u32 o);
extern s32 func_020670e4(u32 o);
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 o, u32 n);
extern u32 Unit_GetBattleSlotProperty(u32 o, u32 n);
extern u32 func_02062228(u32 e, u32 o);
extern u32 Rand_NextU32(u32 a);
extern u32 Unit_GetSecondBattleRelationPartner(u32 o);
extern Ent *Battle_FindAiAbilityUnitRecordInList(L *l, u32 id, u32 o);
extern s32 List_ContainsNode(Ent *h, Ent *e);
extern Ent *List_Prepend(Ent *h, Ent *e);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Battle_GetContext(void);
extern u32 Battle_CalculateAbilityEffectResults(void *buf, T *t);
extern u32 BattleResult_CalculateOutcomeFlags(void *buf, u32 n, u32 f);
extern s32 BattleResult_HasDispelOperationOutcome(void *buf, u32 n);
extern s32 Unit_HasRecordedZeroHitChance(u32 o);
extern u16 BattleResult_CalculateAverageHitChance(void *buf, u32 n);
extern void Battle_ExcludeAiReflectedAbilityTarget(A *a, Ent *e, u32 r);
extern void Battle_ApplyAiReactionAbilityFlags(A *a, Ent *e, u32 r, void *buf, u32 n);
extern s32 Ability_IsKindTen(u32 id);
extern void Battle_AccumulateAiEvaluationMasks(Ent *e, void *buf, u32 n);
extern void BattleResult_SumTargetValueChanges(void *buf, u32 n, s16 *x, s16 *y);
extern void Battle_ReclassifyAiFilterModeOneCandidateOutcome(A *a, Ent *e, u32 r, u32 f);
extern s32 abs(s32 v);
extern u32 _u32_div_f(u32 numerator, u32 denominator);

extern s32 Ability_UsesNegatedTargetValueForAiSelfEvaluation(u32 id);
extern void BattleResult_SumSelfValueChanges(void *buf, u32 n, s16 *x, s16 *y);
extern s32 Ability_UsesDiamondTargetingExceptAdjacentCase(u32 id);
extern s32 Battle_TestAiAbilityTargetPositions(A *a, u32 o, u32 x, u32 y, u32 id);
extern u32 Battle_GetAiAbilityEvaluationFlags(A *a);
extern s32 Ability_AllowsAiReferenceAbilityComparison(u32 id);
extern s16 List_Count(Ent *h);
extern s32 BattleResult_AreOutcomeFlagsAllowedForAiTarget(u32 v);
extern void func_02067100(u32 o, u32 v);

static inline BOOL fl(u32 o, u32 n, u32 m) { return (Unit_GetProperty(o, n) & m) != 0; }
s16 Battle_BuildAiActionCandidatesForUnits(A *aiContext, u32 b, u32 c, u32 d, u32 e)
{
    s32 maximumListedAbilityCost;
    H *abilityList;
    s32 sv;
    u16 abilityId;
    u32 actingUnit;
    u8 sourceTileX;
    long scanIndex;
    s16 rv;
    s32 rv2;
    s32 fx;
    s32 w;
    s32 w2;
    s32 sb;
    Ent *actionCandidate;
    Nd *abilityNode;
    u8 effectResults[0xb0];
    L *actionList;
    T effectInput;
    u32 effectResultCount;
    u32 targetUnit;
    u32 r9;
    u32 r4;
    s32 t1;
    u32 battleContext;
    u32 targetTileX;
    u8 sourceTileY;
    u32 targetTileY;

    actionList = Battle_GetCurrentAiActionList(aiContext);
    abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    maximumListedAbilityCost = Unit_GetMaximumListedAbilityCost(aiContext->actingUnit, abilityList);
    goto c0;
b0:
    { Ent *headToRemove = ((volatile L *)actionList)->head; actionList->head = List_Remove(headToRemove, headToRemove); }
c0:
    if (actionList->head != 0) goto b0;
    if (Unit_TestFlag(aiContext->actingUnit, 0x1d) == 0 && Unit_TestFlag(aiContext->actingUnit, 0xa) == 0) fx = 1; else fx = 0;
    if (fx != 0) {
        fx = func_020670c8(aiContext->actingUnit);
        if (func_020670e4(aiContext->actingUnit) != 0) fx = 0;
    }
    scanIndex = 0;
    goto ck;
bk:
    if (Battle_GetUnitTable()[scanIndex] == 0) goto nk;
    if (fl(Battle_GetUnitTable()[scanIndex], 8, 0x20)) goto nk;
    targetUnit = Battle_GetUnitTable()[scanIndex];
    r4 = 0;
    r9 = func_02062228(*(volatile u32 *)&e, targetUnit);
    if (c != 0) r9 ^= 1;
    if (d != 0) {
        if (Rand_NextU32(0) % 100 > 0x32) r9 = 1; else r9 = 0;
    }
    if ((b & 2) && r9 != 0) r4 = 1;
    if (b & 1) { if (r9 == 0) r4 = 1; }
    if (b & 0x10) { if (fl(targetUnit, 8, 4)) r4 = 0; }
    if (b & 0x20) { u32 relationPartnerUnit = Unit_GetSecondBattleRelationPartner(aiContext->actingUnit); if (relationPartnerUnit != targetUnit) r4 = 0; }
    if (r4 == 0) goto nk;
    abilityNode = abilityList->head;
    goto cnd;
bnd:
    actionCandidate = Battle_FindAiAbilityUnitRecordInList(actionList, abilityNode->abilityId, targetUnit);
    if (actionCandidate != 0) {
        if (actionCandidate->f20 & 8) goto nnd;
        if (List_ContainsNode(actionList->head, actionCandidate) != 0) goto nnd;
        if (actionCandidate->evaluatedOutcomeFlags == 0) goto nnd;
        actionList->head = List_Prepend(actionList->head, actionCandidate);
        goto nnd;
    }
    actionCandidate = &actionList->candidateRecords[actionList->candidateRecordCount];
    MI_CpuFill8(actionCandidate, 0, 0x48);
    MI_CpuFill8(&effectInput, 0, 0x1c);
    targetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    targetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    sourceTileY = aiContext->sourceTileY;
    sourceTileX = aiContext->sourceTileX;
    actingUnit = aiContext->actingUnit;
    abilityId = abilityNode->abilityId;
    battleContext = Battle_GetContext();
    MI_CpuFill8(&effectInput, 0, 0x1c);
    effectInput.battleContext = battleContext;
    effectInput.sourceUnit = actingUnit;
    effectInput.f8 = targetUnit;
    effectInput.fc = abilityId;
    effectInput.fe = abilityId;
    effectInput.f10 = sourceTileX;
    effectInput.f11 = sourceTileY;
    effectInput.f12 = targetTileX;
    effectInput.f13 = targetTileY;
    effectInput.f14 = 0x1000;
    effectInput.a = 1;
    effectInput.b = 0;
    effectInput.c = 0;
    effectInput.d = 0;
    effectInput.e = 0;
    effectInput.f = 1;
    effectResultCount = Battle_CalculateAbilityEffectResults(effectResults, &effectInput);
    actionCandidate->targetUnit = targetUnit;
    actionCandidate->abilityId = abilityNode->abilityId;
    actionCandidate->f20 = (r9 != 0) ? 1 : 0;
    if (effectResultCount == 0) {
        actionCandidate->f20 |= 0x208;
        actionCandidate->evaluatedOutcomeFlags = 0;
        goto inc;
    }
    actionCandidate->baselineOutcomeFlags = BattleResult_CalculateOutcomeFlags(effectResults, effectResultCount, 1);
    sv = BattleResult_HasDispelOperationOutcome(effectResults, effectResultCount);
    if (fx == 0) {
        actionCandidate->evaluatedOutcomeFlags = actionCandidate->baselineOutcomeFlags;
    } else {
        actionCandidate->evaluatedOutcomeFlags = BattleResult_CalculateOutcomeFlags(effectResults, effectResultCount, (Unit_HasRecordedZeroHitChance(targetUnit) != 0 && r9 != 0) ? 0 : 1);
    }
    actionCandidate->averageHitChance = BattleResult_CalculateAverageHitChance(effectResults, effectResultCount);
    if (actionCandidate->averageHitChance == 0) {
        if (Unit_HasRecordedZeroHitChance(targetUnit) != 0) actionCandidate->f20 |= 0x100;
    }
    if (fx != 0 || r9 == 0) {
        Battle_ExcludeAiReflectedAbilityTarget(aiContext, actionCandidate, r9);
        Battle_ApplyAiReactionAbilityFlags(aiContext, actionCandidate, r9, effectResults, effectResultCount);
    }
    if (Ability_IsKindTen(actionCandidate->abilityId) == 0 && actionCandidate->evaluatedOutcomeFlags == 0) actionCandidate->f20 |= 0x100;
    if (actionCandidate->evaluatedOutcomeFlags == 0 && Ability_IsKindTen(actionCandidate->abilityId) == 0) goto inc;
    Battle_AccumulateAiEvaluationMasks(actionCandidate, effectResults, effectResultCount);
    BattleResult_SumTargetValueChanges(effectResults, effectResultCount, &actionCandidate->f28, &actionCandidate->f2a);
    Battle_ReclassifyAiFilterModeOneCandidateOutcome(aiContext, actionCandidate, r9, fx);
    rv = actionCandidate->f28;
    if (rv < 0) {
        sb = Unit_GetProperty(targetUnit, 0x1d);
        w = sb + abs(rv);
        if (w < 0) {
            w = 0;
        } else if ((u32)w > Unit_GetProperty(targetUnit, 0x1e)) {
            w = Unit_GetProperty(targetUnit, 0x1e);
        }
        actionCandidate->f28 = -(w - (s32)Unit_GetProperty(targetUnit, 0x1d));
        if (actionCandidate->f28 < 0) {
            actionCandidate->f28 >>= 1;
            if (actionCandidate->f28 == 0) actionCandidate->f28 = -1;
        }
        t1 = _u32_div_f(100 * Unit_GetProperty(targetUnit, 0x1d), Unit_GetProperty(targetUnit, 0x1e));
        if (t1 > 0x37 && !(actionCandidate->evaluatedOutcomeFlags & 0x80)) actionCandidate->f20 |= 0x100;
    } else {
        sb = abs(rv);
        t1 = Unit_GetProperty(targetUnit, 0x1d) - (sb + sb / 2);
        if (t1 <= 0) actionCandidate->f20 |= 0x80;
    }
    rv2 = actionCandidate->f2a;
    if (rv2 < 0) {
        if (actionCandidate->targetUnit == aiContext->actingUnit) {
            if (t1 < 0) t1 = 0;
            else if (t1 > maximumListedAbilityCost) t1 = maximumListedAbilityCost;
            actionCandidate->f2a = -(t1 - maximumListedAbilityCost);
        } else {
            sb = Unit_GetProperty(targetUnit, 0x1f);
            w2 = sb + abs(rv2);
            if (w2 < 0) {
                w2 = 0;
            } else if ((u32)w2 > Unit_GetProperty(targetUnit, 0x20)) {
                w2 = Unit_GetProperty(targetUnit, 0x20);
            }
            actionCandidate->f2a = -(w2 - maximumListedAbilityCost);
        }
        if (actionCandidate->f2a < 0) {
            actionCandidate->f2a >>= 1;
            if (actionCandidate->f2a == 0) actionCandidate->f2a = -1;
        }
    }
    if (actionCandidate->f2a > 0) {
        if (Unit_GetProperty(targetUnit, 0x1f) == 0) actionCandidate->f2a = 0;
    }
    if (actionCandidate->f28 == 0 && actionCandidate->f2a == 0) {
        if (!(actionCandidate->evaluatedOutcomeFlags & 0xd0)) {
            if (actionCandidate->evaluatedOutcomeFlags & 0x300) { actionCandidate->evaluatedOutcomeFlags &= ~7; actionCandidate->evaluatedOutcomeFlags &= ~0x300; }
        }
    }
    if (actionCandidate->averageHitChance == 0) {
        if (sv != 0 || r9 == 0) actionCandidate->f20 |= 0x100;
    }
    if (Ability_UsesNegatedTargetValueForAiSelfEvaluation(actionCandidate->abilityId) == 0) {
        BattleResult_SumSelfValueChanges(effectResults, effectResultCount, &actionCandidate->f2c, &actionCandidate->f2e);
    } else {
        actionCandidate->f2c = -actionCandidate->f28;
    }
    if (actionCandidate->f2c > 0) {
        if ((s32)Unit_GetProperty(targetUnit, 0x1d) <= actionCandidate->f2c) actionCandidate->f20 |= 8;
    }
    if (aiContext->actingUnit != targetUnit && Ability_UsesDiamondTargetingExceptAdjacentCase(actionCandidate->abilityId) != 0) {
        u32 checkedTargetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
        u32 checkedTargetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
        if (Battle_TestAiAbilityTargetPositions(aiContext, targetUnit, (u8)checkedTargetTileX, (u8)checkedTargetTileY, actionCandidate->abilityId) == 0) actionCandidate->f20 |= 0x40;
    }
    actionList->head = List_Prepend(actionList->head, actionCandidate);
inc:
    actionList->candidateRecordCount++;
nnd:
    abilityNode = abilityNode->next;
cnd:
    if (abilityNode != 0) goto bnd;
nk:
    scanIndex++;
ck:
    if (scanIndex < 0x12) goto bk;
    if (Battle_GetAiAbilityEvaluationFlags(aiContext) & 0x40) {
        Ent *flagUpdateCandidate;
        flagUpdateCandidate = actionList->head;
        goto cx;
    bx:
        if (flagUpdateCandidate->f20 & 4) goto nx;
        if (Ability_AllowsAiReferenceAbilityComparison(flagUpdateCandidate->abilityId) == 0) goto nx;
        {
            Ent *comparisonAbilityCandidate;
            s32 candidateIndex;
            comparisonAbilityCandidate = 0;
            candidateIndex = 0;
            goto ci;
        bi:
            {
                Ent *scannedCandidate = &actionList->candidateRecords[candidateIndex];
                candidateIndex++;
                if (scannedCandidate->abilityId == 0x31f && scannedCandidate->targetUnit == flagUpdateCandidate->targetUnit) comparisonAbilityCandidate = scannedCandidate;
            }
        ci:
            if (candidateIndex < actionList->candidateRecordCount) goto bi;
            if (comparisonAbilityCandidate != 0) {
                switch (flagUpdateCandidate->evaluatedOutcomeFlags & 7) {
                case 1:
                    if ((comparisonAbilityCandidate->evaluatedOutcomeFlags & 7) != 1) goto nx;
                    break;
                case 2:
                    if ((comparisonAbilityCandidate->evaluatedOutcomeFlags & 7) != 2) goto nx;
                    break;
                default:
                    goto nx;
                }
            }
        }
        flagUpdateCandidate->f20 |= 4;
    nx:
        flagUpdateCandidate = flagUpdateCandidate->next;
    cx:
        if (flagUpdateCandidate != 0) goto bx;
    }
    actionList->linkedCandidateCount = List_Count(actionList->head);
    if ((*(u32 *)((u8 *)aiContext + 0x11008) & 1) && !(aiContext->fa & 0x10) && func_020670c8(aiContext->actingUnit) != 0) {
        func_02067100(aiContext->actingUnit, 1);
        if (actionList->candidateRecordCount != 0) {
            scanIndex = 0;
            goto cy;
        by:
            {
                actionCandidate = &actionList->candidateRecords[scanIndex];
                if (!(actionCandidate->f20 & 8) && (actionCandidate->f20 & 1)) {
                    if (BattleResult_AreOutcomeFlagsAllowedForAiTarget(actionCandidate->baselineOutcomeFlags) == 0 && actionCandidate->baselineOutcomeFlags == actionCandidate->evaluatedOutcomeFlags) {
                        func_02067100(aiContext->actingUnit, 0);
                        goto out;
                    }
                }
            }
            scanIndex++;
        cy:
            if (scanIndex < actionList->candidateRecordCount) goto by;
        }
    }
out:
    return actionList->linkedCandidateCount;
}
