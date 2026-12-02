#include "battle_context.h"
extern s32 Unit_PassesFixedResourceCostOverrideGate(s32);
extern s32 Unit_UsesAlternateAbilityCostResource(s32);
void Battle_ConfigureAbilityCalculationFlags(BattleContext *battleContext, s32 actingUnit, s32 b, s32 c, s32 fallbackAttackMode, u16 abilityId)
{
    battleContext->calcRuntime.flags &= ~0x3c;
    if (Unit_PassesFixedResourceCostOverrideGate(actingUnit) != 0) {
        if (abilityId == 0x31f && b == 0 && c == 0 && fallbackAttackMode == 0) battleContext->calcRuntime.flags |= 4;
    }
    if (Unit_UsesAlternateAbilityCostResource(actingUnit) != 0) battleContext->calcRuntime.flags |= 8;
    if (b != 0) battleContext->calcRuntime.flags |= 0x10;
    if (c != 0) battleContext->calcRuntime.flags |= 0x20;
}
