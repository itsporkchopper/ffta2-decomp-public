#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

extern void Unit_GetTilePosition(void *unit, u8 *tileXOut, u8 *tileYOut);
extern u32 Map_GetMaskedTileFlags(u32 tileX, u32 tileY);

BOOL Unit_IsOnTileWithFlags(void *r, u32 m)
{
    u8 tileX, tileY;

    if (isz(r)) {
        return 0;
    }
    Unit_GetTilePosition(r, &tileX, &tileY);
    return (m & Map_GetMaskedTileFlags(tileX, tileY)) != 0;
}
