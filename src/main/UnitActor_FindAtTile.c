#include "types.h"
extern void UnitActor_GetBattleSlotPosition(void *n, u8 *a, u8 *b);
extern u32 UnitActor_GetUnit(void *n);
extern s32 Unit_FootprintContainsTile(u32 a, u32 b, u32 c, u32 d, u32 e);
void *UnitActor_FindAtTile(u8 *o, u32 x, u32 y)
{
    void **n = *(void ***)(o + 0x25a0);
    u8 buf[2];
    goto cond;
body:
    UnitActor_GetBattleSlotPosition(n, &buf[1], &buf[0]);
    if (Unit_FootprintContainsTile(UnitActor_GetUnit(n), buf[1], buf[0], x, y)) return n;
    n = (void **)*n;
cond:
    if (n != 0) goto body;
    return 0;
}
