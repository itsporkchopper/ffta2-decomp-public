#include "battle_action.h"

extern BattleUnitResult *Battle_GetPrimaryActionUnitList(u32 actionResultNode);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(u32 actionResultNode, BattleUnitResult *unitResultNode);
extern void BattleVisual_PlayAnimationAndUnitEffect(u32 unit, u32 animationId, u32 direction, u32 yieldTask);

void BattleVisual_PlayFlaggedUnitEffects(u32 actionContext, u32 yieldTask)
{
    BattleUnitResult *unitEntry = Battle_GetPrimaryActionUnitList(actionContext);
    goto cond;
body:
    if ((unitEntry->steps[0].presentationFlags & 0x200) && unitEntry->unit != 0) {
        BattleVisual_PlayAnimationAndUnitEffect(unitEntry->unit, 3, 0xff, yieldTask);
    }
    unitEntry = Battle_GetNextActionUnitEntry(actionContext, unitEntry);
cond:
    if (unitEntry != 0) goto body;
}
