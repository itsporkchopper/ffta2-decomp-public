#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

BOOL Unit_IsChocoboKnight(void *r)
{
    if (isz(r)) {
        return 0;
    }
    return Unit_GetProperty(r, 6) == 0x34;
}
