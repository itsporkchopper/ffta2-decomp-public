#include "types.h"
extern u32 UnitActor_GetUnit(void);
extern BOOL Unit_IsType89(u32);
extern BOOL Unit_UsesThreeByTwoFootprint(u32);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);
typedef struct { u8 pad[0x10]; u8 *animation; } AnimationCacheEntryAccess;
BOOL UnitActor_IsAnimationDirectionCompatible(u32 actor, AnimationCacheEntryAccess *cacheEntry, u32 direction)
{
    u32 unit = UnitActor_GetUnit();
    if (Unit_IsType89(unit) || Unit_UsesThreeByTwoFootprint(unit) || Unit_UsesThreeByThreeFootprint(unit)) return 1;
    return cacheEntry->animation[0x143] == direction;
}
