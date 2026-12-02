#include "types.h"
#include "unit.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
static inline BOOL bit(u32 unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}
s32 Battle_GetUnitTileHighlightCode(u32 unit)
{
    return bit(unit) ? 2 : 1;
}
