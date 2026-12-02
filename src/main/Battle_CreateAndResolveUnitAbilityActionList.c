#include "battle_context.h"
#include "battle_action.h"
extern void MI_CpuFill8(void *, u32, u32);
extern BattleContext *Battle_GetContext(void);
extern u8 Unit_GetBattleSlotProperty(s32, s32);
extern u32 Battle_CreateActionList(void);
extern void Battle_SetUnitActionOrTransitionFlag(s32);
extern void Battle_ResolveActionSequence(BattleActionList *, void *, BattleActionDescriptor *, s32, s32, s32, s32, s32);
extern BattleActionResult *Battle_GetActionResultList(BattleActionList *);
void Battle_CreateAndResolveUnitAbilityActionList(s32 actingUnit, s32 abilityId, s32 abilityArgument, u8 actionPresentationKind)
{
    BattleActionDescriptor actionDescriptor;
    MI_CpuFill8(&actionDescriptor, 0, 0x1c);
    actionDescriptor.unk_02_bit0 = 0;
    actionDescriptor.targetTileX = Unit_GetBattleSlotProperty(actingUnit, 0x2e);
    actionDescriptor.targetTileY = Unit_GetBattleSlotProperty(actingUnit, 0x2f);
    actionDescriptor.abilityId = abilityId;
    actionDescriptor.abilityArgument = abilityArgument;
    actionDescriptor.unk_02_bit15 = 1;
    actionDescriptor.reflectionDisabled = 1;
    {
        BattleContext *battleContext = Battle_GetContext();
        battleContext->currentActionList = Battle_CreateActionList();
    }
    Battle_SetUnitActionOrTransitionFlag(1);
    {
        BattleContext *actionListContext = Battle_GetContext();
        BattleContext *resolutionContext = Battle_GetContext();
        Battle_ResolveActionSequence((BattleActionList *)actionListContext->currentActionList, resolutionContext, &actionDescriptor, 1, actingUnit, actionDescriptor.targetTileX, actionDescriptor.targetTileY, 0);
    }
    Battle_GetActionResultList((BattleActionList *)Battle_GetContext()->currentActionList)->actionPresentationMode = actionPresentationKind;
    Battle_SetUnitActionOrTransitionFlag(0);
    Battle_GetContext()->task->yield(1);
}
