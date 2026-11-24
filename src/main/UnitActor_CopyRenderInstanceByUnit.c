#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_CopyRenderInstance(u8 *, u32);
void UnitActor_CopyRenderInstanceByUnit(u32 unit, u32 outInstance)
{
    UnitActor_CopyRenderInstance(UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, unit), outInstance);
}
