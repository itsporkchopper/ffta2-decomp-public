#include "unit.h"
#include "battle_context.h"

typedef struct { u16 f0; u16 fl : 1; u16 x : 2; u16 commandId : 5; u16 z : 8; u8 pad4[8]; u32 abilityId; } ActionDescriptorPrefixView;
typedef struct { u8 pad[0x38]; Unit *actingUnit; } ActionResultNodePrefixView;

extern s32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern s32 SaveData_GetByteVariable(s32 variableIndex);
extern s32 Unit_CalculateAbilityCost(Unit *unit, u32 abilityId);
extern s32 Unit_UsesAlternateAbilityCostResource(Unit *unit);
extern void BattleCalc_CallFunction(void *calculationContext, s32 programClassIndex, s32 functionIndex, const char *argumentFormat, ...);
extern const char gBattleAbilityResourceCostArgumentFormat[];

s32 Battle_ApplyAbilityResourceCost(BattleContext *battleContext, ActionDescriptorPrefixView *actionDescriptor, ActionResultNodePrefixView *actionResultNode, s32 fallbackAttackMode, s32 previewMode)
{
    s32 resourceValueBeforeCost = Unit_GetProperty(actionResultNode->actingUnit, 0x1f);
    if (battleContext->calcRuntime.flags & 4) {

        s32 remainingResource;
        if (SaveData_GetByteVariable(0x171) == 0x22) remainingResource = actionResultNode->actingUnit->currentSecondaryResource - 5;
        else remainingResource = actionResultNode->actingUnit->currentSecondaryResource - 10;
        if (remainingResource < 0) remainingResource = 0;
        actionResultNode->actingUnit->currentSecondaryResource = remainingResource;
        battleContext->calcRuntime.lawRuntime.appliedAbilityCost = 10;
    } else if (fallbackAttackMode == 0 && actionDescriptor->commandId == 0 && actionDescriptor->fl && actionResultNode->actingUnit) {
        s32 abilityCost = Unit_CalculateAbilityCost(actionResultNode->actingUnit, (u16)actionDescriptor->abilityId);
        if (abilityCost != 0) {
            if (Unit_UsesAlternateAbilityCostResource(actionResultNode->actingUnit) != 0) {
                if (actionResultNode->actingUnit->currentPrimaryResource - abilityCost <= 0) return -1;
                BattleCalc_CallFunction((u8 *)&battleContext->calcRuntime, 0, 0x4002, gBattleAbilityResourceCostArgumentFormat, actionResultNode->actingUnit, abilityCost, previewMode);
            } else {
                s32 remainingResource = actionResultNode->actingUnit->currentSecondaryResource - abilityCost;
                if (remainingResource < 0) remainingResource = 0;
                actionResultNode->actingUnit->currentSecondaryResource = remainingResource;
            }
        }
        battleContext->calcRuntime.lawRuntime.appliedAbilityCost = abilityCost;
    }
    return resourceValueBeforeCost;
}
