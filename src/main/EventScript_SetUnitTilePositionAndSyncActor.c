#include "types.h"

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Map_GetMovementSurfaceHeight(s32, s32, s32);
extern void UnitActor_SetWorldPositionByUnit(s32, s32, s32, s32);
extern s32 UnitActor_CopyDirectionAndPlacementToBattleSlot(s32);

s32 EventScript_SetUnitTilePositionAndSyncActor(s32 unit, s32 tileX, s32 tileY)
{
    s32 worldX = (s16)(tileX * 32 + 16);
    s32 worldZ = (s16)(tileY * 32 + 16);
    s32 t = Unit_GetBattleSlotProperty(unit, 0x45);
    t = Map_GetMovementSurfaceHeight(worldX, worldZ, t);
    UnitActor_SetWorldPositionByUnit(unit, worldX, t, worldZ);
    return UnitActor_CopyDirectionAndPlacementToBattleSlot(unit);
}
