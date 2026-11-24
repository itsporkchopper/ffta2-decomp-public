#include "types.h"
extern void UnitActor_GetBattleSlotPosition(void *n, u8 *a, u8 *b);
extern u32 UnitActor_GetUnit(void *n);
extern s32 Unit_FootprintContainsTile(u32 a, u32 b, u32 c, u32 d, u32 e);
void *UnitActor_FindAtTile(u8 *manager, u32 x, u32 y)
{
    void **actor = *(void ***)(manager + 0x25a0);
    u8 slotPosition[2];
    goto cond;
body:
    UnitActor_GetBattleSlotPosition(actor, &slotPosition[1], &slotPosition[0]);
    if (Unit_FootprintContainsTile(UnitActor_GetUnit(actor), slotPosition[1], slotPosition[0], x, y)) return actor;
    actor = (void **)*actor;
cond:
    if (actor != 0) goto body;
    return 0;
}
