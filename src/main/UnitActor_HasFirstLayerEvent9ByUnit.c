#include "types.h"
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern s32 func_0205915c(void);
s32 UnitActor_HasFirstLayerEvent9ByUnit(s32 a)
{
    if (UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) return 0;
    return func_0205915c();
}
