#include "types.h"
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetPositionCallback(void *, s32);
void UnitActor_SetPositionCallbackByUnit(s32 a, s32 b)
{
    void *p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (p == 0) return;
    UnitActor_SetPositionCallback(p, b);
}
