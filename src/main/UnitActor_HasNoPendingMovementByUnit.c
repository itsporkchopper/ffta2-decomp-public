#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
u32 UnitActor_HasNoPendingMovementByUnit(u32 a)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) return 1;
    return (*(u16 *)(r + 0xda) & 2) == 0;
}
