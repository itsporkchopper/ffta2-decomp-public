#include "battle_action.h"

u16 BattleVisual_GetEffectiveAbilityId(BattleActionResult *actionContext)
{
    if (actionContext->actionResultFlags & 0x10) return actionContext->replacementAbilityId;
    return actionContext->descriptor.abilityId;
}
