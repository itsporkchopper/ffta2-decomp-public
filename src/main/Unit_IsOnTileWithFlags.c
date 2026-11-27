#include "types.h"

extern u32 Unit_GetProperty(void *r, s32 id);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

extern void Unit_GetTilePosition(void *r, u8 *a, u8 *b);
extern u32 Map_GetMaskedTileFlags(u32 a, u32 b);

BOOL Unit_IsOnTileWithFlags(void *r, u32 m)
{
    u8 a, b;

    if (isz(r)) {
        return 0;
    }
    Unit_GetTilePosition(r, &a, &b);
    return (m & Map_GetMaskedTileFlags(a, b)) != 0;
}
