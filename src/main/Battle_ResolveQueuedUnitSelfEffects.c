#include "types.h"

typedef struct QueuedSelfEffectCalculationInput {
    u32 battleContext;
    u32 sourceUnit;
    u32 targetUnit;
    u16 abilityId;
    u16 reactionCheckAbilityId;
    u8 sourceTileX;
    u8 sourceTileY;
    u8 targetTileX;
    u8 targetTileY;
    u32 effectValueScaleFx12;
    u32 previewMode : 1;
    u32 f1 : 1;
    u32 selfEffectPass : 1;
    u32 f3 : 1;
    u32 f4 : 1;
} QueuedSelfEffectCalculationInput;

typedef struct QueuedSelfEffectPresentationStepStorage {
    u8 pad[0x38];
} QueuedSelfEffectPresentationStepStorage;

typedef struct QueuedSelfEffectUnitResultPrefixView {
    u8 pad0[0x10];
    s32 unit;
    u8 pad14[4];
    u16 postStepAnimationId;
    u8 presentationCount : 4;
    u8 hi1a : 4;
    u8 animationFacing : 4;
    u8 hi1b : 4;
    u8 pad1c[0x44];
    QueuedSelfEffectPresentationStepStorage presentations[1];
} QueuedSelfEffectUnitResultPrefixView;

typedef struct T {
    u8 pad0[0x1c];
    u32 abilityId;
    u32 abilityEntryIndex;
    u8 pad24[0x30];
} T;

typedef struct QueuedSelfEffectUnitEntryPrefixView {
    struct QueuedSelfEffectUnitEntryPrefixView *next;
    u8 pad4[0xc];
    s32 unit;
} QueuedSelfEffectUnitEntryPrefixView;

typedef struct QueuedSelfEffectWorkContextPrefixView {
    u8 pad0[0x10];
    QueuedSelfEffectUnitEntryPrefixView *queuedSelfEffects;
} QueuedSelfEffectWorkContextPrefixView;

extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Battle_AppendActionResultNode(void *);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern QueuedSelfEffectUnitResultPrefixView *Battle_AppendUnitResultNode(void *, s32, s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Battle_CalculateAbilityEffectResults(void *, void *);
extern u32 Unit_GetStateAnimationId(s32);
extern u32 Unit_GetAbilityResultAnimationId(s32, u32);
extern u32 Unit_GetAbilityEmptyResultAnimationId(s32, u32);
extern void BattleResult_BuildUnitPresentation(void *, void *, void *, s32, u32, u32, u32, u32, u32, s32, u32, u32, u32, void *, u32);

void Battle_ResolveQueuedUnitSelfEffects(void *resultListOwner, void *battleContext, QueuedSelfEffectWorkContextPrefixView *resultWorkContext)
{
    QueuedSelfEffectUnitEntryPrefixView *queuedEntry;
    QueuedSelfEffectUnitEntryPrefixView *nextQueuedEntry;
    T *actionResultNode;
    QueuedSelfEffectUnitResultPrefixView *unitResultNode;
    s32 effectResultCount;
    u32 resultAnimationId;
    u32 emptyResultAnimationId;
    s32 targetTileY, targetTileX, sourceTileY, sourceTileX;
    u16 abilityId;
    s32 selfEffectUnit;
    s32 k;
    QueuedSelfEffectCalculationInput calculationInput;
    u8 effectResults[0xb0];
    queuedEntry = resultWorkContext->queuedSelfEffects;
    if (queuedEntry == 0) return;
    goto cond;
body:
    nextQueuedEntry = queuedEntry->next;
    MI_CpuFill8(effectResults, 0, 0xb0);
    actionResultNode = (T *)Battle_AppendActionResultNode(resultListOwner);
    ((u8 *)actionResultNode)[0x35] = 3;
    actionResultNode->abilityId = 0x3b;
    actionResultNode->abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0x3b, 3);
    unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
    unitResultNode->unit = queuedEntry->unit;
    targetTileY = Unit_GetBattleSlotProperty(unitResultNode->unit, 0x2f);
    targetTileX = Unit_GetBattleSlotProperty(unitResultNode->unit, 0x2e);
    sourceTileY = Unit_GetBattleSlotProperty(unitResultNode->unit, 0x2f);
    sourceTileX = Unit_GetBattleSlotProperty(unitResultNode->unit, 0x2e);
    selfEffectUnit = unitResultNode->unit;
    abilityId = (u16)actionResultNode->abilityId;
    MI_CpuFill8(&calculationInput, 0, 0x1c);
    calculationInput.targetTileX = targetTileX;
    calculationInput.sourceTileX = sourceTileX;
    calculationInput.targetTileY = targetTileY;
    calculationInput.sourceTileY = sourceTileY;
    calculationInput.effectValueScaleFx12 = 0x1000;
    calculationInput.battleContext = (u32)battleContext;
    calculationInput.sourceUnit = selfEffectUnit;
    calculationInput.targetUnit = selfEffectUnit;
    calculationInput.abilityId = abilityId;
    calculationInput.previewMode = 0;
    calculationInput.f1 = 0;
    calculationInput.selfEffectPass = 0;
    calculationInput.f3 = 0;
    calculationInput.f4 = 1;
    calculationInput.reactionCheckAbilityId = abilityId;
    effectResultCount = Battle_CalculateAbilityEffectResults(effectResults, &calculationInput);
    unitResultNode->animationFacing = (u8)Unit_GetBattleSlotProperty(unitResultNode->unit, 0x30);
    unitResultNode->postStepAnimationId = Unit_GetStateAnimationId(unitResultNode->unit);
    resultAnimationId = Unit_GetAbilityResultAnimationId(unitResultNode->unit, (u16)actionResultNode->abilityId);
    emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(unitResultNode->unit, (u16)actionResultNode->abilityEntryIndex);
    {
        u32 presentationIndex = unitResultNode->presentationCount;
        unitResultNode->presentationCount = (u8)(presentationIndex + 1);
        BattleResult_BuildUnitPresentation(battleContext, &unitResultNode->presentations[presentationIndex], effectResults, effectResultCount, resultAnimationId, emptyResultAnimationId, 0, 0, 0, unitResultNode->unit, 0, 0, 0, resultWorkContext, 1);
    }
    queuedEntry = nextQueuedEntry;
cond:
    if (queuedEntry != 0) goto body;
}
