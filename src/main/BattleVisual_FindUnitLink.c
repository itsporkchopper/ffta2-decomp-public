#include "battle_action.h"

extern BattleUnitResult *Battle_GetPrimaryActionUnitList(void *actionResultNode);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(void *actionResultNode, void *unitResultNode);
extern BattleUnitResult *Battle_GetAlternateActionUnitList(void *actionResultNode);

BattleUnitResult *BattleVisual_FindUnitLink(void *actionContext, u32 unit, s32 startIndex) {
    s32 i = 0;
    BattleUnitResult *link = Battle_GetPrimaryActionUnitList(actionContext);
    goto cond;
body:
    if (i >= startIndex) {
        if (link->unit == unit) return link;
    }
    link = Battle_GetNextActionUnitEntry(actionContext, link);
    i++;
cond:
    if (link != 0) goto body;
    if (startIndex != 0) {
        return BattleVisual_FindUnitLink(actionContext, unit, 0);
    }
    link = Battle_GetAlternateActionUnitList(actionContext);
    if (link != 0) {
        if (link->unit == unit) return link;
    }
    return 0;
}
