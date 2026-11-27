#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 UnitActorManager_SetAlphaFactor(u8 *, u32);
u32 func_0206dd60(u32 a)
{
    return UnitActorManager_SetAlphaFactor(Battle_GetContext() + 0x9db8, a);
}
