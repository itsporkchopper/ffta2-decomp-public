#include "battle_action.h"

BattleActionResult *Battle_GetPreviousActionResultNode(BattleActionList *resultListOwner, BattleActionResult *actionResultNode) { return actionResultNode->prev; }
