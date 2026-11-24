#include "types.h"
extern u32 UnitActor_GetUnit(u8 *);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
u8 UnitActor_GetDirection(u8 *o)
{
    u32 r = UnitActor_GetUnit(o);
    u8 *p = *(u8 **)(o + 0x74);
    if (p != 0) return (*(u8 **)(p + 0x10))[0x142];
    return Unit_GetBattleSlotProperty(r, 0x30);
}
