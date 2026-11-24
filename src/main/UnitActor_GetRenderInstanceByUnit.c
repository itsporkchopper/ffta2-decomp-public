#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

u8 *UnitActor_GetRenderInstanceByUnit(u32 a)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) return 0;
    return r + 0x1c;
}
