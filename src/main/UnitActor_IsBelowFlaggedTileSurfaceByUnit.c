#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 UnitActor_IsBelowFlaggedTileSurface(u8 *a);

s32 UnitActor_IsBelowFlaggedTileSurfaceByUnit(s32 a)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return 0;
    return UnitActor_IsBelowFlaggedTileSurface(h);
}
