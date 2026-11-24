#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_GetEffectiveRenderPosition(u8 *, u32);
void UnitActor_GetEffectiveRenderPositionByUnit(u32 a, u32 b)
{
    UnitActor_GetEffectiveRenderPosition(UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a), b);
}
