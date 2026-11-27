#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void Unit_GetProperty(s32 a, s32 b);
extern s32 UnitActor_GetDirection(u8 *a);
extern void func_02065db0(s32 a, s32 b);
extern void UnitActor_SyncTilePlacementFromWorldPosition(u8 *a);

void UnitActor_CopyDirectionAndPlacementToBattleSlot(s32 a)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    Unit_GetProperty(a, 1);
    func_02065db0(a, UnitActor_GetDirection(h));
    UnitActor_SyncTilePlacementFromWorldPosition(h);
}
