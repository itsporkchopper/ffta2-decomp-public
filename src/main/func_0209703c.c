#include "types.h"

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 func_02042924(s32, s32, s32);
extern void UnitActor_SetWorldPositionByUnit(s32, s32, s32, s32);
extern s32 UnitActor_CopyDirectionAndPlacementToBattleSlot(s32);

s32 func_0209703c(s32 a, s32 x, s32 y)
{
    s32 px = (s16)(x * 32 + 16);
    s32 py = (s16)(y * 32 + 16);
    s32 t = Unit_GetBattleSlotProperty(a, 0x45);
    t = func_02042924(px, py, t);
    UnitActor_SetWorldPositionByUnit(a, px, t, py);
    return UnitActor_CopyDirectionAndPlacementToBattleSlot(a);
}
