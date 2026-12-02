#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 UnitActor_GetDirection(u8 *actor);
extern void Unit_SetBattleDirectionIfAllowed(s32 unit, s32 direction);
extern void UnitActor_SyncTilePlacementFromWorldPosition(u8 *actor);

void UnitActor_CopyDirectionAndPlacementToBattleSlot(s32 unit)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    Unit_GetProperty(unit, 1);
    Unit_SetBattleDirectionIfAllowed(unit, UnitActor_GetDirection(unitActor));
    UnitActor_SyncTilePlacementFromWorldPosition(unitActor);
}
