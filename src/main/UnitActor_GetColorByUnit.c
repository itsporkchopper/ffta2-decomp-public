#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 UnitActor_GetColor(u8 *);
u32 UnitActor_GetColorByUnit(u32 unit)
{
    u8 *actor = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, unit);
    if (actor == 0) return 0x7fff;
    return UnitActor_GetColor(actor);
}
