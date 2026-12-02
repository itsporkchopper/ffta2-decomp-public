#include "battle_action.h"

BattleUnitResult *Battle_GetFallbackActionUnitList(BattleActionResult *actionContext) { return actionContext->selfEffectUnitResults; }
