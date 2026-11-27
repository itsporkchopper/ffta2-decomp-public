#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern void UnitActor_QueueTurnByUnit(s32 a, s32 b, s32 c);
extern void UnitActor_SyncTilePlacement(u8 *a);

void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 a)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    UnitActor_QueueTurnByUnit(a, (u8)Unit_GetBattleSlotProperty(a, 0x30), 0);
    UnitActor_SyncTilePlacement(h);
}
