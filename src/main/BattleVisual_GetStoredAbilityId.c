#include "battle_action.h"

u16 BattleVisual_GetStoredAbilityId(BattleActionResult *actionContext)
{
    return actionContext->descriptor.abilityId;
}
