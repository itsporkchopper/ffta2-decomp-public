#include "battle_action.h"

extern BattleUnitResult *Battle_GetPrimaryActionUnitList(u8 *actionResultNode);

s32 BattleVisual_FirstUnitResultHasMultiplePresentationSteps(u8 *actionResultNode) {
    BattleUnitResult *firstUnitResult = Battle_GetPrimaryActionUnitList(actionResultNode);
    if (firstUnitResult == 0) return 0;
    return firstUnitResult->presentationCount > 1;
}
