#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_GetUnit(u8 *a);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 a);

void UnitActor_SyncAllBattleSlotDirectionsAndPlacements(void)
{
    u8 *p = *(u8 **)(Battle_GetContext() + 0xc000 + 0x358);
    goto cond;
body:
    UnitActor_SyncBattleSlotDirectionAndPlacement(UnitActor_GetUnit(p));
    p = *(u8 **)p;
cond:
    if (p != 0) goto body;
}
