#include "battle_action.h"

BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *actionResultNode, BattleUnitResult *unitResultNode) { return unitResultNode->next; }
