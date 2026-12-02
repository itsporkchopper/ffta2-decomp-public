#include "battle_context.h"
#include "battle_action.h"
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *);
extern void BattleVisual_QueueUnitValueIndicator(u32, s32, s32, s32);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
void BattleVisual_QueueActionValueIndicatorAndWait(BattleContext *battleContext, BattleActionResult *actionContext)
{
    BattleUnitResult *primaryUnitLink = Battle_GetPrimaryActionUnitList(actionContext);
    if (primaryUnitLink == 0) return;
    BattleVisual_QueueUnitValueIndicator(actionContext->actingUnit, primaryUnitLink->steps[0].values[0].valueMagnitude, 0, 1);
    for (;;) {
        if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() != 0) return;
        battleContext->task->yield(1);
    }
}
