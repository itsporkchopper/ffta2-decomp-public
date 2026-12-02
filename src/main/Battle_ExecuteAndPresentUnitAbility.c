#include "battle_context.h"
#include "unit.h"
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern void Battle_CreateAndResolveUnitAbilityActionList(s32, s32, s32, s32);
extern void BattleCalc_Release(void *);
extern void BattleVisual_PresentActionListAndUnitMessages(void *, u32, s32, s32);
extern u32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern void BattleSlot_UpdateDerivedProperties(struct BattleSlot *slot);
extern void Battle_ReleaseActionList(u32);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeIn(void);
void Battle_ExecuteAndPresentUnitAbility(s32 actingUnit, s32 abilityId, s32 abilityArgument, s32 actionPresentationKind)
{
    UnitActor_RequestStatusIconFadeOut();
    Battle_CreateAndResolveUnitAbilityActionList(actingUnit, abilityId, abilityArgument, actionPresentationKind);
    BattleCalc_Release((u8 *)&Battle_GetContext()->calcRuntime);
    {
        BattleContext *battleContext = Battle_GetContext();
        BattleContext *g2 = Battle_GetContext();
        BattleVisual_PresentActionListAndUnitMessages(battleContext, g2->currentActionList, 0, 0);
    }
    BattleSlot_UpdateDerivedProperties((struct BattleSlot *)Unit_GetProperty((Unit *)actingUnit, 1));
    Battle_ReleaseActionList(Battle_GetContext()->currentActionList);
    Battle_GetContext()->currentActionList = 0;
    UnitActor_RequestStatusIconSelectionRebuild();
    UnitActor_RequestStatusIconFadeIn();
}
