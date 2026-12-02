#include "battle_action.h"

BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *resultListOwner, BattleActionResult *actionResultNode) { return actionResultNode->next; }
