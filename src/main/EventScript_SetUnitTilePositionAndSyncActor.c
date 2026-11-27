#include "types.h"

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Map_GetMovementSurfaceHeight(s32, s32, s32);
extern void UnitActor_SetWorldPositionByUnit(s32, s32, s32, s32);
extern s32 UnitActor_CopyDirectionAndPlacementToBattleSlot(s32);

s32 EventScript_SetUnitTilePositionAndSyncActor(s32 a, s32 x, s32 y)
{
    s32 px = (s16)(x * 32 + 16);
    s32 py = (s16)(y * 32 + 16);
    s32 t = Unit_GetBattleSlotProperty(a, 0x45);
    t = Map_GetMovementSurfaceHeight(px, py, t);
    UnitActor_SetWorldPositionByUnit(a, px, t, py);
    return UnitActor_CopyDirectionAndPlacementToBattleSlot(a);
}
