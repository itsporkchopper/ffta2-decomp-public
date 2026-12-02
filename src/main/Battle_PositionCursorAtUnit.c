#include "map_projection.h"
#include "unit_actor.h"

extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32 mode);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern void MapCursor_SetTilePosition(s32 tileX, s32 tileY);

void Battle_PositionCursorAtUnit(s32 actorManager, s32 unit, s32 requestUnitSelection)
{
    u8 tilePosition[4];
    s32 y, x, savedCursorMode;
    UnitActor *unitActor;

    x = requestUnitSelection;
    savedCursorMode = MapCursor_GetMode();
    MapCursor_SetMode(0);
    Unit_GetProperty(unit, 1);
    Battle_SetUnitWindowSelectionFromUnit(unit, x);
    unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)actorManager, unit);
    if (unitActor == 0) {
        x = (u8)Unit_GetBattleSlotProperty(unit, 0x2e);
        y = (u8)Unit_GetBattleSlotProperty(unit, 0x2f);
    } else {
        Map_WorldToTilePositionVector(tilePosition, unitActor->instance.worldPosition.components);
        x = tilePosition[0];
        y = tilePosition[2];
    }
    MapCursor_SetTilePosition(x, y);
    MapCursor_SetMode(savedCursorMode);
}
