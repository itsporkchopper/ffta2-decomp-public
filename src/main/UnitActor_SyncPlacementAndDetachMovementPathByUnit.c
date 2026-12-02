#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_SyncTilePlacementFromWorldPosition(u8 *);
extern u32 UnitActor_DetachMovementPath(u8 *);
u32 UnitActor_SyncPlacementAndDetachMovementPathByUnit(u32 unit)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return 0;
    UnitActor_SyncTilePlacementFromWorldPosition(unitActor);
    return UnitActor_DetachMovementPath(unitActor);
}
