#include "types.h"
#include "unit.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetDataProperty(u32 unit, u32 propertyId);
static inline s32 chk(u32 p) { return (Unit_GetProperty(p, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
u32 Unit_GetFaceTextureId(u32 unitAddress)
{
    if (unitAddress == 0) return 0;
    return Unit_GetDataProperty(unitAddress, chk(unitAddress) ? 0x50 : 0x4f);
}
