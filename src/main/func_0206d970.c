#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActorManager_SetPaletteTintMode(u8 *, u32);
void func_0206d970(u32 a)
{
    UnitActorManager_SetPaletteTintMode(Battle_GetContext() + 0x9db8, a);
}
