#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_SyncTilePlacementFromWorldPosition(u8 *);
extern u32 func_02060844(u8 *);
u32 func_0206d9d4(u32 a)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) return 0;
    UnitActor_SyncTilePlacementFromWorldPosition(r);
    return func_02060844(r);
}
