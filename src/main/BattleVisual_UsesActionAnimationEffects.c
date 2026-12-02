#include "ability_data.h"

#include "battle_action.h"

extern u16 BattleVisual_GetEffectiveAbilityId(BattleActionResult *actionContext);
extern void *Battle_GetPrimaryActionUnitList(BattleActionResult *actionResultNode);

s32 BattleVisual_UsesActionAnimationEffects(BattleActionResult *actionContext)
{
    u32 t;
    if (AbilityData_GetRecord(BattleVisual_GetEffectiveAbilityId(actionContext))->flags.bits.flag20 != 0) goto yes;
    if (Battle_GetPrimaryActionUnitList(actionContext) != 0) goto yes;
    t = actionContext->actionPresentationMode;
    if (t != 0xb && t != 0xa && t != 0xd) goto no;
yes:
    return 1;
no:
    return 0;
}
