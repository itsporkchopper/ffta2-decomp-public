#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern void UnitActor_QueueTurnByUnit(s32 unit, s32 facing, s32 delaySteps);
extern void UnitActor_SyncTilePlacement(u8 *actor);

void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 unit)
{
    u8 *h = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (h == 0) return;
    UnitActor_QueueTurnByUnit(unit, (u8)Unit_GetBattleSlotProperty(unit, 0x30), 0);
    UnitActor_SyncTilePlacement(h);
}
