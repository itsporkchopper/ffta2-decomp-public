#include "battle_action.h"
extern BattleActionResult *Battle_GetActionResultList(BattleActionList *);
extern BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *, BattleActionResult *);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *, BattleUnitResult *);
extern s32 Unit_GetProperty(void *, s32);
static inline BOOL has(void *unit) { return (Unit_GetProperty(unit, 8) & 0x400) != 0; }
s32 Battle_ActionListHasFlag400StateChangeUnit(BattleActionList *list)
{
    BattleActionResult *actionResultNode;
    BattleUnitResult *unitResultNode;
    actionResultNode = Battle_GetActionResultList(list);
    goto c1;
b1:
    if (actionResultNode->actionPresentationMode == 2) {
        unitResultNode = Battle_GetPrimaryActionUnitList(actionResultNode);
        goto c2;
b2:
        if (has((void *)unitResultNode->unit) != 0) return 1;
        unitResultNode = Battle_GetNextActionUnitEntry(actionResultNode, unitResultNode);
c2:
        if (unitResultNode != 0) goto b2;
    }
    actionResultNode = Battle_GetNextActionResultNode(list, actionResultNode);
c1:
    if (actionResultNode != 0) goto b1;
    return 0;
}
