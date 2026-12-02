#include "types.h"
#include "unit.h"

extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDataProperty(u32, u32);

static inline BOOL bit(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }

u16 Unit_GetDefaultSpriteResource(u32 unit)
{
    if (bit(unit)) {
        return Unit_GetDataProperty(unit, 0x55);
    }
    return Unit_GetDataProperty(unit, 0x53);
}
